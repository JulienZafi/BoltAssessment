#include "MechanicalProperties.hpp"

namespace Engine
{
	MechanicalProperties::MechanicalProperties(double const &E, double const &Re, double const &Rm = 0)
	{
		E_ = E;
		Re_ = Re;
		Rm_ = Rm;
	}
};