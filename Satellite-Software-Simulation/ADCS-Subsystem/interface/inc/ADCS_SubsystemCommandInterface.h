/**
 * @file ADCS_SubsystemCommandInterface.h
 * @brief Header file for ADCS Subsystem command interface.
 */

#pragma once

#include "ADCS_SubsystemCommand.h"
#include <memory>

/** 
 * @class ADCS_SubsystemCommandInterface
 * @brief ADCS Subsystem interface.
 * 
 * Provides function ExecuteCommand to control the the ADCS_Subsystem.
 * 
 * The interface is asynchronous. The notifications of command handling state changes
 * will be informed as function callbacks. See header file ADCS_SubsystemListenerInterface.h.
 * The user of ADCS_SubsystemCommandInterface need to implement the callback functions defined in
 * ADCS_SubsystemListenerInterface class.
 * 
 * The user of ADCS_SubsystemCommandInterface have to costruct the actual command used in the fuction
 * ExecuteCommand(std::shared_ptr<ADCSSubsystemCommand> command) 
 * 
 * Available commands can be found from:
 * 
 * ADCS_Command_ChangeAttitude.h
 * ADCS_Command_GetChangeChangeAttitudeExecutionState.h
 * ADCS_Command_CancelChangeAttitude.h
 * 
 * Example code using the interface:
 * 
 * float roll = 20;
 * float pitch = 12;
 * float yaw = 5;
 * 
 * // Create change attitude command.
 * auto command = std::make_shared<ADCSCommand_ChangeAttitude>(roll, pitch, yaw);
 *
 * // Order ADCS subsystem to execute the change attitude command.
 * m_adcs_subsystem->ExecuteCommand(command);
 * 
*/

class ADCS_SubsystemCommandInterface {
public:
	virtual ~ADCS_SubsystemCommandInterface() {}

	virtual CommandInitiationResult ExecuteCommand(std::shared_ptr<ADCSSubsystemCommand> command) = 0;

};
