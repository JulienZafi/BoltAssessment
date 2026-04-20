#include "Torque.hpp"

namespace Engine
{
	Torque::Torque(double const &T, double const &Tol, double const &angle, double const &disp) noexcept
	{
		T_ = T;
		Tol_ = Tol;
		angle_ = angle;
		disp_ = disp;
	}
}
