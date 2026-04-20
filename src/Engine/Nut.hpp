#pragma once

#include "MechanicalProperties.hpp"

namespace Engine
{
	enum NutGrade
	{
		C4,
		C5,
		C6,
		C8,
		C10,
		C12
	};

	class Nut
	{
	public:
		Nut() = default;
		Nut(NutGrade const &grade, double const &e, double const &d0, double const &D, double const &Cf, MechanicalProperties const &mechanicalProperties) noexcept;
		~Nut() = default;

		[[nodiscard]] inline const double GetYoungModulus() const noexcept { return mechanicalProperties_.GetYoungModulus(); }
		[[nodiscard]] inline const double GetD0() const noexcept { return d0_; }

	private:
		NutGrade grade_;
		double e_;      // Thickness
		double d0_;     // Contact Diameter
		double D_;      // External Diameter
		double Cf_;     // Brake Torque
 
		MechanicalProperties mechanicalProperties_;
	};
}