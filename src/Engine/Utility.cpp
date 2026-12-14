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

	double ComputeCompressiveFlexibility(ShapeType const shape, double const& d0, double const& dh, double const& L, double const& tanphi, double const& E) noexcept
	{
		double Sp{ 0 };
		
		switch (shape)
		{
		case ShapeType::Cone:
			Sp = log((d0 + dh) * (d0 + 2 * L * tanphi - dh) / ((d0 - dh) * (d0 + 2 * L * tanphi + dh))) / (E * M_PI * dh * tanphi);
			break;
		case ShapeType::Cylinder:
			Sp = 4 * L / (E * M_PI * (d0 * d0 - dh * dh));
			break;
		default:
			break;
		}
			

		return Sp;
	}
}