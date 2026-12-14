#include "App.hpp"

namespace Application
{
	void Application::CreateScrew(bool const& isISO, Engine::ScrewGrade const& grade, Engine::HeadType const& headType, double const& P, double const& L, double const& Lf, double const& d, double const& d2,
		double const& d3, double const& ds, double const& d0, double const& alpha, Engine::MechanicalProperties const& mechanicalProperties) noexcept
	{
		screw_ = std::make_unique<Engine::Screw>(isISO, grade, headType, P, L, Lf, d, d2, d3, ds, d0, alpha, mechanicalProperties);
	}

	void Application::CreateNut(Engine::NutGrade const& grade, bool const& isNut, double const& e, double const& d0, double const& D, double const& Cf, Engine::MechanicalProperties const& mechanicalProperties) noexcept
	{
		nut_ = std::make_unique<Engine::Nut>(grade, e, d0, D, Cf, mechanicalProperties);
	}
	
	void Application::CreateThreadedHole(bool const& isNut, double const& Lteff, double const& Lth, double const& Dnmin, Engine::MechanicalProperties const& mechanicalProperties) noexcept
	{
		threadedHole_ = std::make_unique<Engine::ThreadedHole>(Lteff, Lth, Dnmin, mechanicalProperties);
	}

	void Application::CreateClampedParts(std::vector <Engine::ClampedPart> const& clampedParts) noexcept
	{
		clampedParts_ = clampedParts;
	}

	void Application::CreateWasher(Engine::WasherLocation const& loc, double const& d1, double const& d2, double const& e, Engine::MechanicalProperties const& mechanicalProperties) noexcept
	{
		if (loc == Engine::WasherLocation::HEAD)
		{
			headWasher_ = std::make_unique<Engine::Washer>(loc, d1, d2, e, mechanicalProperties);
		}

		if (loc == Engine::WasherLocation::NUT)
		{
			nutWasher_ = std::make_unique<Engine::Washer>(loc, d1, d2, e, mechanicalProperties);
		}
	}

	void Application::CreateFrictionCoefficients(Engine::Friction const& threadCoef, Engine::Friction const& headCoef) noexcept
	{
		threadCoef_ = std::make_unique<Engine::Friction>(threadCoef);
		headCoef_ = std::make_unique<Engine::Friction>(headCoef);
	}

	void Application::CreateLoadCase(unsigned int const& load, unsigned int const& frame, double const& Fadyn, double const& Famax, double const& Ftmax) noexcept
	{
		loadCase_ = std::make_unique<Engine::LoadCase>(load, frame, Fadyn, Famax, Ftmax);
	}

	void Application::CreateTorque(double const& T, double const& Tol, double const& angle, double const& disp) noexcept
	{
		torque_ = std::make_unique<Engine::Torque>(T, Tol, angle, disp);
	}

	void Application::SetBoltAssembly()
	{
		boltAssembly_ = std::make_unique<Engine::BoltAssembly>(isNut_, *screw_, *nut_, *threadedHole_, clampedParts_,
			*headWasher_, *nutWasher_, *threadCoef_, *headCoef_, *loadCase_, *torque_);
	}

	void Application::Init() noexcept
	{
		// *****************************************************************************************
		//                                      EXAMPLES
		// *****************************************************************************************
		
		isNut_ = true;
		//******
		// Screw
		//******
		bool isISO = true;										   // Bolt type
		Engine::ScrewGrade screwGrade = Engine::ScrewGrade::C10_9; // Grade
		Engine::HeadType headType = Engine::HeadType::Cylindrical; // Head Type
		double P = 1.5;											   // Thread Pitch
		double L = 120;											   // Length
		double Lf = 80;											   // Threaded Length
		double d = 14;											   // Nominal Diameter
		double d2 = 13.02;										   // Thread Flank Diameter
		double d3 = 12.15;										   // Threaded End Diameter
		double ds = 14;											   // Diameter Of The Smooth Section
		double d0bolt = 27.6;									   // Support Diameter Under The Head
		double alpha = 60;										   // Angle

		Engine::MechanicalProperties ScrewMechProp{210000, 900};

		CreateScrew(isISO, screwGrade, headType, P, L, Lf, d, d2 ,d3, ds, d0bolt, alpha, ScrewMechProp);

		//****
		// Nut
		//****
		Engine::NutGrade nutGrade{ Engine::NutGrade::C10 };
		double e = 15.9;     // Thickness
		double d0nut = 27.6; // Contact Diameter
		double D = 27.6;     // External Diameter
		double Cf = 20;      // Brake Torque

		Engine::MechanicalProperties NutMechProp{210000, 900};

		CreateNut(nutGrade, isNut_, e, d0nut, D, Cf, NutMechProp);

		//**************
		// Threaded Hole
		//**************
		double Lteff = 0; // Implantation Length Of Bolt
		double Lth = 0;   // Threaded Length
		double Dnmin = 0; // External Diameter

		Engine::MechanicalProperties ThreadedHoleProp{210000, 900};

		CreateThreadedHole(isNut_, Lteff, Lth, Dnmin, ThreadedHoleProp);

		//**************
		// Clamped Parts
		//**************

		std::vector <Engine::ClampedPart> clampedParts{};

		//Part 1
		double dh1 = 17;       // Hole diameter
		double nupmin1 = 0.18; // Friction coefficient
		double ep1 = 62.6;     // Thickness
		double length1 = 45;
		double width1 = 45;

		Engine::MechanicalProperties P1MechProp{210000, 215};

		Engine::ClampedPart part1 = Engine::ClampedPart{ dh1, nupmin1, ep1, length1, width1, P1MechProp, std::min(d0bolt, d0nut) };
		clampedParts.push_back(part1);

		//Part 2
		double dh2 = 17;       // Hole diameter
		double nupmin2 = 0.18; // Friction coefficient
		double ep2 = 32.5;     // Thickness
		double length2 = 45;
		double width2 = 45;

		Engine::MechanicalProperties P2MechProp{210000, 400};

		Engine::ClampedPart part2 = Engine::ClampedPart{ dh2, nupmin2, ep2, length2, width2, P2MechProp, std::min(d0bolt, d0nut) };
		clampedParts.push_back(part2);

		CreateClampedParts(clampedParts);

		//*******
		// Washer
		//*******
		double d1washer = 0; // Hole Diameter    
		double d2washer = 0; // External Diameter
		double ewasher = 0;  // Compressed Thickness

		Engine::MechanicalProperties washerMechProp{0, 0};
		CreateWasher(Engine::WasherLocation::NUT, d1washer, d2washer, ewasher, washerMechProp);
		CreateWasher(Engine::WasherLocation::HEAD, d1washer, d2washer, ewasher, washerMechProp);

		//****************
		// Friction Thread
		//****************
		double nuThread = 0.15;   // coefficient
		double dispThread = 0.03; // dispersion
		Engine::Friction threadFriction{ nuThread, dispThread };

		//**************
		// Friction Head
		//**************
		double nuHead = 0.15;   // coefficient
		double dispHead = 0.03; // dispersion
		Engine::Friction headFriction{ nuHead, dispHead };

		CreateFrictionCoefficients(threadFriction, headFriction);
		//*********
		// LoadCase
		//*********
		unsigned int load = 1;
		unsigned int frame = 2;
		double Fadyn = 0;    // Axial Dynamic Load
		double Famax = 0;    // Max Axial Load
		double Ftmax = 8000; // Max Transversal Load

		CreateLoadCase(load, frame, Fadyn, Famax, Ftmax);

		//*******
		// Torque
		//*******
		double T = 210;	  // Tightening Torque
		double Tol = 20;  // Tolerance in %
		double angle = 0; // Angle Tightening
		double disp = 0;  // Dispersion

		CreateTorque(T, Tol, angle, disp);

		SetBoltAssembly();

		//**********************
		// Compute Flexibilities
		//**********************
		boltAssembly_->SetEquivalentLengths();

		//*************************
		// Compute Compressive Cone
		//*************************
		boltAssembly_->SetTanPhi();
		boltAssembly_->ComputeConeHeight();
		boltAssembly_->InitCompressiveCones();
		boltAssembly_->ComputeBoltFlexibilities();
		boltAssembly_->ComputeFlexibilities();

		//*************
		// Compute beta
		//*************
		boltAssembly_->ComputeBeta();

		//***************
		// Compute lambda
		//***************
		boltAssembly_->ComputeLambda();
	}
}