#pragma once

namespace Engine
{
	class Torque
	{
	public:
		Torque() = default;
		Torque(double const &T, double const &Tol, double const &angle, double const &disp) noexcept;
		~Torque() = default;

	private:
		double T_;	   // Tightening Torque
		double Tol_;    // Tolerance in %
		double angle_;  // Angle Tightening
		double disp_;   // Dispersion
	};
}