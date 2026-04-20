#include "Washer.hpp"

namespace Engine
{
	Washer::Washer(WasherLocation const &loc, double const &d1, double const &d2, double const &e, MechanicalProperties const &mechanicalProperties) noexcept
	{
		loc_ = loc;
		d1_ = d1;
		d2_ = d2;
		e_ = e;

		mechanicalProperties_ = mechanicalProperties;
	}
}