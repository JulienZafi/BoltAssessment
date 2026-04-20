#include "CompressiveCone.hpp"

namespace Engine
{
	void CompressiveCone::InitCompressiveCone(double const& Dp, double const& tanPhi, double const& tanPhip, double const& H, double const& h) noexcept
	{
		Dp_ = Dp;
		tanPhi_ = tanPhi;
		tanPhip_ = tanPhip;
		H_ = H;
		h_ = h;
		d0sup_ = 0;
		d0inf_ = 0;
	}

	void CompressiveCone::SetD0sup(double const& d0sup)
	{
		d0sup_ = d0sup;
	}
	
	void CompressiveCone::SetD0inf(double const& d0inf)
	{
		d0inf_ = d0inf;
	}
}