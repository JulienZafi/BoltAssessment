#pragma once

namespace Engine
{
	class LoadCase
	{
	public:
		LoadCase() = default;
		LoadCase(unsigned int const &load, unsigned int const &frame, double const &Fadyn, double const &Famax, double const &Ftmax) noexcept;
		~LoadCase() = default;

		[[nodiscard]] inline const unsigned int GetLoad() const noexcept { return load_; }
		[[nodiscard]] inline const unsigned int GetFrame() const noexcept { return frame_; }
	private:
		unsigned int load_;
		unsigned int frame_;
		double Fadyn_; // Axial Dynamic Load
		double Famax_; // Max Axial Load
		double Ftmax_; // Max Transversal Load
	};
}