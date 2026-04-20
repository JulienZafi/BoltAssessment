#include "Friction.hpp"

namespace Engine
{
	Friction::Friction(double const &nu, double const &disp) noexcept
	{
		nu_ = nu;
		disp_ = disp;
	}
}