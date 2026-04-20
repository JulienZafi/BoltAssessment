#include "ThreadedHole.hpp"

namespace Engine
{
	ThreadedHole::ThreadedHole(double const &Lteff, double const &Lth, double const &Dnmin, MechanicalProperties const &mechanicalProperties) noexcept
	{
		Lteff_ = Lteff;
		Lth_ = Lth;
		Dnmin_ = Dnmin;

		mechanicalProperties_ = mechanicalProperties;
	}
}