#include "Track.h"

#include <cmath>

namespace tyresim {

namespace {

td::Point<double> catmullRom(const std::vector<td::Point<double>>& points,
	std::size_t segment, double t)
{
	const std::size_t count = points.size();
	const auto& p0 = points[(segment + count - 1) % count];
	const auto& p1 = points[segment % count];
	const auto& p2 = points[(segment + 1) % count];
	const auto& p3 = points[(segment + 2) % count];

	const double t2 = t * t;
	const double t3 = t2 * t;
	return {
		0.5 * (2.0 * p1.x + (-p0.x + p2.x) * t +
			(2.0 * p0.x - 5.0 * p1.x + 4.0 * p2.x - p3.x) * t2 +
			(-p0.x + 3.0 * p1.x - 3.0 * p2.x + p3.x) * t3),
		0.5 * (2.0 * p1.y + (-p0.y + p2.y) * t +
			(2.0 * p0.y - 5.0 * p1.y + 4.0 * p2.y - p3.y) * t2 +
			(-p0.y + 3.0 * p1.y - 3.0 * p2.y + p3.y) * t3)
	};
}

td::Point<double> sampleAt(const std::vector<td::Point<double>>& points, double normalized)
{
	const double wrapped = normalized - std::floor(normalized);
	const double scaled = wrapped * static_cast<double>(points.size());
	const std::size_t segment = static_cast<std::size_t>(scaled) % points.size();
	return catmullRom(points, segment, scaled - std::floor(scaled));
}

double dot(const td::Point<double>& left, const td::Point<double>& right)
{
	return left.x * right.x + left.y * right.y;
}

double cross(const td::Point<double>& left, const td::Point<double>& right)
{
	return left.x * right.y - left.y * right.x;
}

td::Point<double> subtract(const td::Point<double>& left, const td::Point<double>& right)
{
	return { left.x - right.x, left.y - right.y };
}

}

Track::Track(std::size_t sampleCount)
{
	initialize(sampleCount);
}

void Track::initialize(std::size_t sampleCount)
{
	controls = {
		{ -420.0, -180.0 },
		{ -260.0, -300.0 },
		{  100.0, -300.0 },
		{  380.0, -210.0 },
		{  450.0,   20.0 },
		{  300.0,  220.0 },
		{   60.0,  300.0 },
		{ -180.0,  270.0 },
		{ -430.0,  160.0 },
		{ -500.0,  -20.0 }
	};

	if (sampleCount < 4)
		sampleCount = 4;

	trackWidth = 12.0;
	circuit.clear();
	circuit.reserve(sampleCount);
	trackLength = 0.0;

	for (std::size_t i = 0; i < sampleCount; ++i)
	{
		const double normalized = static_cast<double>(i) / static_cast<double>(sampleCount);
		const auto position = sampleAt(controls, normalized);
		const auto previous = sampleAt(controls, normalized - 1.0 / static_cast<double>(sampleCount));
		const auto next = sampleAt(controls, normalized + 1.0 / static_cast<double>(sampleCount));
		const auto incoming = subtract(position, previous);
		const auto outgoing = subtract(next, position);

		if (!circuit.empty())
		{
			const auto step = subtract(position, circuit.back().position);
			trackLength += std::sqrt(dot(step, step));
		}

		const double turn = std::atan2(cross(incoming, outgoing), dot(incoming, outgoing));
		circuit.push_back({ position, trackWidth, turn });
	}

	const auto closingStep = subtract(circuit.front().position, circuit.back().position);
	trackLength += std::sqrt(dot(closingStep, closingStep));
}

const std::vector<td::Point<double>>& Track::controlPoints() const noexcept
{
	return controls;
}

const std::vector<TrackPoint>& Track::points() const noexcept
{
	return circuit;
}

double Track::length() const noexcept
{
	return trackLength;
}

double Track::defaultWidth() const noexcept
{
	return trackWidth;
}

}
