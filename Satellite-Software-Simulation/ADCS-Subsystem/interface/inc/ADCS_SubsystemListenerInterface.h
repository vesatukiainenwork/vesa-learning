/**
 * @file ADCS_SubsystemListenerInterface.h
 * @brief Header file for ADCS Subsystem listener interface.
*/

#pragma once

#include "ADCS_SubsystemCommand.h"

/** 
 * @class ADCS_SubsystemListenerInterface
 * @brief ADCS Subsystem listener interface.
 * 
 * ADCS Subsystem listener interface.
 * The ADCS subsystem user uses ADCS_SubsystemCommandInterface functions in ADCS_SubsystemCommandInterface.h
 * to give commands to ADCS subsystem. The status of command execution will be given later as notifications.
 * The ADCS subsystem user need to implement this abtract class functions to get the notifications.
 * 
*/

class ADCS_SubsystemListenerInterface {
public:
	virtual ~ADCS_SubsystemListenerInterface() {}
	virtual void commandExecutionStateNotification(unsigned long command_id,
		                                           ADCSCommandType command_type,
												   SubsystemCommandExecutionState current_command_execution_state) = 0;
	virtual void getAttitudeCommandNotification(float current_roll, float current_pitch, float current_yaw) = 0;
};
