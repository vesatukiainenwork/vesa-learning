/**
 * @file Propulsion_SubsystemCommandInterface.h
 * @brief header file for Propulsion Subsystem command interface
 */

#pragma once

#include "Propulsion_SubsystemCommand.h"
#include <memory>

/** 
 * @class Propulsion_SubsystemCommandInterface
 * @brief Propulsion Subsystem interface
 * 
 * Propulsion_SubsystemCommandInterface provides function to control the the Propulsion_Subsystem.
 * 
 * The interface is asynchronous. The notifications of command handling state changes
 * will be informed as function callbacks. See header file Propulsion_SubsystemListenerInterface.h.
 * The user of Propulsion_SubsystemCommandInterface need to implement the callback functions defined in
 * Propulsion_SubsystemListenerInterface class.
 * 
 * The user of Propulsion_SubsystemCommandInterface needs also to costruct the actual command used in the fuction
 * ExecuteCommand(std::shared_ptr<PropulsionSubsystemCommand> command)
 * 
 * The available commands are defined in:
 * 
 * Propulsion_Command_StartThrust.h
 * Propulsion_Command_GetThrustExecutionState.h
 * Propulsion_Command_CancelThrust.h
 * 
 * Example code using the interface:
 * 
 * unsigned short thrust_level = 600; // (max 100% = 10000)
 * unsigned long thrust_duration_ms = 8000; // 4000 ms
 * 
 * 	// Create start thrust command.
 * auto command = std::make_shared<PropulsionCommand_StartThrust>(thrust_level, thrust_duration_ms);
 * 
 * // Order Propulsion subsystem to execute the start thrust command.
 * m_propulsion_subsystem->ExecuteCommand(command);
 * 
*/


class Propulsion_SubsystemCommandInterface {
public:
	virtual ~Propulsion_SubsystemCommandInterface() {}

	virtual CommandInitiationResult ExecuteCommand(std::shared_ptr<PropulsionSubsystemCommand> command) = 0;

};
