/**
 * @file ADCS_Command_CancelChangeAttitude.cpp
 * @brief Implementation of class ADCSCommand_CancelChangeAttitude.
 */

#include "ADCS_Command_CancelChangeAttitude.h"

ADCSCommand_CancelChangeAttitude::ADCSCommand_CancelChangeAttitude() :
ADCSSubsystemCommand(ADCSCommandType::CANCEL_CHANGE_ATTITUDE, CommandClassification::CANCEL_EXECUTION_COMMAND)
{
}

