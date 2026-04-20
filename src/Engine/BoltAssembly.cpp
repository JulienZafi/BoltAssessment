#include "BoltAssembly.hpp"

#include "Utility.hpp"

namespace Engine
{
	BoltAssembly::BoltAssembly(bool const& isNut, Screw const& screw, Nut const& nut, ThreadedHole const& threadedHole, std::vector<ClampedPart> const& clampedParts,
		Washer const& washer, Friction const& threadCoef, Friction const& headCoef, LoadCase const& loadCase, Torque const& torque) noexcept
	{
		isNut_ = isNut;
		screw_ = screw;
		nut_ = nut;
		threadedHole_ = threadedHole;
		clampedParts_ = clampedParts;
		washer_ = washer;
		threadCoef_ = threadCoef;
		headCoef_ = headCoef;
		loadCase_ = loadCase;
		torque_ = torque;
	}

	void BoltAssembly::SetEquivalentLengths() noexcept
	{
		HeadType headType{ screw_.GetHeadType() };
		double d{ screw_.GetDiameter() };
		double Eb{ screw_.GetYoungModulus() };
		double L{ screw_.GetTotalLength() };
		double Lf{ screw_.GetThreadedLength() };
		if (headType == HeadType::Cylindrical)
		{
			Lh_ = 0.4 * d;
		}
		else if (headType == HeadType::Hexagonal)
		{
			Lh_ = 0.5 * d;
		}

		Ls_ = L - (Lh_ + Lf);
		Ln1_ = 0.5 * d;
		if (isNut_)
		{
			Ln2_ = 0.4 * d;
		}
		else
		{
			Ln2_ = 0.33 * d;
		}
	}

	void BoltAssembly::ComputeBoltFlexibilities() noexcept
	{
		double Eb{ screw_.GetYoungModulus() };
		double En{};
		if (isNut_)
		{
			En = nut_.GetYoungModulus();
		}
		else
		{
			En = threadedHole_.GetYoungModulus();
		}
		double Ads{ screw_.GetAds() };
		double A3{ screw_.GetA3() };
		double An{ ComputeCircularSection(screw_.GetDiameter()) };

		double Lth{ Lp_ - Ls_ };
		Sh_ = ComputeFlexibility(Lh_, Eb, Ads);
		Sds_ = ComputeFlexibility(Ls_, Eb, Ads);
		Sth_ = ComputeFlexibility(Lth, Eb, A3);
		Sn1_ = ComputeFlexibility(Ln1_, Eb, A3);
		Sn2_ = ComputeFlexibility(Ln2_, En, An);

		Sb_ = Sh_ + Sds_ + Sth_ + Sn1_ + Sn2_;
	}

	void BoltAssembly::SetTanPhi() noexcept
	{
		double d{ screw_.GetDiameter() };
		d0Bolt_ = screw_.GetD0();
		d0Nut_ = nut_.GetD0();
		Dp_ = 0;
		Lp_ = 0;
		for (auto const &clampedPart : clampedParts_)
		{
			Lp_ = Lp_ + clampedPart.GetThickness();
			Dp_ = std::max(Dp_, clampedPart.GetDp());
		}

		if (isNut_)
		{
			tanPhi_ = 0.362 + 0.032 * log(Lp_ / (2 * d0Bolt_)) + 0.153 * log(Dp_ / d0Bolt_);
			tanPhip_ = 0.362 + 0.032 * log(Lp_ / (2 * d0Nut_)) + 0.153 * log(Dp_ / d0Nut_);
		}
		else
		{
			tanPhi_ = 0.348 + 0.013 * log(Lp_ / d0Bolt_) + 0.193 * log(Dp_ / d0Bolt_);
			
			d0Nut_ = d + 2 * 0.8 * d * tanPhi_;
			tanPhi_ = 0.348 + 0.013 * log(Lp_ / d0Nut_) + 0.193 * log(Dp_ / d0Nut_);
		}
	}

	void BoltAssembly::ComputeConeHeight() noexcept
	{
		H_ = (Lp_ * tanPhip_ + (d0Nut_ - d0Bolt_) / 2) / (tanPhi_ + tanPhip_);
		h_ = Lp_ - H_;
	}

	// TODO : Reflechir à une algo
	void BoltAssembly::InitCompressiveCones() noexcept
	{
		for (auto& clampedPart : clampedParts_)
		{
			clampedPart.InitCompressiveCone(Dp_, tanPhi_, tanPhip_, H_, h_);
			if (clampedPart.GetCompressiveCone().GetD0sup() == 0)
			{
				clampedPart.SetCompressiveConeD0sup(d0Bolt_);
			}
			double d0sup{ clampedPart.GetCompressiveCone().GetD0sup() };
			double Lv{ (Dp_ - d0sup) / (2 * tanPhi_) };
			double d0inf{ d0sup + 2 * tanPhi_ * Lv };
			clampedPart.SetCompressiveConeD0inf(d0inf);
		}
	}

	void BoltAssembly::ComputeBeta() noexcept
	{
		unsigned int beg{ std::min(loadCase_.GetFrame(), loadCase_.GetLoad()) - 1 };
		unsigned int end{ std::max(loadCase_.GetFrame(), loadCase_.GetLoad()) };

		double Lf{ 0 };
		for (unsigned int i{ beg }; i < end; ++i)
		{
			Lf = Lf + clampedParts_[i].GetThickness();
		}

		beta_ = Lf / Lp_;
	}

	void BoltAssembly::ComputeLambda() noexcept
	{
		lambda_ = 0;
	}
}