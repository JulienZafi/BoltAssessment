#define _USE_MATH_DEFINES

#include "Utility.hpp"

#include <cmath>

namespace Engine
{
	double ComputeCircularSection(double const& diameter) noexcept
	{
		double section{ M_PI * diameter * diameter / 4 };

		return section;
	}

	double ComputeQuadraticMoment(double const& diameter) noexcept
	{
		double quadraticMoment{ M_PI * std::pow(diameter, 4) / 64 };

		return quadraticMoment;
	}

	double ComputeFlexibility(double const& l, double const& E, double const& A) noexcept
	{
		double flexibility{ l / (E * A) };

		return flexibility;
	}
}