/**
 * @file ADCS_Command_GetChangeAttitudeExecutionState.h
 * @brief Header file for class ADCSCommand_GetChangeAttitudeExecutionState.
 */

#pragma once

#include "ADCS_SubsystemCommand.h"

/** 
 * @class ADCSCommand_GetChangeAttitudeExecutionState
 * @brief Command for getting the execution state of changing satellite attitude.
 * 
 * The command does not contain any parameters. One can just create it with
 * default constructor and it automatically contains all the needed information
 * to use it.
*/

class ADCSCommand_GetChangeAttitudeExecutionState : public ADCSSubsystemCommand {
public:
    ADCSCommand_GetChangeAttitudeExecutionState();
	~ADCSCommand_GetChangeAttitudeExecutionState() = default;
};
