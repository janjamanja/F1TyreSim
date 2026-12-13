#pragma once

#include "SimData.h"
#include <cstddef>
#include <vector>

namespace tyresim {

class Track {
public:
	explicit Track(std::size_t sampleCount = 800);

	void initialize(std::size_t sampleCount = 800);

	const std::vector<td::Point<double>>& controlPoints() const noexcept;
	const std::vector<TrackPoint>& points() const noexcept;
	double length() const noexcept;
	double defaultWidth() const noexcept;

private:
	std::vector<TrackPoint> circuit;
	double trackLength{};
	double trackWidth{};
	std::vector<td::Point<double>> controls;
};

}
