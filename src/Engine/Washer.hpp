#pragma once

#include "MechanicalProperties.hpp"

namespace Engine
{
	enum WasherLocation
	{
		NONE,
		HEAD,
		NUT,
		BOTH
	};

	class Washer
	{
	public:
		Washer() = default;
		Washer(WasherLocation const &loc, double const &d1, double const &d2, double const &e, MechanicalProperties const &mechanicalProperties) noexcept;
		~Washer() = default;
	private:
		WasherLocation loc_;
		double d1_; // Hole Diameter    
		double d2_; // External Diameter
		double e_;  // Compressed Thickness

		MechanicalProperties mechanicalProperties_;
	};
}