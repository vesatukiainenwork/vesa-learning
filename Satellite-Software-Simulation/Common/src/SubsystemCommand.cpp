/**
 * @file SubsystemCommand.cpp
 * @brief Implementation of class SubsystemCommand.
 */

#include "SubsystemCommand.h"

unsigned long SubsystemCommand::s_next_command_id = 1;

SubsystemCommand::SubsystemCommand(SubsystemType subsystem_type, CommandClassification command_classification) :
m_subsystem_type(subsystem_type),
m_command_classification(command_classification)
{
    m_command_id = SubsystemCommand::s_next_command_id;
    SubsystemCommand::s_next_command_id++;
}

SubsystemType SubsystemCommand::getSubsystemType()
{
    return m_subsystem_type;
}

std::string SubsystemCommand::getSubsystemTypeStr()
{
    switch(m_subsystem_type) {
        case SubsystemType::ADCS_SUBSYSTEM:
            return "ADCS_SUBSYSTEM";
        case SubsystemType::PROPULSION_SUBSYSTEM:
            return "PROPULSION_SUBSYSTEM";
        default:
            return "UNKNOWN";
    }
}

unsigned long SubsystemCommand::getCommandId()
{
    return m_command_id;
}

std::string getSubsystemCommandExecutionStateStr(SubsystemCommandExecutionState change_attitude_state)
{
	switch (change_attitude_state)
	{
	case SubsystemCommandExecutionState::Incative:
		return "Incative";
	case SubsystemCommandExecutionState::Starting:
		return "Starting";
	case SubsystemCommandExecutionState::Executing:
		return "Executing";
	case SubsystemCommandExecutionState::Finished:
		return "Finished";
	case SubsystemCommandExecutionState::Cancelled:
		return "Cancelled";
	case SubsystemCommandExecutionState::Error:
		return "Error";
	default:
		return "Unknown";
	}
}