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

		void SetCompressiveCone(double const& Dp, double const& tanPhi, double const& tanPhip, double const& H, double const& h) noexcept;
		void SetCompressiveConeD0sup(double const& d0sup) noexcept;
		void SetCompressiveConeD0inf(double const& d0inf) noexcept;
		void ComputeCompressiveConeShapes() noexcept;
		void ComputeFlexibility() noexcept;

		[[nodiscard]] inline const double GetDp() const noexcept { return Dp_; }
		[[nodiscard]] inline const double GetCompressiveConeD0sup() const noexcept { return compressiveCone_.GetD0sup(); }
		[[nodiscard]] inline const double GetCompressiveConeD0inf() const noexcept { return compressiveCone_.GetD0inf(); }
		[[nodiscard]] inline const double GetThickness() const noexcept { return ep_; }
		[[nodiscard]] inline const CompressiveCone GetCompressiveCone() const noexcept { return compressiveCone_; }
		[[nodiscard]] inline const double GetSp() const noexcept { return Sp_; }

	private:
		double dh_;     // Hole diameter
		double nupmin_; // Friction coefficient
		double ep_;     // Thickness
		double length_;
		double width_;
		double Dp_;
		double Sp_; // Compressive Flexibility

		MechanicalProperties mechanicalProperties_;
		
		CompressiveCone compressiveCone_;
	};
}