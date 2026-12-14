#include "ClampedPart.hpp"

#include <algorithm>

namespace Engine
{
	ClampedPart::ClampedPart(double const &dh, double const &nupmin, double const &ep, double const &length, double const &width, MechanicalProperties const &mechanicalProperties, double const &d0) noexcept
	{
		dh_ = dh;
		nupmin_ = nupmin;
		ep_ = ep;
		length_ = std::min(length, 3 * d0);
		width_ = std::min(width, 3 * d0);
		Dp_ = (length_ + width_) / 2;

		mechanicalProperties_ = mechanicalProperties;

		Sp_ = 0;
	}

	void ClampedPart::SetCompressiveCone(double const& Dp, double const& tanPhi, double const& tanPhip, double const& H, double const& h) noexcept
	{
		compressiveCone_ = CompressiveCone::CompressiveCone(Dp, tanPhi, tanPhip, H, h);
	}

	void ClampedPart::SetCompressiveConeD0sup(double const& d0sup) noexcept
	{
		compressiveCone_.SetD0sup(d0sup);	
	}
	void ClampedPart::SetCompressiveConeD0inf(double const& d0inf) noexcept
	{
		compressiveCone_.SetD0inf(d0inf);
	}

	void ClampedPart::ComputeCompressiveConeShapes() noexcept
	{
		compressiveCone_.ComputeShapes(ep_);
	}

	void ClampedPart::ComputeFlexibility() noexcept
	{
		compressiveCone_.ComputeFlexibility(dh_, mechanicalProperties_.GetYoungModulus());
		Sp_ = compressiveCone_.GetSp();
	}
}