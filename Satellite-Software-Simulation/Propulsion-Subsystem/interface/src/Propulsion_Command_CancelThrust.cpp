/**
 * @file Propulsion_Command_CancelThrust.cpp
 * @brief Implementation of class PropulsionCommand_CancelThrust.
 */

#include "Propulsion_Command_CancelThrust.h"

PropulsionCommand_CancelThrust::PropulsionCommand_CancelThrust() :
PropulsionSubsystemCommand(PropulsionCommandType::CANCEL_THRUST, CommandClassification::CANCEL_EXECUTION_COMMAND)
{
}
