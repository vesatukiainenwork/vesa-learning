/**
 * @file Propulsion_SubsystemListenerInterface.h
 * @brief Header file for Propulsion Subsystem listener interface.
*/

#pragma once

#include "Propulsion_SubsystemCommand.h"

/** 
 * @class Propulsion_SubsystemListenerInterface
 * @brief Propulsion Subsystem listener interface
 * 
 * Propulsion Subsystem listener interface.
 * The Propulsion subsystem user uses Propulsion_SubsystemCommandInterface functions in Propulsion_SubsystemCommandInterface.h
 * to give commands to Propulsion subsystem. The status of command execution will be given later as notifications.
 * The Propulsion subsystem user need to implement this abtract class functions to get the notifications.
*/

class Propulsion_SubsystemListenerInterface {
public:
	virtual ~Propulsion_SubsystemListenerInterface() {}
	virtual void commandExecutionStateNotification(unsigned long command_id,
		                                           PropulsionCommandType command_type,
												   SubsystemCommandExecutionState current_command_execution_state) = 0;
};
