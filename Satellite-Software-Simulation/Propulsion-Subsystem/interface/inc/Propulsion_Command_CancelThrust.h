/**
 * @file Propulsion_Command_CancelThrust.h
 * @brief Header file for class PropulsionCommand_CancelThrust.
 */

#pragma once

#include "Propulsion_SubsystemCommand.h"

/** 
 * @class PropulsionCommand_CancelThrust
 * @brief Command for cancelling the execution of thrust.
 * 
 * The command does not contain any parameters. One can just create it with
 * default constructor and it automatically contains all the needed information
 * to use it.
 * 
*/

class PropulsionCommand_CancelThrust : public PropulsionSubsystemCommand {
public:
    PropulsionCommand_CancelThrust();
	~PropulsionCommand_CancelThrust() = default;
};
