#include "Washer.hpp"

namespace Engine
{
	Washer::Washer(WasherLocation const &loc, double const &d1, double const &d2, double const &e, MechanicalProperties const &mechanicalProperties) noexcept
	{
		loc_ = loc;
		d1_ = d1;
		d2_ = d2;
		e_ = e;

		mechanicalProperties_ = mechanicalProperties;
		Sp_ = 0;
	}
	void Washer::SetCompressiveCone(double const& Dp, double const& tanPhi, double const& tanPhip, double const& H, double const& h) noexcept
	{
		compressiveCone_ = CompressiveCone::CompressiveCone(Dp, tanPhi, tanPhip, H, h);
	}

	void Washer::SetCompressiveConeD0sup(double const& d0sup) noexcept
	{
		compressiveCone_.SetD0sup(d0sup);
	}

	void Washer::SetCompressiveConeD0inf(double const& d0inf) noexcept
	{
		compressiveCone_.SetD0inf(d0inf);
	}

	void Washer::ComputeCompressiveConeShapes() noexcept
	{
		compressiveCone_.ComputeShapes(e_);
	}

	void Washer::ComputeFlexibility() noexcept
	{
		if (e_ <= 0)   // pas de rondelle
		{
			Sp_ = 0;
		}
		else
		{
			compressiveCone_.ComputeFlexibility(d1_, mechanicalProperties_.GetYoungModulus());
			Sp_ = compressiveCone_.GetSp();
		}
	}
}