#include <algorithm>

#include "CompressiveCone.hpp"
#include "Utility.hpp"

namespace Engine
{
	CompressiveCone::CompressiveCone(double const& Dp, double const& tanPhi, double const& tanPhip, double const& H, double const& h) noexcept
	{
		Dp_ = Dp;
		tanPhi_ = tanPhi;
		tanPhip_ = tanPhip;
		H_ = H;
		h_ = h;
		d0sup_ = 0;
		d0inf_ = 0;
	}

	void CompressiveCone::ComputeShapes(double const& e) noexcept
	{
		double const Hi{ std::clamp((e * tanPhip_ + (d0inf_ - d0sup_) / 2) / (tanPhi_ + tanPhip_), 0.0, e) };

		Lvsup_ = std::clamp((Dp_ - d0sup_) / (2 * tanPhi_), 0.0, Hi);       // cône sup
		Lvinf_ = std::clamp((Dp_ - d0inf_) / (2 * tanPhip_), 0.0, e - Hi);  // cône inf
		Lh_ = std::max(0.0, e - Lvsup_ - Lvinf_);                           // cylindre
		d0cyl_ = d0sup_ + 2 * tanPhi_ * Lvsup_;
	}

	void CompressiveCone::SetD0sup(double const& d0sup)
	{
		d0sup_ = d0sup;
	}
	
	void CompressiveCone::SetD0inf(double const& d0inf)
	{
		d0inf_ = d0inf;
	}

	void CompressiveCone::ComputeFlexibility(double const &dh, double const &E) noexcept
	{
		// Cone sup
		double Svsup{ ComputeCompressiveFlexibility(ShapeType::Cone, d0sup_, dh, Lvsup_, tanPhi_, E) };

		// Cylinder
		double Sh{ ComputeCompressiveFlexibility(ShapeType::Cylinder, d0cyl_, dh, Lh_, tanPhi_, E) };

		// Cone inf
		double Svinf{ ComputeCompressiveFlexibility(ShapeType::Cone, d0inf_, dh, Lvinf_, tanPhip_, E) };

		Sp_ = Svsup + Sh + Svinf;
	}
}