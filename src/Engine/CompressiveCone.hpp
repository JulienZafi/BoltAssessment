#pragma once

namespace Engine
{
	class CompressiveCone
	{
	public:
		CompressiveCone() = default;
		CompressiveCone(double const& Dp, double const& tanPhi, double const& tanPhip, double const& H, double const& h) noexcept;
		~CompressiveCone() = default;

		void ComputeShapes(double const& e) noexcept;
		void ComputeFlexibility(double const &dh, double const &E) noexcept;

		void SetD0sup(double const& d0sup);
		void SetD0inf(double const& d0inf);

		[[nodiscard]] inline const double Getd0sup() const noexcept { return d0sup_; }
		[[nodiscard]] inline const double Getd0cyl() const noexcept { return d0cyl_; }
		[[nodiscard]] inline const double Getd0inf() const noexcept { return d0inf_; }
		[[nodiscard]] inline const double GetLvsup() const noexcept { return Lvsup_; }
		[[nodiscard]] inline const double GetLvinf() const noexcept { return Lvinf_; }
		[[nodiscard]] inline const double GetSp() const noexcept { return Sp_; }
		[[nodiscard]] inline const double GetLh() const noexcept { return Lh_; }
		[[nodiscard]] inline const double GetD0sup() const noexcept { return d0sup_; }
		[[nodiscard]] inline const double GetD0inf() const noexcept { return d0inf_; }

	private:
		double Dp_;
		double tanPhi_;
		double tanPhip_;
		double H_;
		double h_;
		double d0sup_; // Diameter sup 
		double d0cyl_; // Diameter cylinder
		double d0inf_; // Diameter inf
		double Lvsup_; // Thickness sup
		double Lvinf_; // Thickness inf
		double Lh_;    // Thickness cylinder
		double Sp_; // Compressive Flexibility
	};
}