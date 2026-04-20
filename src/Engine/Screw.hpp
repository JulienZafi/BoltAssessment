#pragma once

#include "MechanicalProperties.hpp"

namespace Engine
{
	enum ScrewGrade
	{
		C3_6,
		C4_6,
		C4_8,
		C5_6,
		C5_8,
		C6_8,
		C8_8,
		C9_8,
		C10_9,
		C12_9
	};

	enum HeadType
	{
		Cylindrical,
		Hexagonal
	};

	class Screw
	{
	public:
		Screw() = default;
		Screw(bool const &isISO, ScrewGrade const &grade, HeadType const &headType, double const &P, double const &L, double const &Lf, double const &d, double const &d2,
			double const &d3, double const &ds, double const &d0, double const &alpha, MechanicalProperties const &mechanicalProperties) noexcept;
		~Screw() = default;

		[[nodiscard]] inline const HeadType GetHeadType() const noexcept { return headType_; }
		[[nodiscard]] inline const double GetDiameter() const noexcept { return d_; }
		[[nodiscard]] inline const double GetYoungModulus() const noexcept { return mechanicalProperties_.GetYoungModulus(); }
		[[nodiscard]] inline const double GetTotalLength() const noexcept { return L_; }
		[[nodiscard]] inline const double GetThreadedLength() const noexcept { return Lf_; }
		[[nodiscard]] inline const double GetAds() const noexcept { return Ads_; }
		[[nodiscard]] inline const double GetA3() const noexcept { return A3_; }
		[[nodiscard]] inline const double GetD0() const noexcept { return d0_; }

	private:
		bool isISO_;        // Bolt type
		ScrewGrade grade_;  // Grade
		HeadType headType_; // Head Type
		double P_;			// Thread Pitch
		double L_;			// Length
		double Lf_;			// Threaded Length
		double d_;			// Nominal Diameter
		double deq_;        // equivalent diameter
		double d2_;			// Thread Flank Diameter
		double d3_;			// Threaded End Diameter
		double ds_;			// Diameter Of The Smooth Section
		double d0_;			// Support Diameter Under The Head
		double alpha_;		// Angle

		MechanicalProperties mechanicalProperties_;
	
		// Section
		double As_; // Thread resistant section
		double A3_; // Threaded End resistant section
		double Ads_; // Smooth section
		
		// Flexibility
		double Sb_head_;
		double Sb_smooth_;
		double Sb_th_free_;
		double Sb_th_engaged_;
		double Sn_th_engaged_;
	};
}