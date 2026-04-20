#include "Friction.hpp"

namespace Engine
{
	Friction::Friction(double const &nu, double const &disp)
	{
		nu_ = nu;
		disp_ = disp;
	}
}