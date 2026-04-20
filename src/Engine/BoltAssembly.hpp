#pragma once

#include "ClampedPart.hpp"
#include "Friction.hpp"
#include "LoadCase.hpp"
#include "Nut.hpp"
#include "Screw.hpp"
#include "ThreadedHole.hpp"
#include "Torque.hpp"
#include "Washer.hpp"

#include <vector>

namespace Engine
{
	class BoltAssembly
	{
	public:
<<<<<<< HEAD
		BoltAssembly() = default;
=======
		BoltAssembly() = delete;
>>>>>>> Debug and updateAdd files via upload
		BoltAssembly(bool const &isNut, Screw const &screw, Nut const &nut, ThreadedHole const &threadedHole, std::vector<ClampedPart> const &clampedParts,
				Washer const &washer, Friction const &threadCoef, Friction const &headCoef, LoadCase const &loadCase, Torque const &torque) noexcept;
		~BoltAssembly() = default;

		void SetEquivalentLengths() noexcept;
		void ComputeBoltFlexibilities() noexcept;
		void SetTanPhi() noexcept;
		void ComputeConeHeight() noexcept;
		void InitCompressiveCones() noexcept;
		void SetCompressiveConeD0sup() noexcept;
		void SetCompressiveConeD0inf() noexcept;
<<<<<<< HEAD
=======
		void ComputeBeta() noexcept;
		void ComputeLambda() noexcept;
>>>>>>> Debug and updateAdd files via upload

	private:
		bool isNut_;
		Screw screw_;
		Nut nut_;
		ThreadedHole threadedHole_;
		std::vector<ClampedPart> clampedParts_;
		Washer washer_;
		Friction threadCoef_;
		Friction headCoef_;
		LoadCase loadCase_;
		Torque torque_;

		// Lengths
		double Lh_;  // Equivalent Length Of Bolt Head
		double Ls_;  // Length Of Smooth Part
		double Ln1_; // Equivalent Length Of Engaged Threads for bolt
		double Ln2_; // Equivalent Length Of Engaged Threads for nut/threaded hole
	
		// Flexibilities
		double Sh_;  // Head
		double Sds_; // Smooth Part
		double Sth_; // Thread
		double Sn1_; // Engaged Threads (bolt)
		double Sn2_; // Engaged Threads (Nut)
<<<<<<< HEAD
=======
		double Sb_;  // Bolt flexibility
>>>>>>> Debug and updateAdd files via upload

		// Compressive Flexibilities
		double d0Bolt_;
		double d0Nut_;
		double tanPhi_;  // Angle Of Cone d0bolt
		double tanPhip_; // Angle Of Cone d0Nut
		double Lp_;      // Total Thickness Of Clamped Parts
		double Dp_;      // Max Diameter Of Clamped Parts
		double H_;		 // Height Of Cone Sup
		double h_;		 // Height Of Cone Inf
<<<<<<< HEAD
=======
		double Sp_;      // Clamped parts flexibility

		// Load introduction coefficient
		double beta_;   // Load introduction coefficient
		double lambda_; // Load factor
>>>>>>> Debug and updateAdd files via upload
	};
}