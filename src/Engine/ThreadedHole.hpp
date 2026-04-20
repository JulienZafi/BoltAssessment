#pragma once

#include "MechanicalProperties.hpp"

namespace Engine
{
	class ThreadedHole
	{
	public:
		ThreadedHole() = default;
		ThreadedHole(double const &Lteff, double const &Lth, double const &Dnmin, MechanicalProperties const &mechanicalProperties) noexcept;
		~ThreadedHole() = default;

		[[nodiscard]] inline const double GetYoungModulus() const noexcept { return mechanicalProperties_.GetYoungModulus(); }

	private:
		double Lteff_; // Implantation Length Of Bolt
		double Lth_;   // Threaded Length
		double Dnmin_; // External Diameter

		MechanicalProperties mechanicalProperties_;
	};
}