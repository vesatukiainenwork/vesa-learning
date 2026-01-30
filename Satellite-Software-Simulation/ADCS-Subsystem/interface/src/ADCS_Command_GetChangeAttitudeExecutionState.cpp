/**
 * @file ADCS_Command_GetChangeAttituduExecutionState.cpp
 * @brief Implementation of class ADCSCommand_GetChangeAttitudeExecutionState.
 */

#include "ADCS_Command_GetChangeAttitudeExecutionState.h"

ADCSCommand_GetChangeAttitudeExecutionState::ADCSCommand_GetChangeAttitudeExecutionState() :
ADCSSubsystemCommand(ADCSCommandType::GET_CHANGE_ATTITUDE_EXECUTION_STATE, CommandClassification::GET_EXECUTION_STATUS_COMMAND)
{
}

