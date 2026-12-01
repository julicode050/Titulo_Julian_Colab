#pragma once
#include "Events.h"
#include "Token.hpp"
#include "ofMain.h"
#include <map>
#include <memory>
#include <set>
#include <vector>

// Convierte los puntos de contacto crudos en tokens persistentes y grupos de tokens unidos.
// Reutiliza la detección existente: clusterTouches (Tools) para agrupar puntos y
// Token::orderByAngle / Token::classifyShape para identificar cada patrón.
//
// Es el único lugar del código que decide cuándo un token aparece, desaparece,
// se une o se separa; cada cambio se emite por Events::token().
class TokenTracker {
public:
	struct TrackedToken {
		int uid = -1;
		std::string label; // etiqueta del token físico ("A", "B") o la letra cruda si no está mapeada
		char rawLetter = '?'; // letra que devolvió classifyShape en el último frame
		glm::vec2 pos; // centroide en px
		bool visible = true; // false mientras está en periodo de gracia
		int missingFrames = 0;
		float lastSeen = 0; // segundos (ofGetElapsedTimef) de la última vez que se vio
		int mergeId = -1; // >= 0 si este frame vino de un grupo de puntos fusionado
		std::vector<ofVec2f> points;
		std::string pendingLabel;
		int pendingCount = 0;
	};

	struct Group {
		std::vector<int> uids;
		glm::vec2 center;
		int size() const { return (int)uids.size(); }
		bool isJoined() const { return uids.size() >= 2; }
	};

	void setup(const Token * classifier);
	void update(const std::vector<ofVec2f> & pts);
	void drawDebug() const;

	const std::vector<TrackedToken> & getTokens() const { return tokens; }
	const std::vector<Group> & getGroups() const { return groups; }
	const std::vector<glm::vec2> & getFingers() const { return fingers; }
	const TrackedToken * findToken(int uid) const;
	int groupIndexOf(int uid) const;

	// Modo ancla. Con la compuerta encendida, un token solo está activo si su etiqueta está en
	// `active` (su ancla está tocada); `releasedAt` da la hora en que empezó cada suelte.
	// Un par solo cuenta como unido si sus dos tokens están activos.
	void setGate(bool enabled, const std::set<std::string> & active, const std::map<std::string, float> & releasedAt);
	bool gateEnabled() const { return gate; }
	bool isActive(const TrackedToken & t) const { return !gate || activeLabels.count(t.label) > 0; }
	// Lo que ven los juegos: con la compuerta encendida, sin los tokens inactivos (para el juego
	// un token inactivo equivale a un token retirado). Con la compuerta apagada, el tracker completo.
	const TokenTracker & forGames() const { return gate && view ? *view : *this; }

private:
	struct Observation {
		std::string label;
		char letter = '?';
		glm::vec2 pos;
		int mergeId = -1;
		std::vector<ofVec2f> points;
	};
	struct PairState {
		bool joined = false;
		int counter = 0; // frames seguidos encajados (para confirmar una unión)
		float apartSince = -1; // desde cuándo dejaron de verse encajados (-1 = encajados)
	};

	std::vector<Observation> observe(const std::vector<ofVec2f> & pts);
	bool decodePair(const std::vector<ofVec2f> & pts, int clusterId, std::vector<Observation> & out) const;
	std::string labelFor(char letter) const;
	std::string labelBySides(const std::vector<ofVec2f> & pts) const;
	void matchObservations(std::vector<Observation> & obs);
	void updatePairs();
	void rebuildGroups();
	void emit(TokenEventArgs::Type type, const TrackedToken & a, const TrackedToken * b = nullptr, float time = -1);

	const Token * classifier = nullptr;
	std::vector<TrackedToken> tokens;
	std::vector<Group> groups;
	std::vector<glm::vec2> fingers;
	std::map<std::pair<int, int>, PairState> pairs;
	int nextUid = 1;

	bool gate = false;
	std::set<std::string> activeLabels;
	std::map<std::string, float> releasedAt;
	std::shared_ptr<TokenTracker> view;
};
