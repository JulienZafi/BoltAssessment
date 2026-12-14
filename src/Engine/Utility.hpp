#pragma once

namespace Engine
{
	enum ShapeType
	{
		Cone,
		Cylinder
	};

	double ComputeCircularSection(double const& diameter) noexcept;

	double ComputeQuadraticMoment(double const& diameter) noexcept;

	double ComputeFlexibility(double const& l, double const& E, double const& A) noexcept;

	double ComputeCompressiveFlexibility(ShapeType const shape, double const& d0, double const& d0h, double const& Lv, double const& tanphi, double const& E) noexcept;
}