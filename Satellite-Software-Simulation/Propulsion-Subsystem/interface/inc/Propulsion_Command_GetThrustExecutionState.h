/**
 * @file Propulsion_Command_GetThrustExecutionState.h
 * @brief Header file for class PropulsionCommand_GetThrustExecutionState.
 */

#pragma once

#include "Propulsion_SubsystemCommand.h"

/** 
 * @class PropulsionCommand_GetThrustExecutionState
 * @brief Command for getting the execution state of thrust
 * 
 * The command does not contain any parameters. One can just create it with
 * default constructor and it automatically contains all the needed information
 * to use it.
*/

class PropulsionCommand_GetThrustExecutionState : public PropulsionSubsystemCommand {
public:
    PropulsionCommand_GetThrustExecutionState();
	~PropulsionCommand_GetThrustExecutionState() = default;
};
