/**
 * @file Propulsion_SubsystemCommand.h
 * @brief Header file for class PropulsionSubsystemCommand.
 */

#pragma once

#include "SubsystemCommand.h"
#include <string>

enum class PropulsionCommandType {
    START_THRUST,
    GET_THRUST_EXECUTION_STATE,
    CANCEL_THRUST
};

/** 
 * @class PropulsionSubsystemCommand
 * @brief Base class for all Propulsion subsystem commands
 * 
 * This class needs to be inherited by all Propulsion subsystem commands.
 * 
*/

class PropulsionSubsystemCommand : public SubsystemCommand{
public:

    PropulsionSubsystemCommand() = delete; // Prevent using default constructor.
    PropulsionSubsystemCommand(PropulsionCommandType propulsion_command_type, CommandClassification command_classification);
	virtual ~PropulsionSubsystemCommand() {}
    PropulsionCommandType getCommandType();
    std::string getCommandTypeStr();

protected:
    PropulsionCommandType m_propulsion_command_type;
};
