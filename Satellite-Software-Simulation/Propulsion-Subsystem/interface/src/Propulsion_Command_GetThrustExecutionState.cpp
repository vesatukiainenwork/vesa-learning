/**
 * @file Propulsion_Command_GetThrustExecutionState.cpp
 * @brief Implementation of class PropulsionCommand_GetThrustExecutionState.
 */

#include "Propulsion_Command_GetThrustExecutionState.h"

PropulsionCommand_GetThrustExecutionState::PropulsionCommand_GetThrustExecutionState() :
PropulsionSubsystemCommand(PropulsionCommandType::GET_THRUST_EXECUTION_STATE, CommandClassification::GET_EXECUTION_STATUS_COMMAND)
{
}