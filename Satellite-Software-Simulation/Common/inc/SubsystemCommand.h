/**
 * @file SubsystemCommand.h
 * @brief Header file for class SubsystemCommand.
 * 
 */

#pragma once

#include <string>

enum class SubsystemType {
    ADCS_SUBSYSTEM,
    PROPULSION_SUBSYSTEM
};

enum class CommandClassification {
    LONG_EXECUTION_COMMAND,
    GET_EXECUTION_STATUS_COMMAND,
    GET_PARAMETERS_COMMAND,
    CANCEL_EXECUTION_COMMAND
};

enum class SubsystemCommandExecutionState { Incative, Starting, Executing, Finished, Cancelled, Error };

// Function for getting string representation of SubsystemCommandExecutionState.
std::string getSubsystemCommandExecutionStateStr(SubsystemCommandExecutionState change_attitude_state);

enum class CommandInitiationResult 
{
	SUCCESSFUL,
	ERROR_INVALID_PARAMETERS,
	ERROR_COMMAND_NOT_SUPPORTED,
	ERROR_OTHER 
};

/** 
 * @class SubsystemCommand
 * @brief Base class for all subsystem commands.
 * 
 * This is the base class for all subsystem commands.
 * This class needs to be inherited by all subsystem commands.
 * 
*/

class SubsystemCommand {
public:
    SubsystemCommand() = delete; // Prevent using default constructor.
    SubsystemCommand(SubsystemType subsystem_type, CommandClassification command_classification);
	virtual ~SubsystemCommand() {}
    SubsystemType getSubsystemType();
    std::string getSubsystemTypeStr();
    unsigned long getCommandId();
    static unsigned long s_next_command_id;

protected:
    SubsystemType m_subsystem_type;
    CommandClassification m_command_classification;
    unsigned long m_command_id;

};
