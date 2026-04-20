#include "MechanicalProperties.hpp"

namespace Engine
{
	MechanicalProperties::MechanicalProperties(double const &E, double const &Re, double const &Rm) noexcept
	{
		E_ = E;
		Re_ = Re;
		Rm_ = Rm;
	}
};