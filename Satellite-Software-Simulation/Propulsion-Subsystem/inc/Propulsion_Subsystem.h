/**
 * @file Propulsion_Subsystem.h
 * @brief header file for class Propulsion_Subsystem
 */

#pragma once

#include "Propulsion_SubsystemCommandInterface.h"
#include "Propulsion_SubsystemListenerInterface.h"
#include "Thruster.h"
#include <memory>

/** 
 * @class Propulsion_Subsystem
 * @brief Propulsion_Subsystem class represents the Propulsion Subsystem.
 * 
 * Propulsion_Subsystem class represents the Propulsion Subsystem.
 * This subsystem It is responsible to control the thruster that is used to move the satellite
 *
 * Propulsion_Subsystem class implements the Propulsion_SubsystemCommandInterface, that is used by satellite application.
 *
 * The control of the thruster delegated to Thruster class instance.
 * 
*/

class Propulsion_Subsystem : public Propulsion_SubsystemCommandInterface {
public:
    
	Propulsion_Subsystem() = delete; /**< prevent using default constructor */
	Propulsion_Subsystem(Propulsion_SubsystemListenerInterface* notification_listener);
	~Propulsion_Subsystem();

	// Propulsion_SubsystemCommandInterface implementation
	CommandInitiationResult ExecuteCommand(std::shared_ptr<PropulsionSubsystemCommand> command) override final;


private:
	Thruster m_thruster;
};
