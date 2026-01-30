/**
 * @file main.cpp
 * @brief main program file for satellite simulation.
 */

#include "SatelliteSubsystemController.h"
#include "ADCS_Subsystem.h"
#include "Propulsion_Subsystem.h"
#include <iostream>
#include <atomic>

using namespace std;

// Global variable to simulate error in subsystem.
std::atomic<bool> g_subsystemInternalErrorFlag;

int main()
{
	g_subsystemInternalErrorFlag = false;
	cout << endl;
	cout << "*********************************************************************************************************" << endl;
	cout << endl;
	cout << "                                 SATELLITE SIMULATION EXECUTION                                          " << endl;
	cout << endl;
	cout << "*********************************************************************************************************" << endl;
	cout << endl;

	// Create SatelliteSubsystemController instance that controls the satellite subsystems
	SatelliteSubsystemController satellite_subsystemController;

	// Create ADCS_Subsystem instance.
	// SatelliteSubsystemController instance address is given as ADCS_SubsystemListenerInterface* in the constructor.
	// So ADCS_Subsystem instance will call notification functions defined in ADCS_SubsystemListenerInterface
	// and SatelliteSubsystemController implements these notifications.
	ADCS_Subsystem adcs_subsystem(&satellite_subsystemController);

	// Create Propulsion_Subsystem instance.
	// SatelliteSubsystemController instance address is given as Propulsion_SubsystemListenerInterface* in the constructor.
	// So Propulsion_Subsystem instance will call notification functions defined in Propulsion_SubsystemListenerInterface
	// and SatelliteSubsystemController implements these notifications.
	Propulsion_Subsystem propusion_subsystem(&satellite_subsystemController);

	// The ADCS_Subsystem instance address is given to SatelliteSubsystemController instance as ADCS_SubsystemCommandInterface*.
	// So SatelliteSubsystemController will use ADCS_SubsystemCommandInterface* to control the ADCS subsystem.
	satellite_subsystemController.addAdcsSubsystem(&adcs_subsystem);

	// The Propulsion_Subsystem instance address is given to SatelliteSubsystemController instance as Propulsion_SubsystemCommandInterface*.
	// So SatelliteSubsystemController will use Propulsion_SubsystemCommandInterface* to control the Propulsion subsystem.
	satellite_subsystemController.addPropulsionSubsystem(&propusion_subsystem);

	// Start executing different subsystem control use cases.
	satellite_subsystemController.StartControl();

	return 0;
}