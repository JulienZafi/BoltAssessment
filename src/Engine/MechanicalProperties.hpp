#pragma once

namespace Engine
{
	class MechanicalProperties
	{
	public:
		MechanicalProperties() = default;
		MechanicalProperties(double const &E, double const &Re, double const &Rm = 0) noexcept;
		~MechanicalProperties() = default;

		[[nodiscard]] inline const double GetYoungModulus() const noexcept { return E_; }
		[[nodiscard]] inline const double GetYieldStrength() const noexcept { return Re_; }
		[[nodiscard]] inline const double GetTensileStrength() const noexcept { return Rm_; }

	private:
		double E_;  // Young Modulus
		double Re_; // Yield Strength
		double Rm_; // Tensile Strength
	};
};