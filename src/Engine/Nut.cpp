#include "Nut.hpp"

namespace Engine
{
	Nut::Nut(NutGrade const& grade, double const &e, double const &d0, double const &D, double const &Cf, MechanicalProperties const &mechanicalProperties) noexcept
	{
		grade_ = grade;
		e_ = e;
		d0_ = d0;
		D_ = D;
		Cf_ = Cf;

		mechanicalProperties_ = mechanicalProperties;
	}
}