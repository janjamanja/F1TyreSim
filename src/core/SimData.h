#pragma once
#include <td/Point.h>

namespace tyresim {
	struct SimSettings {
		double pneumaticCoeff{};
		double trackCoeff{};
		double optimalSliding{};
		double viewDistance{};
		bool abs{};
		bool simulation{};
	};

	struct TelemetryState {
		td::Point<double> position{};
		double angle{};
		double currWheelAngle{};
		td::Point<double> pacejkaCoordinates{};		//x je uzduzno prijanjanje pneumatika, y je ostvareno trenje
		td::Point<double> velocity{};
		double lateralGForce{};
		double longitudinalGForce{};
		double throttle{};
		double brake{};
		int lapNum{};
		double lapTime{};
	};

	struct TrackPoint {
		td::Point<double> position{};
		double width{};
		double curve{};
	};

	struct LapRecord {
		int lapNum{};
		double lapTime{};
		SimSettings conditions{};
		double avgGrip{};
		bool tireGrip{};			//true - good, false - lose
	};
}