#pragma once

#include "CompressiveCone.hpp"
#include "MechanicalProperties.hpp"

namespace Engine
{
	enum WasherLocation
	{
		NONE,
		HEAD,
		NUT,
		BOTH
	};

	class Washer
	{
	public:
		Washer() = default;
		Washer(WasherLocation const &loc, double const &d1, double const &d2, double const &e, MechanicalProperties const &mechanicalProperties) noexcept;
		~Washer() = default;
		
		void SetCompressiveCone(double const& Dp, double const& tanPhi, double const& tanPhip, double const& H, double const& h) noexcept;
		void SetCompressiveConeD0sup(double const& d0sup) noexcept;
		void SetCompressiveConeD0inf(double const& d0inf) noexcept;
		void ComputeCompressiveConeShapes() noexcept;
		void ComputeFlexibility() noexcept;

		[[nodiscard]] inline const WasherLocation GetLocation() const noexcept { return loc_; }
		[[nodiscard]] inline const double GetCompressiveConeD0sup() const noexcept { return compressiveCone_.GetD0sup(); }
		[[nodiscard]] inline const double GetCompressiveConeD0inf() const noexcept { return compressiveCone_.GetD0inf(); }
		[[nodiscard]] inline const double GetHoleDiameter() const noexcept { return d1_; }
		[[nodiscard]] inline const double GetExternalDiameter() const noexcept { return d2_; }
		[[nodiscard]] inline const double GetCompressedThickness() const noexcept { return e_; }
		[[nodiscard]] inline const MechanicalProperties GetMechanicalProperties() const noexcept { return mechanicalProperties_; }
		[[nodiscard]] inline const CompressiveCone GetCompressiveCone() const noexcept { return compressiveCone_; }
		[[nodiscard]] inline const double GetSp() const noexcept { return Sp_; }
	private:
		WasherLocation loc_;
		double d1_; // Hole Diameter    
		double d2_; // External Diameter
		double e_;  // Compressed Thickness
		double Sp_; // Compressive Flexibility

		MechanicalProperties mechanicalProperties_;

		CompressiveCone compressiveCone_;
	};
}