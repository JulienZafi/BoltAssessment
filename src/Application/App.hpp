#pragma once

#include "Engine/BoltAssembly.hpp"
#include "Engine/ClampedPart.hpp"
#include "Engine/Friction.hpp"
#include "Engine/LoadCase.hpp"
#include "Engine/Nut.hpp"
#include "Engine/Screw.hpp"
#include "Engine/ThreadedHole.hpp"
#include "Engine/Torque.hpp"
#include "Engine/Washer.hpp"

#include <memory>

namespace Application
{
	class Application
	{
	public:
		Application() = default;
		~Application() = default;

		void CreateScrew(bool const& isISO, Engine::ScrewGrade const& grade, Engine::HeadType const& headType, double const& P, double const& L, double const& Lf, double const& d, double const& d2,
			double const& d3, double const& ds, double const& d0, double const& alpha, Engine::MechanicalProperties const& mechanicalProperties) noexcept;
		void CreateNut(Engine::NutGrade const& grade, bool const &isNut, double const& e, double const& d0, double const& D, double const& Cf, Engine::MechanicalProperties const& mechanicalProperties) noexcept;
		void CreateThreadedHole(bool const &isNut, double const& Lteff, double const& Lth, double const& Dnmin, Engine::MechanicalProperties const& mechanicalProperties) noexcept;
		void CreateClampedParts(std::vector <Engine::ClampedPart> const &clampedParts) noexcept;
		void CreateWasher(Engine::WasherLocation const& loc, double const& d1, double const& d2, double const& e, Engine::MechanicalProperties const& mechanicalProperties) noexcept;
		void CreateFrictionCoefficients(Engine::Friction const& threadCoef, Engine::Friction const& headCoef) noexcept;
		void CreateLoadCase(unsigned int const& load, unsigned int const& frame, double const& Fadyn, double const& Famax, double const& Ftmax) noexcept;
		void CreateTorque(double const &T, double const &Tol, double const &angle, double const &disp) noexcept;

		void Init() noexcept;

		void SetBoltAssembly();

		
	private:
		bool isNut_;
		std::unique_ptr <Engine::Screw> screw_;
		std::unique_ptr <Engine::Nut> nut_;
		std::unique_ptr <Engine::ThreadedHole> threadedHole_;
		std::vector<Engine::ClampedPart> clampedParts_;
		std::unique_ptr <Engine::Washer> nutWasher_;
		std::unique_ptr <Engine::Washer> headWasher_;
		std::unique_ptr <Engine::Friction> threadCoef_;
		std::unique_ptr <Engine::Friction> headCoef_;
		std::unique_ptr <Engine::LoadCase> loadCase_;
		std::unique_ptr <Engine::Torque> torque_;

		std::unique_ptr <Engine::BoltAssembly> boltAssembly_;
	};
}