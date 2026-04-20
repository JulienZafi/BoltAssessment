#pragma once

namespace Engine
{
	class CompressiveCone
	{
	public:
		CompressiveCone() = default;
		~CompressiveCone() = default;

		void InitCompressiveCone(double const& Dp, double const& tanPhi, double const& tanPhip, double const& H, double const& h) noexcept;
		void SetD0sup(double const& d0sup);
		void SetD0inf(double const& d0inf);
		[[nodiscard]] inline const double GetD0sup() const noexcept { return d0sup_; }
		[[nodiscard]] inline const double GetD0inf() const noexcept { return d0inf_; }

	private:
		double Dp_;
		double tanPhi_;
		double tanPhip_;
		double H_;
		double h_;
		double d0sup_; // Diameter sup 
		double d0inf_; // Diameter inf
		double Lvsup_; // Thickness sup
		double Lvinf_; // Thickness inf
		double Lh_;    // Thickness cylinder
	};
}