#include "Settings.h"

Settings & settings() {
	static Settings s;
	return s;
}

// Lee `key` de `j` si existe; si no, deja el valor por defecto.
template <typename T>
static void read(const ofJson & j, const char * key, T & value) {
	if (j.contains(key)) {
		try {
			value = j.at(key).get<T>();
		} catch (std::exception & e) {
			ofLogWarning("Settings") << "Valor inválido para '" << key << "': " << e.what();
		}
	}
}

void Settings::load(const std::string & path) {
	ofJson j;
	if (ofFile::doesFileExist(path)) j = ofLoadJson(path);

	if (j.contains("pantalla")) {
		read(j["pantalla"], "pxPerCm", pxPerCm);
	}
	if (j.contains("deteccion")) {
		auto & d = j["deteccion"];
		read(d, "clusterThresholdPx", clusterThresholdPx);
		read(d, "joinedMinPoints", joinedMinPoints);
		read(d, "proximityJoinFallback", proximityJoinFallback);
		read(d, "joinDistanceCm", joinDistanceCm);
		read(d, "tokenLossToleranceSec", tokenLossToleranceSec);
		read(d, "pairLossToleranceSec", pairLossToleranceSec);
		read(d, "joinConfirmFrames", joinConfirmFrames);
		read(d, "labelConfirmFrames", labelConfirmFrames);
		read(d, "trackMaxJumpCm", trackMaxJumpCm);
		read(d, "tokenLetters", tokenLetters);
		read(d, "tokenSidesMm", tokenSidesMm);
		read(d, "singleFitTolMm", singleFitTolMm);
		read(d, "pairFitTolMm", pairFitTolMm);
		read(d, "interlockedCentroidDistMm", interlockedCentroidDistMm);
		read(d, "interlockedTolMm", interlockedTolMm);
		read(d, "interlockedPadDistMm", interlockedPadDistMm);
		read(d, "interlockedPadTolMm", interlockedPadTolMm);
	}
	if (j.contains("registro")) {
		auto & r = j["registro"];
		read(r, "separator", registro.separator);
		read(r, "decimal", registro.decimal);
		read(r, "folder", registro.folder);
		read(r, "tokensFile", registro.tokensFile);
	}
	if (j.contains("menu")) {
		read(j["menu"], "dwellSec", menuDwellSec);
		read(j["menu"], "testOrder", testOrder);
		read(j["menu"], "testResultsSec", testResultsSec);
		read(j["menu"], "hybridOrder", hybridOrder);
	}
	if (j.contains("hibrido")) {
		auto & h = j["hibrido"];
		read(h, "ensamblajeStages", hibrido.ensamblajeStages);
		read(h, "resonanciaStages", hibrido.resonanciaStages);
		read(h, "mareaStages", hibrido.mareaStages);
		read(h, "ensamblajeCycles", hibrido.ensamblajeCycles);
		read(h, "mareaStageSec", hibrido.mareaStageSec);
		read(h, "transitionSec", hibrido.transitionSec);
		read(h, "seed", hibrido.seed);
		read(h, "order", hibrido.order);
	}
	if (j.contains("tutorial")) {
		auto & t = j["tutorial"];
		read(t, "holdSec", tutorial.holdSec);
		read(t, "targetRadiusCm", tutorial.targetRadiusCm);
		read(t, "targetSpreadCm", tutorial.targetSpreadCm);
		read(t, "readySec", tutorial.readySec);
		read(t, "readyGapCm", tutorial.readyGapCm);
		read(t, "trailSec", tutorial.trailSec);
		read(t, "practiceMareaSec", tutorial.practiceMareaSec);
		read(t, "nextCooldownSec", tutorial.nextCooldownSec);
		read(t, "tapGapSec", tutorial.tapGapSec);
		read(t, "textScale", tutorial.textScale);
	}
	if (j.contains("ensamblaje")) {
		auto & e = j["ensamblaje"];
		read(e, "fragmentsPerCycle", ensamblaje.fragmentsPerCycle);
		read(e, "zoneRadiusCm", ensamblaje.zoneRadiusCm);
		read(e, "pickupRadiusCm", ensamblaje.pickupRadiusCm);
		read(e, "minJoinedTokens", ensamblaje.minJoinedTokens);
		read(e, "onePiecePerUnion", ensamblaje.onePiecePerUnion);
		read(e, "figureRadiusCm", ensamblaje.figureRadiusCm);
		read(e, "matchMaxDistCm", ensamblaje.matchMaxDistCm);
		read(e, "slotOutlineAlpha", ensamblaje.slotOutlineAlpha);
		read(e, "edgeMarginCm", ensamblaje.edgeMarginCm);
		read(e, "assembleAnimSec", ensamblaje.assembleAnimSec);
		read(e, "resultShowSec", ensamblaje.resultShowSec);
		read(e, "seed", ensamblaje.seed);
	}
	if (j.contains("resonancia")) {
		auto & r = j["resonancia"];
		read(r, "cycles", resonancia.cycles);
		read(r, "cycleSec", resonancia.cycleSec);
		read(r, "individualValue", resonancia.individualValue);
		read(r, "doubleValue", resonancia.doubleValue);
		read(r, "centerClearCm", resonancia.centerClearCm);
		read(r, "minIndividualNodes", resonancia.minIndividualNodes);
		read(r, "maxIndividualNodes", resonancia.maxIndividualNodes);
		read(r, "minNodeDistanceCm", resonancia.minNodeDistanceCm);
		read(r, "doubleMoveMinCm", resonancia.doubleMoveMinCm);
		read(r, "nodeRadiusCm", resonancia.nodeRadiusCm);
		read(r, "activationRadiusCm", resonancia.activationRadiusCm);
		read(r, "fillSec", resonancia.fillSec);
		read(r, "joinedFillSec", resonancia.joinedFillSec);
		read(r, "doubleFillSec", resonancia.doubleFillSec);
		read(r, "doubleRespawnSec", resonancia.doubleRespawnSec);
		read(r, "drainPerSec", resonancia.drainPerSec);
		read(r, "edgeMarginCm", resonancia.edgeMarginCm);
		read(r, "seed", resonancia.seed);
	}
	if (j.contains("marea")) {
		auto & m = j["marea"];
		read(m, "sessionSec", marea.sessionSec);
		read(m, "maxActivePoints", marea.maxActivePoints);
		read(m, "spawnMinSec", marea.spawnMinSec);
		read(m, "spawnMaxSec", marea.spawnMaxSec);
		read(m, "startPoints", marea.startPoints);
		read(m, "pointsPerMinute", marea.pointsPerMinute);
		read(m, "spawnAfterDissolveSec", marea.spawnAfterDissolveSec);
		read(m, "startPressure", marea.startPressure);
		read(m, "risePerSec", marea.risePerSec);
		read(m, "lowReliefPerSec", marea.lowReliefPerSec);
		read(m, "highReliefPerSec", marea.highReliefPerSec);
		read(m, "dissolveScore", marea.dissolveScore);
		read(m, "burstPenalty", marea.burstPenalty);
		read(m, "pointRadiusCm", marea.pointRadiusCm);
		read(m, "holdRadiusCm", marea.holdRadiusCm);
		read(m, "edgeMarginCm", marea.edgeMarginCm);
		read(m, "minSpawnDistanceCm", marea.minSpawnDistanceCm);
		read(m, "fusionDistanceCm", marea.fusionDistanceCm);
		read(m, "fusionMinTokens", marea.fusionMinTokens);
		read(m, "seed", marea.seed);
	}
	if (j.contains("ancla")) {
		auto & a = j["ancla"];
		read(a, "modo_ancla", ancla.modoAncla);
		read(a, "releaseToleranceSec", ancla.releaseToleranceSec);
		read(a, "clearanceCm", ancla.clearanceCm);
		if (a.contains("zonas") && a["zonas"].is_object()) {
			ancla.zones.clear();
			for (auto & [label, z] : a["zonas"].items()) {
				AnchorZone zone;
				read(z, "xCm", zone.xCm);
				read(z, "yCm", zone.yCm);
				read(z, "radiusCm", zone.radiusCm);
				ancla.zones[label] = zone;
			}
		}
	}
	if (j.contains("sonido")) {
		auto & so = j["sonido"];
		read(so, "enabled", sonido.enabled);
		read(so, "volume", sonido.volume);
		read(so, "minGapSec", sonido.minGapSec);
	}
	if (j.contains("visual")) {
		read(j["visual"], "outerRingGapCm", visual.outerRingGapCm);
		read(j["visual"], "outerRingWidthCm", visual.outerRingWidthCm);
	}
	if (j.contains("simulador")) {
		read(j["simulador"], "tokenSideCm", simTokenSideCm);
	}

	// Reescribe el archivo para que contenga todas las claves (incluidas las nuevas).
	save(path);
}

// Redondea los float a 4 decimales para que el archivo sea legible al editarlo a mano.
static void tidy(ofJson & j) {
	if (j.is_number_float()) {
		j = std::round(j.get<double>() * 10000.0) / 10000.0;
	} else if (j.is_structured()) {
		for (auto & v : j)
			tidy(v);
	}
}

void Settings::save(const std::string & path) const {
	ofJson j;
	j["pantalla"] = { { "pxPerCm", pxPerCm } };
	j["deteccion"] = {
		{ "clusterThresholdPx", clusterThresholdPx },
		{ "joinedMinPoints", joinedMinPoints },
		{ "proximityJoinFallback", proximityJoinFallback },
		{ "joinDistanceCm", joinDistanceCm },
		{ "tokenLossToleranceSec", tokenLossToleranceSec },
		{ "pairLossToleranceSec", pairLossToleranceSec },
		{ "joinConfirmFrames", joinConfirmFrames },
		{ "labelConfirmFrames", labelConfirmFrames },
		{ "trackMaxJumpCm", trackMaxJumpCm },
		{ "tokenLetters", tokenLetters },
		{ "tokenSidesMm", tokenSidesMm },
		{ "singleFitTolMm", singleFitTolMm },
		{ "pairFitTolMm", pairFitTolMm },
		{ "interlockedCentroidDistMm", interlockedCentroidDistMm },
		{ "interlockedTolMm", interlockedTolMm },
		{ "interlockedPadDistMm", interlockedPadDistMm },
		{ "interlockedPadTolMm", interlockedPadTolMm },
	};
	j["menu"] = { { "dwellSec", menuDwellSec }, { "testOrder", testOrder }, { "testResultsSec", testResultsSec }, { "hybridOrder", hybridOrder } };
	j["hibrido"] = {
		{ "ensamblajeStages", hibrido.ensamblajeStages },
		{ "resonanciaStages", hibrido.resonanciaStages },
		{ "mareaStages", hibrido.mareaStages },
		{ "ensamblajeCycles", hibrido.ensamblajeCycles },
		{ "mareaStageSec", hibrido.mareaStageSec },
		{ "transitionSec", hibrido.transitionSec },
		{ "seed", hibrido.seed },
		{ "order", hibrido.order },
	};
	j["tutorial"] = {
		{ "holdSec", tutorial.holdSec },
		{ "targetRadiusCm", tutorial.targetRadiusCm },
		{ "targetSpreadCm", tutorial.targetSpreadCm },
		{ "readySec", tutorial.readySec },
		{ "readyGapCm", tutorial.readyGapCm },
		{ "trailSec", tutorial.trailSec },
		{ "practiceMareaSec", tutorial.practiceMareaSec },
		{ "nextCooldownSec", tutorial.nextCooldownSec },
		{ "tapGapSec", tutorial.tapGapSec },
		{ "textScale", tutorial.textScale },
	};
	j["registro"] = {
		{ "separator", registro.separator },
		{ "decimal", registro.decimal },
		{ "folder", registro.folder },
		{ "tokensFile", registro.tokensFile },
	};
	j["ensamblaje"] = {
		{ "fragmentsPerCycle", ensamblaje.fragmentsPerCycle },
		{ "zoneRadiusCm", ensamblaje.zoneRadiusCm },
		{ "pickupRadiusCm", ensamblaje.pickupRadiusCm },
		{ "minJoinedTokens", ensamblaje.minJoinedTokens },
		{ "onePiecePerUnion", ensamblaje.onePiecePerUnion },
		{ "figureRadiusCm", ensamblaje.figureRadiusCm },
		{ "matchMaxDistCm", ensamblaje.matchMaxDistCm },
		{ "slotOutlineAlpha", ensamblaje.slotOutlineAlpha },
		{ "edgeMarginCm", ensamblaje.edgeMarginCm },
		{ "assembleAnimSec", ensamblaje.assembleAnimSec },
		{ "resultShowSec", ensamblaje.resultShowSec },
		{ "seed", ensamblaje.seed },
	};
	j["resonancia"] = {
		{ "cycles", resonancia.cycles },
		{ "cycleSec", resonancia.cycleSec },
		{ "individualValue", resonancia.individualValue },
		{ "doubleValue", resonancia.doubleValue },
		{ "centerClearCm", resonancia.centerClearCm },
		{ "minIndividualNodes", resonancia.minIndividualNodes },
		{ "maxIndividualNodes", resonancia.maxIndividualNodes },
		{ "minNodeDistanceCm", resonancia.minNodeDistanceCm },
		{ "doubleMoveMinCm", resonancia.doubleMoveMinCm },
		{ "nodeRadiusCm", resonancia.nodeRadiusCm },
		{ "activationRadiusCm", resonancia.activationRadiusCm },
		{ "fillSec", resonancia.fillSec },
		{ "joinedFillSec", resonancia.joinedFillSec },
		{ "doubleFillSec", resonancia.doubleFillSec },
		{ "doubleRespawnSec", resonancia.doubleRespawnSec },
		{ "drainPerSec", resonancia.drainPerSec },
		{ "edgeMarginCm", resonancia.edgeMarginCm },
		{ "seed", resonancia.seed },
	};
	j["marea"] = {
		{ "sessionSec", marea.sessionSec },
		{ "maxActivePoints", marea.maxActivePoints },
		{ "spawnMinSec", marea.spawnMinSec },
		{ "spawnMaxSec", marea.spawnMaxSec },
		{ "startPoints", marea.startPoints },
		{ "pointsPerMinute", marea.pointsPerMinute },
		{ "spawnAfterDissolveSec", marea.spawnAfterDissolveSec },
		{ "startPressure", marea.startPressure },
		{ "risePerSec", marea.risePerSec },
		{ "lowReliefPerSec", marea.lowReliefPerSec },
		{ "highReliefPerSec", marea.highReliefPerSec },
		{ "dissolveScore", marea.dissolveScore },
		{ "burstPenalty", marea.burstPenalty },
		{ "pointRadiusCm", marea.pointRadiusCm },
		{ "holdRadiusCm", marea.holdRadiusCm },
		{ "edgeMarginCm", marea.edgeMarginCm },
		{ "minSpawnDistanceCm", marea.minSpawnDistanceCm },
		{ "fusionDistanceCm", marea.fusionDistanceCm },
		{ "fusionMinTokens", marea.fusionMinTokens },
		{ "seed", marea.seed },
	};
	ofJson zonas = ofJson::object();
	for (auto & [label, z] : ancla.zones)
		zonas[label] = { { "xCm", z.xCm }, { "yCm", z.yCm }, { "radiusCm", z.radiusCm } };
	j["ancla"] = {
		{ "modo_ancla", ancla.modoAncla },
		{ "releaseToleranceSec", ancla.releaseToleranceSec },
		{ "clearanceCm", ancla.clearanceCm },
		{ "zonas", zonas },
	};
	j["sonido"] = { { "enabled", sonido.enabled }, { "volume", sonido.volume }, { "minGapSec", sonido.minGapSec } };
	j["visual"] = { { "outerRingGapCm", visual.outerRingGapCm }, { "outerRingWidthCm", visual.outerRingWidthCm } };
	j["simulador"] = { { "tokenSideCm", simTokenSideCm } };
	tidy(j);
	ofSavePrettyJson(path, j);
}
