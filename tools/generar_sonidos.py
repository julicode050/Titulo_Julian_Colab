#!/usr/bin/env python3
"""Genera los sonidos de feedback del prototipo en bin/data/sonidos/ (WAV, 44,1 kHz, mono, 16 bits).

Son sonidos sintetizados (tonos, campanitas, burbujas y ruido filtrado), sin clips externos ni
licencias. Para cambiar uno, edita su receta abajo y vuelve a correr:

    python3 tools/generar_sonidos.py

Solo usa la biblioteca estándar de Python.
"""
import math
import os
import random
import struct
import wave

RATE = 44100
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "bin", "data", "sonidos")


def note(name):
    """Frecuencia de una nota ('C5', 'F#4', ...)."""
    names = {"C": 0, "C#": 1, "D": 2, "D#": 3, "E": 4, "F": 5, "F#": 6, "G": 7, "G#": 8, "A": 9, "A#": 10, "B": 11}
    pitch, octave = name[:-1], int(name[-1])
    semis = names[pitch] + 12 * (octave + 1) - 69
    return 440.0 * 2 ** (semis / 12)


def silence(sec):
    return [0.0] * int(sec * RATE)


def mix(*tracks):
    n = max(len(t) for t in tracks)
    out = [0.0] * n
    for t in tracks:
        for i, v in enumerate(t):
            out[i] += v
    return out


def at(sec, track):
    """Desplaza una pista `sec` segundos."""
    return silence(sec) + track


def bell(freq, dur=0.5, amp=0.5, decay=6.0, partials=((1, 1.0), (2.0, 0.35), (3.01, 0.12), (4.2, 0.05))):
    """Campanita: suma de parciales con caída exponencial y ataque corto."""
    n = int(dur * RATE)
    out = []
    for i in range(n):
        t = i / RATE
        env = min(1.0, t / 0.004) * math.exp(-decay * t)
        v = sum(a * math.sin(2 * math.pi * freq * k * t) * math.exp(-decay * (k - 1) * 0.5 * t) for k, a in partials)
        out.append(amp * env * v)
    return out


def pluck(freq, dur=0.12, amp=0.4):
    """Golpecito breve (para recoger una pieza)."""
    return bell(freq, dur, amp, decay=28.0, partials=((1, 1.0), (2.0, 0.2)))


def sweep(f0, f1, dur, amp=0.45, shape="sine", decay=0.0, attack=0.01):
    """Barrido de frecuencia (exponencial) con envolvente suave."""
    n = int(dur * RATE)
    out = []
    phase = 0.0
    for i in range(n):
        t = i / RATE
        k = i / max(1, n - 1)
        f = f0 * (f1 / f0) ** k
        phase += 2 * math.pi * f / RATE
        if shape == "sine":
            v = math.sin(phase)
        elif shape == "tri":
            v = 2 / math.pi * math.asin(math.sin(phase))
        else:  # "soft square"
            v = math.tanh(3 * math.sin(phase))
        env = min(1.0, t / attack) * min(1.0, (dur - t) / 0.03) * math.exp(-decay * t)
        out.append(amp * env * v)
    return out


def thud(freq, dur=0.2, decay=22.0, amp=0.8):
    """Golpe sordo: seno grave cuya frecuencia cae un poco, con caída rápida (como apoyar algo)."""
    n = int(dur * RATE)
    out, phase = [], 0.0
    for i in range(n):
        t = i / RATE
        f = freq * (1.0 + 0.6 * math.exp(-40 * t))
        phase += 2 * math.pi * f / RATE
        out.append(amp * math.sin(phase) * math.exp(-decay * t) * min(1.0, t / 0.003))
    return out


def noise(dur, amp=0.3, decay=20.0, lowpass=0.15, seed=1):
    """Ruido filtrado (golpe, estallido)."""
    rnd = random.Random(seed)
    n = int(dur * RATE)
    out, y = [], 0.0
    for i in range(n):
        t = i / RATE
        y += lowpass * (rnd.uniform(-1, 1) - y)
        out.append(amp * y * math.exp(-decay * t) * min(1.0, t / 0.002))
    return out


def save(name, samples, gain=1.0):
    peak = max(1e-9, max(abs(s) for s in samples))
    scale = gain * 0.89 / peak  # deja margen para que no sature
    os.makedirs(OUT, exist_ok=True)
    path = os.path.join(OUT, name + ".wav")
    with wave.open(path, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(RATE)
        w.writeframes(b"".join(struct.pack("<h", int(max(-1, min(1, s * scale)) * 32767)) for s in samples))
    print("  " + os.path.relpath(path))


# ---------------- Recetas ----------------
# La ganancia de cada sonido (segundo argumento de save) fija su volumen relativo.
SOUNDS = {
    # Tokens
    # Unión y separación: golpes sordos y neutrales ("thud"), sin valoración. La unión es un poco
    # más grave y llena; la separación, más liviana.
    "union": (lambda: mix(thud(75, 0.22), noise(0.06, amp=0.25, decay=55, lowpass=0.05, seed=3)), 0.45),
    "separacion": (lambda: mix(thud(110, 0.15, decay=30), noise(0.04, amp=0.2, decay=70, lowpass=0.06, seed=4)), 0.3),
    # Ensamblaje
    "pieza_recogida": (lambda: pluck(note("A5")), 0.45),
    "pieza_fijada": (lambda: mix(noise(0.05, decay=60, lowpass=0.5), at(0.01, bell(note("G5"), 0.5, decay=7)),
                                 at(0.01, bell(note("B5"), 0.5, amp=0.3, decay=7))), 0.85),
    "pieza_rechazada": (lambda: mix(sweep(180, 150, 0.09, shape="square"), at(0.12, sweep(170, 130, 0.12, shape="square"))), 0.5),
    "figura_completa": (lambda: mix(*[at(i * 0.09, bell(note(n), 0.7, decay=5)) for i, n in enumerate(["C5", "E5", "G5", "C6"])]), 0.9),
    # Resonancia
    "nodo_completado": (lambda: mix(bell(note("A5"), 0.6, decay=6), at(0.0, bell(note("E6"), 0.4, amp=0.15, decay=9))), 0.75),
    "nodo_doble": (lambda: mix(bell(note("D5"), 0.9, decay=4), at(0.05, bell(note("F#5"), 0.9, decay=4)),
                               at(0.1, bell(note("A5"), 0.9, decay=4)), at(0.15, bell(note("D6"), 0.9, decay=4))), 0.95),
    # Marea
    "punto_nuevo": (lambda: sweep(500, 700, 0.07, amp=0.3, decay=20), 0.25),
    "punto_disuelto": (lambda: mix(sweep(280, 900, 0.18, shape="sine", decay=4), at(0.12, bell(note("E6"), 0.3, amp=0.25, decay=12))), 0.7),
    "punto_reventado": (lambda: mix(noise(0.35, amp=0.6, decay=9, lowpass=0.08), sweep(140, 45, 0.35, amp=0.6, decay=5)), 0.85),
    # Juegos, etapas y tutorial
    "inicio_juego": (lambda: mix(bell(note("G4"), 0.6, decay=5), at(0.12, bell(note("D5"), 0.7, decay=5))), 0.7),
    "fin_juego": (lambda: mix(*[at(i * 0.12, bell(note(n), 1.0, decay=3.5)) for i, n in enumerate(["G4", "C5", "E5", "G5", "C6"])]), 0.9),
    "paso_tutorial": (lambda: bell(note("C6"), 0.4, decay=10), 0.55),
    "listo": (lambda: mix(bell(note("C5"), 0.5, decay=7), at(0.08, bell(note("G5"), 0.6, decay=6))), 0.7),
}

if __name__ == "__main__":
    print("Generando sonidos en " + os.path.relpath(OUT) + ":")
    for name, (recipe, gain) in SOUNDS.items():
        save(name, recipe(), gain)
