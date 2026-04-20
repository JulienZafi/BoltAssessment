#include "LoadCase.hpp"

namespace Engine
{
	LoadCase::LoadCase(unsigned int const &load, unsigned int const &frame, double const &Fadyn, double const &Famax, double const &Ftmax) noexcept
	{
		load_ = load;
		frame_ = frame;
		Fadyn_ = Fadyn;
		Famax_ = Famax;
		Ftmax_ = Ftmax;
	}
}