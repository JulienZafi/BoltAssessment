#include "BoltAssembly.hpp"

#include "Utility.hpp"

namespace Engine
{
	BoltAssembly::BoltAssembly(bool const& isNut, Screw const& screw, Nut const& nut, ThreadedHole const& threadedHole, std::vector<ClampedPart> const& clampedParts,
		Washer const& headWasher, Washer const& nutWasher, Friction const& threadCoef, Friction const& headCoef, LoadCase const& loadCase, Torque const& torque) noexcept
	{
		isNut_ = isNut;
		screw_ = screw;
		nut_ = nut;
		threadedHole_ = threadedHole;
		clampedParts_ = clampedParts;
		nutWasher_ = nutWasher;
		headWasher_ = headWasher;
		threadCoef_ = threadCoef;
		headCoef_ = headCoef;
		loadCase_ = loadCase;
		torque_ = torque;

		Sp_ = 0;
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
		Lp_ = nutWasher_.GetCompressedThickness() + headWasher_.GetCompressedThickness();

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
			tanPhip_ = 0.348 + 0.013 * log(Lp_ / d0Nut_) + 0.193 * log(Dp_ / d0Nut_);
		}
	}

	void BoltAssembly::ComputeConeHeight() noexcept
	{
		H_ = (Lp_ * tanPhip_ + (d0Nut_ - d0Bolt_) / 2) / (tanPhi_ + tanPhip_);
		h_ = Lp_ - H_;
	}

	void BoltAssembly::InitCompressiveCones() noexcept
	{
		// Washer sup
		double d0sup{ d0Bolt_ };
		double d_headWasher{ headWasher_.GetExternalDiameter() };
		double e_headWasher{ headWasher_.GetCompressedThickness() };
		if (d_headWasher > 0)
		{
			headWasher_.SetCompressiveCone(d_headWasher, tanPhi_, tanPhip_, H_, h_);
			headWasher_.SetCompressiveConeD0inf(std::min({ d_headWasher, d0sup + 2 * tanPhi_ * e_headWasher, d0Nut_ + 2 * tanPhip_ * (Lp_ - e_headWasher) }));
			headWasher_.SetCompressiveConeD0sup(d0sup);
		}
		else
		{
			headWasher_.SetCompressiveConeD0inf(d0sup);
			headWasher_.SetCompressiveConeD0sup(d0sup);
		}

		// Washer inf
		double d0inf{ d0Nut_ };
		double d_nutWasher{ nutWasher_.GetExternalDiameter() };
		double e_nutWasher{ nutWasher_.GetCompressedThickness() };
		if (d_nutWasher > 0)
		{
			nutWasher_.SetCompressiveCone(d_nutWasher, tanPhi_, tanPhip_, H_, h_);
			nutWasher_.SetCompressiveConeD0inf(d0inf);
			nutWasher_.SetCompressiveConeD0sup(std::min({ d_nutWasher, d0inf + 2 * tanPhip_ * e_nutWasher, d0Bolt_ + 2 * tanPhi_ * (Lp_ - e_nutWasher) }));
		}
		else
		{
			nutWasher_.SetCompressiveConeD0inf(d0inf);
			nutWasher_.SetCompressiveConeD0sup(d0inf);
		}

		// Clamped Parts
		std::size_t const n{ std::size(clampedParts_) };
		if (n == 0)
		{
			return;
		}

		// 1) From nut to head : max diameter to impose
		std::vector<double> dLim(n);
		dLim[n - 1] = std::min(nutWasher_.GetCompressiveConeD0sup(), clampedParts_[n - 1].GetDp());
		for (std::size_t i{ n - 1 }; i > 0; --i)
		{
			dLim[i - 1] = std::min({ clampedParts_[i - 1].GetDp(), clampedParts_[i].GetDp(),
				dLim[i] + 2 * tanPhip_ * clampedParts_[i].GetThickness() });
		}

		// 2) From head to nut : actual diameters
		d0sup = std::min({ headWasher_.GetCompressiveConeD0inf(), clampedParts_[0].GetDp(),
			dLim[0] + 2 * tanPhip_ * clampedParts_[0].GetThickness() });
		headWasher_.SetCompressiveConeD0inf(d0sup);

		for (std::size_t i{ 0 }; i < n; ++i)
		{
			auto& clampedPart{ clampedParts_[i] };
			clampedPart.SetCompressiveCone(clampedPart.GetDp(), tanPhi_, tanPhip_, H_, h_);

			d0inf = std::min(dLim[i], d0sup + 2 * tanPhi_ * clampedPart.GetThickness());
			clampedPart.SetCompressiveConeD0sup(d0sup);
			clampedPart.SetCompressiveConeD0inf(d0inf);
			clampedPart.ComputeCompressiveConeShapes();

			d0sup = d0inf;
		}
		nutWasher_.SetCompressiveConeD0sup(d0inf);

		if (d_headWasher > 0)
		{
			headWasher_.ComputeCompressiveConeShapes();
		}
		if (d_nutWasher > 0)
		{
			nutWasher_.ComputeCompressiveConeShapes();
		}
	}

	void BoltAssembly::ComputeFlexibilities() noexcept
	{
		headWasher_.ComputeFlexibility();
		nutWasher_.ComputeFlexibility();
		Sp_ = headWasher_.GetSp() + nutWasher_.GetSp();
		for (auto &clampedPart : clampedParts_)
		{
			clampedPart.ComputeFlexibility();
			Sp_ = Sp_ + clampedPart.GetSp();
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
		lambda_ = lambda_ = beta_ * Sp_ / (Sp_ + Sb_);
	}
}