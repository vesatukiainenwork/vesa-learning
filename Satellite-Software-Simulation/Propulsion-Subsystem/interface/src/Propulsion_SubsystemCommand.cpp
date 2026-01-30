/**
 * @file Propulsion_SubsystemCommand.cpp
 * @brief Implementation of class PropulsionSubsystemCommand.
 */

#include "Propulsion_SubsystemCommand.h"

PropulsionSubsystemCommand::PropulsionSubsystemCommand(PropulsionCommandType propulsion_command_type, CommandClassification command_classification) :
SubsystemCommand(SubsystemType::PROPULSION_SUBSYSTEM, command_classification),
m_propulsion_command_type(propulsion_command_type)
{
}

PropulsionCommandType PropulsionSubsystemCommand::getCommandType()
{
    return m_propulsion_command_type;
}

std::string PropulsionSubsystemCommand::getCommandTypeStr()
{
    switch(m_propulsion_command_type)
    {
        case PropulsionCommandType::START_THRUST:
            return "START_THRUST";
        case PropulsionCommandType::GET_THRUST_EXECUTION_STATE:
            return "GET_THRUST_EXECUTION_STATE";
        case PropulsionCommandType::CANCEL_THRUST:
            return "CANCEL_THRUST";
        default:
            return "UNKNOWN";
    }
}


