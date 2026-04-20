#pragma once

namespace Engine
{
	double ComputeCircularSection(double const& diameter) noexcept;

	double ComputeQuadraticMoment(double const& diameter) noexcept;

	double ComputeFlexibility(double const& l, double const& E, double const& A) noexcept;
}