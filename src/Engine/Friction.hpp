#pragma once

namespace Engine
{
	class Friction
	{
	public:
		Friction() = default;
		Friction(double const &nu, double const &disp) noexcept;
		~Friction() = default;
	private:
		double nu_;   // coefficient
		double disp_; // dispersion
	};
}