#include <algorithm>

#include "Screw.hpp"
#include "Utility.hpp"

namespace Engine
{
	Screw::Screw(bool const &isISO, ScrewGrade const &grade, HeadType const &headType, double const &P, double const &L, double const &Lf, double const &d, double const &d2,
		double const &d3, double const &ds, double const &d0, double const &alpha, MechanicalProperties const &mechanicalProperties) noexcept
	{
		isISO_ = isISO;
		grade_ = grade;
		headType_ = headType;
		P_ = P;
		L_ = L;
		Lf_ = Lf;
		d_ = d;

		if (d2 == 0)
		{
			d2_ = d_ - 0.6495 * P_;
		}
		else
		{
			d2_ = d2;
		}
		
		if (d3 == 0)
		{
			d3_ = d_ - 1.2268 * P_;
		}
		else
		{
			d3_ = d3;
		}
		
		deq_ = (d2 + d3) / 2;
		ds_ = ds;
		deq_ = std::min(ds_, deq_);

		d0_ = d0;
		alpha_ = alpha;

		mechanicalProperties_ = mechanicalProperties;

		As_ = ComputeCircularSection(deq_);
		A3_ = ComputeCircularSection(d3_);
		Ads_ = ComputeCircularSection(ds_);
	}
}
