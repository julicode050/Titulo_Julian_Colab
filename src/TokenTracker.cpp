#include "TokenTracker.h"
#include "Settings.h"
#include "Tools.hpp" // clusterTouches

// Divide un grupo fusionado (dos tokens unidos) en k subgrupos con k-means.
// Semillas: el punto más lejano a los anteriores, para que sea determinista.
static std::vector<std::vector<ofVec2f>> splitCluster(const std::vector<ofVec2f> & pts, int k) {
	std::vector<ofVec2f> centers { pts[0] };
	while ((int)centers.size() < k) {
		ofVec2f farthest = pts[0];
		float best = -1;
		for (auto & p : pts) {
			float d = FLT_MAX;
			for (auto & c : centers)
				d = std::min(d, p.distance(c));
			if (d > best) {
				best = d;
				farthest = p;
			}
		}
		centers.push_back(farthest);
	}

	std::vector<std::vector<ofVec2f>> parts;
	for (int iter = 0; iter < 10; ++iter) {
		parts.assign(k, {});
		for (auto & p : pts) {
			int bestIdx = 0;
			for (int c = 1; c < k; ++c)
				if (p.distance(centers[c]) < p.distance(centers[bestIdx])) bestIdx = c;
			parts[bestIdx].push_back(p);
		}
		for (int c = 0; c < k; ++c) {
			if (parts[c].empty()) continue;
			ofVec2f m(0, 0);
			for (auto & p : parts[c])
				m += p;
			centers[c] = m / (float)parts[c].size();
		}
	}
	parts.erase(std::remove_if(parts.begin(), parts.end(), [](auto & p) { return p.empty(); }), parts.end());
	return parts;
}

static std::array<float, 3> sortedSides(const ofVec2f & a, const ofVec2f & b, const ofVec2f & c) {
	std::array<float, 3> s { a.distance(b), b.distance(c), a.distance(c) };
	std::sort(s.begin(), s.end());
	return s;
}

// Par encajado de los tokens nuevos (docs/TOKENS.md): al encajar, los 3 puntos de A y los 3 de B
// quedan intercalados, así que separarlos por cercanía los mezclaría. Se prueban los 10 repartos
// de los 6 puntos en dos tríos y se elige el que mejor calza con las medidas conocidas de A y B.
bool TokenTracker::decodePair(const std::vector<ofVec2f> & pts, int clusterId, std::vector<Observation> & out) const {
	auto & sidesMm = settings().tokenSidesMm;
	if (pts.size() != 6 || sidesMm.size() != 2) return false;

	float pxPerMm = settings().pxPerCm / 10.0f;
	std::vector<std::pair<std::string, std::array<float, 3>>> templates;
	for (auto & [label, sides] : sidesMm) {
		if (sides.size() != 3) return false;
		std::array<float, 3> t { sides[0] * pxPerMm, sides[1] * pxPerMm, sides[2] * pxPerMm };
		std::sort(t.begin(), t.end());
		templates.push_back({ label, t });
	}
	auto fit = [](const std::array<float, 3> & s, const std::array<float, 3> & t) {
		return (s[0] - t[0]) * (s[0] - t[0]) + (s[1] - t[1]) * (s[1] - t[1]) + (s[2] - t[2]) * (s[2] - t[2]);
	};

	float bestErr = FLT_MAX;
	std::vector<int> bestFirst, bestSecond; // tríos asignados a templates[0] y templates[1]
	for (int i = 1; i < 6; ++i) {
		for (int j = i + 1; j < 6; ++j) {
			std::vector<int> trio { 0, i, j }, rest;
			for (int k = 1; k < 6; ++k)
				if (k != i && k != j) rest.push_back(k);
			auto s1 = sortedSides(pts[trio[0]], pts[trio[1]], pts[trio[2]]);
			auto s2 = sortedSides(pts[rest[0]], pts[rest[1]], pts[rest[2]]);
			float e1 = fit(s1, templates[0].second) + fit(s2, templates[1].second);
			float e2 = fit(s2, templates[0].second) + fit(s1, templates[1].second);
			if (e1 < bestErr) bestErr = e1, bestFirst = trio, bestSecond = rest;
			if (e2 < bestErr) bestErr = e2, bestFirst = rest, bestSecond = trio;
		}
	}
	float rmsMm = std::sqrt(bestErr / 6.0f) / pxPerMm;
	if (rmsMm > settings().pairFitTolMm) return false; // no son los tokens nuevos: usar el método general

	std::vector<Observation> two;
	for (int t = 0; t < 2; ++t) {
		auto & idx = t == 0 ? bestFirst : bestSecond;
		Observation o;
		for (int k : idx)
			o.points.push_back(pts[k]);
		o.pos = classifier->centroid(o.points);
		o.letter = classifier->classifyShape(classifier->orderByAngle(o.points));
		o.label = templates[t].first;
		two.push_back(o);
	}
	// Encajados solo si sus centros quedan a la distancia del encaje; si no, están solo cerca.
	auto & s = settings();
	float centroidMm = glm::distance(two[0].pos, two[1].pos) / pxPerMm;
	bool interlocked = std::fabs(centroidMm - s.interlockedCentroidDistMm) < s.interlockedTolMm;
	// Y la geometría rígida del encaje: distancias del centro del primer token (A) a cada almohadilla
	// del segundo (B), ordenadas. Descarta posiciones a la distancia justa pero giradas (p. ej. en diagonal).
	if (interlocked && s.interlockedPadDistMm.size() == 3) {
		std::array<float, 3> d;
		for (int k = 0; k < 3; ++k)
			d[k] = glm::distance(two[0].pos, glm::vec2(two[1].points[k].x, two[1].points[k].y)) / pxPerMm;
		std::sort(d.begin(), d.end());
		auto expected = s.interlockedPadDistMm;
		std::sort(expected.begin(), expected.end());
		for (int k = 0; k < 3; ++k)
			if (std::fabs(d[k] - expected[k]) > s.interlockedPadTolMm) interlocked = false;
	}
	for (auto & o : two) {
		o.mergeId = interlocked ? clusterId : -1;
		out.push_back(o);
	}
	return true;
}

void TokenTracker::setup(const Token * c) {
	classifier = c;
	tokens.clear();
	groups.clear();
	pairs.clear();
}

// Identifica un trío por sus lados (tokenSidesMm): devuelve la etiqueta del token más parecido,
// o "" si ninguno se parece lo suficiente (singleFitTolMm). A fabricado es casi equilátero y el
// clasificador por forma a veces lo leía como isósceles (= B); por lados la diferencia es clara.
std::string TokenTracker::labelBySides(const std::vector<ofVec2f> & pts) const {
	auto & templates = settings().tokenSidesMm;
	if (pts.size() != 3 || templates.empty()) return "";
	float pxPerMm = settings().pxPerCm / 10.0f;
	auto s = sortedSides(pts[0], pts[1], pts[2]);
	std::string best;
	float bestErr = FLT_MAX;
	for (auto & [label, sides] : templates) {
		if (sides.size() != 3) continue;
		std::array<float, 3> t { sides[0], sides[1], sides[2] };
		std::sort(t.begin(), t.end());
		float e = 0;
		for (int k = 0; k < 3; ++k)
			e += (s[k] / pxPerMm - t[k]) * (s[k] / pxPerMm - t[k]);
		e = std::sqrt(e / 3.0f);
		if (e < bestErr) bestErr = e, best = label;
	}
	return bestErr <= settings().singleFitTolMm ? best : "";
}

std::string TokenTracker::labelFor(char letter) const {
	if (letter == '?') return "?";
	for (auto & [label, letters] : settings().tokenLetters) {
		if (letters.find(letter) != std::string::npos) return label;
	}
	return std::string(1, letter);
}

std::vector<TokenTracker::Observation> TokenTracker::observe(const std::vector<ofVec2f> & pts) {
	std::vector<Observation> obs;
	fingers.clear();

	auto clusters = clusterTouches(pts, settings().clusterThresholdPx);
	for (int i = 0; i < (int)clusters.size(); ++i) {
		auto & cluster = clusters[i];
		if (cluster.size() < 3) {
			// 1-2 puntos: dedos u otros contactos, no son tokens
			for (auto & p : cluster)
				fingers.push_back(p);
			continue;
		}

		if (decodePair(cluster, i, obs)) continue;

		std::vector<std::vector<ofVec2f>> parts;
		int mergeId = -1;
		if ((int)cluster.size() >= settings().joinedMinPoints) {
			// Tokens unidos: sus contactos quedan dentro del mismo grupo.
			// Se separan para conservar la posición e identidad de cada uno.
			int k = std::max(2, (int)std::round(cluster.size() / 3.0f));
			parts = splitCluster(cluster, k);
			mergeId = i;
		} else {
			parts = { cluster };
		}

		for (auto & part : parts) {
			Observation o;
			o.points = part;
			o.pos = classifier->centroid(part);
			o.letter = part.size() >= 3 ? classifier->classifyShape(classifier->orderByAngle(part)) : '?';
			std::string bySides = labelBySides(part);
			o.label = bySides.empty() ? labelFor(o.letter) : bySides;
			o.mergeId = parts.size() > 1 && settings().proximityJoinFallback ? mergeId : -1;
			obs.push_back(o);
		}
	}
	return obs;
}

void TokenTracker::matchObservations(std::vector<Observation> & obs) {
	float maxJump = settings().cm(settings().trackMaxJumpCm);

	// Emparejamiento voraz por distancia; preferir la misma etiqueta.
	struct Candidate {
		float cost;
		int t, o;
	};
	std::vector<Candidate> cands;
	for (int t = 0; t < (int)tokens.size(); ++t) {
		for (int o = 0; o < (int)obs.size(); ++o) {
			float d = glm::distance(tokens[t].pos, obs[o].pos);
			if (d > maxJump) continue;
			bool sameLabel = obs[o].label == "?" || obs[o].label == tokens[t].label;
			cands.push_back({ d + (sameLabel ? 0.0f : maxJump * 0.5f), t, o });
		}
	}
	std::sort(cands.begin(), cands.end(), [](auto & a, auto & b) { return a.cost < b.cost; });

	std::vector<bool> tUsed(tokens.size(), false), oUsed(obs.size(), false);
	for (auto & c : cands) {
		if (tUsed[c.t] || oUsed[c.o]) continue;
		tUsed[c.t] = oUsed[c.o] = true;

		auto & tok = tokens[c.t];
		auto & o = obs[c.o];
		tok.pos = o.pos;
		tok.points = o.points;
		tok.mergeId = o.mergeId;
		tok.rawLetter = o.letter;
		tok.visible = true;
		tok.missingFrames = 0;
		tok.lastSeen = ofGetElapsedTimef();

		// Histéresis de etiqueta: la letra cruda puede parpadear entre frames.
		if (o.label != "?" && o.label != tok.label) {
			if (o.label == tok.pendingLabel) {
				if (++tok.pendingCount >= settings().labelConfirmFrames) {
					tok.label = o.label;
					tok.pendingCount = 0;
				}
			} else {
				tok.pendingLabel = o.label;
				tok.pendingCount = 1;
			}
		} else {
			tok.pendingCount = 0;
		}
	}

	// Tokens no vistos este frame: periodo de gracia, luego se retiran.
	for (int t = (int)tokens.size() - 1; t >= 0; --t) {
		if (tUsed[t]) continue;
		auto & tok = tokens[t];
		tok.visible = false;
		tok.mergeId = -1;
		tok.missingFrames++;
		if (ofGetElapsedTimef() - tok.lastSeen > settings().tokenLossToleranceSec) {
			// Primero se rompen sus uniones, para que cada separación quede registrada.
			// Ambos eventos llevan la hora en que el token dejó de verse, no la de la confirmación.
			for (auto it = pairs.begin(); it != pairs.end();) {
				if (it->first.first == tok.uid || it->first.second == tok.uid) {
					if (it->second.joined) {
						int other = it->first.first == tok.uid ? it->first.second : it->first.first;
						emit(TokenEventArgs::SEPARATED, tok, findToken(other), tok.lastSeen);
					}
					it = pairs.erase(it);
				} else {
					++it;
				}
			}
			emit(TokenEventArgs::REMOVED, tok, nullptr, tok.lastSeen);
			tokens.erase(tokens.begin() + t);
		}
	}

	// Observaciones nuevas: tokens nuevos.
	for (int o = 0; o < (int)obs.size(); ++o) {
		if (oUsed[o]) continue;
		TrackedToken tok;
		tok.uid = nextUid++;
		tok.label = obs[o].label;
		tok.pos = obs[o].pos;
		tok.points = obs[o].points;
		tok.mergeId = obs[o].mergeId;
		tok.rawLetter = obs[o].letter;
		tokens.push_back(tok);
		emit(TokenEventArgs::ADDED, tokens.back());
	}
}

void TokenTracker::updatePairs() {
	float joinDist = settings().cm(settings().joinDistanceCm);
	for (int i = 0; i < (int)tokens.size(); ++i) {
		for (int j = i + 1; j < (int)tokens.size(); ++j) {
			auto & a = tokens[i];
			auto & b = tokens[j];
			auto key = std::make_pair(std::min(a.uid, b.uid), std::max(a.uid, b.uid));

			// Modo ancla: sin las dos anclas tocadas no hay par. Si estaban unidos, la separación se
			// confirma de inmediato (la tolerancia del ancla ya pasó) con la hora en que empezó el suelte.
			if (gate && !(isActive(a) && isActive(b))) {
				auto it = pairs.find(key);
				if (it != pairs.end()) {
					if (it->second.joined) {
						float since = ofGetElapsedTimef();
						for (auto * t : { &a, &b })
							if (!isActive(*t) && releasedAt.count(t->label)) since = std::min(since, releasedAt.at(t->label));
						emit(TokenEventArgs::SEPARATED, a, &b, since);
					}
					it->second = PairState();
				}
				continue;
			}

			// Si uno está oculto (gracia), su estado de unión se congela.
			if (!a.visible || !b.visible) continue;

			bool raw = (a.mergeId >= 0 && a.mergeId == b.mergeId)
				|| (joinDist > 0 && glm::distance(a.pos, b.pos) < joinDist);

			auto & st = pairs[key];
			if (!st.joined) {
				// Unión: se confirma tras unos frames seguidos encajados.
				st.counter = raw ? st.counter + 1 : 0;
				if (st.counter >= settings().joinConfirmFrames) {
					st.joined = true;
					st.counter = 0;
					st.apartSince = -1;
					emit(TokenEventArgs::JOINED, a, &b);
				}
			} else if (raw) {
				st.apartSince = -1; // volvieron a verse encajados dentro de la tolerancia
			} else {
				// Separación: solo si siguen sin encaje más que la tolerancia del par;
				// se registra con la hora en que dejaron de verse encajados.
				float now = ofGetElapsedTimef();
				if (st.apartSince < 0) st.apartSince = now;
				if (now - st.apartSince >= settings().pairLossToleranceSec) {
					st.joined = false;
					emit(TokenEventArgs::SEPARATED, a, &b, st.apartSince);
					st.apartSince = -1;
				}
			}
		}
	}
}

void TokenTracker::rebuildGroups() {
	// Union-find sobre los pares unidos.
	std::map<int, int> parent;
	for (auto & t : tokens)
		parent[t.uid] = t.uid;
	std::function<int(int)> find = [&](int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); };
	for (auto & [key, st] : pairs) {
		if (st.joined && parent.count(key.first) && parent.count(key.second))
			parent[find(key.first)] = find(key.second);
	}

	std::map<int, Group> byRoot;
	for (auto & t : tokens)
		byRoot[find(t.uid)].uids.push_back(t.uid);

	groups.clear();
	for (auto & [root, g] : byRoot) {
		g.center = glm::vec2(0);
		for (int uid : g.uids)
			g.center += findToken(uid)->pos;
		g.center /= (float)g.uids.size();
		groups.push_back(g);
	}
}

void TokenTracker::update(const std::vector<ofVec2f> & pts) {
	auto obs = observe(pts);
	matchObservations(obs);
	updatePairs();
	rebuildGroups();

	// Vista para los juegos: los tokens inactivos (ancla sin tocar) se quitan, así cada juego
	// los trata igual que a un token retirado, sin cambiar su código.
	if (gate) {
		view = std::make_shared<TokenTracker>(*this);
		view->view.reset();
		view->gate = false;
		auto & vt = view->tokens;
		vt.erase(std::remove_if(vt.begin(), vt.end(), [&](const TrackedToken & t) { return !isActive(t); }), vt.end());
		view->rebuildGroups();
	} else {
		view.reset();
	}
}

void TokenTracker::setGate(bool enabled, const std::set<std::string> & active, const std::map<std::string, float> & released) {
	gate = enabled;
	activeLabels = active;
	releasedAt = released;
}

const TokenTracker::TrackedToken * TokenTracker::findToken(int uid) const {
	for (auto & t : tokens)
		if (t.uid == uid) return &t;
	return nullptr;
}

int TokenTracker::groupIndexOf(int uid) const {
	for (int g = 0; g < (int)groups.size(); ++g)
		for (int u : groups[g].uids)
			if (u == uid) return g;
	return -1;
}

void TokenTracker::emit(TokenEventArgs::Type type, const TrackedToken & a, const TrackedToken * b, float time) {
	TokenEventArgs args;
	args.type = type;
	args.uidA = a.uid;
	args.labelA = a.label;
	args.pos = a.pos;
	if (b) {
		args.uidB = b->uid;
		args.labelB = b->label;
		args.pos = (a.pos + b->pos) * 0.5f;
	}
	args.time = time >= 0 ? time : ofGetElapsedTimef();
	ofNotifyEvent(Events::token(), args);
}

void TokenTracker::drawDebug() const {
	ofPushStyle();
	ofSetColor(255, 255, 255, 120);
	for (auto & f : fingers)
		ofDrawCircle(f, 6);

	for (auto & g : groups) {
		if (g.isJoined()) {
			ofNoFill();
			ofSetLineWidth(2);
			ofSetColor(80, 255, 160);
			ofDrawCircle(g.center, settings().cm(3.0f));
			for (size_t i = 1; i < g.uids.size(); ++i)
				ofDrawLine(findToken(g.uids[0])->pos, findToken(g.uids[i])->pos);
			ofFill();
		}
	}
	for (auto & t : tokens) {
		ofSetColor(t.visible ? ofColor(255, 220, 80) : ofColor(150, 150, 150));
		for (auto & p : t.points)
			ofDrawCircle(p, 5);
		ofDrawBitmapString(t.label + " #" + ofToString(t.uid), t.pos.x + 20, t.pos.y - 20);
	}
	ofPopStyle();
}
