#pragma once

#include "CompressiveCone.hpp"
#include "MechanicalProperties.hpp"

namespace Engine
{
	class ClampedPart
	{
	public:
		ClampedPart() = default;
		ClampedPart(double const &dh, double const &nupmin, double const &ep, double const &length, double const &width, MechanicalProperties const &mechanicalProperties, double const &d0) noexcept;
		~ClampedPart() = default;

		void InitCompressiveCone(double const& Dp, double const& tanPhi, double const& tanPhip, double const& H, double const& h) noexcept;
		void SetCompressiveConeD0sup(double const& d0sup) noexcept;
		void SetCompressiveConeD0inf(double const& d0inf) noexcept;
		[[nodiscard]] inline const double GetDp() const noexcept { return Dp_; }
		[[nodiscard]] inline const double GetThickness() const noexcept { return ep_; }
		[[nodiscard]] inline const CompressiveCone GetCompressiveCone() const noexcept { return compressiveCone_; }

	private:
		double dh_;     // Hole diameter
		double nupmin_; // Friction coefficient
		double ep_;     // Thickness
		double length_;
		double width_;
		double Dp_;

		MechanicalProperties mechanicalProperties_;
		
		CompressiveCone compressiveCone_;
	};
}