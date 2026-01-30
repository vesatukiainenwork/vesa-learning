/**
 * @file ADCS_SubsystemCommand.cpp
 * @brief Implementation of class ADCSSubsystemCommand.
 */

#include "ADCS_SubsystemCommand.h"

ADCSSubsystemCommand::ADCSSubsystemCommand(ADCSCommandType adcs_command_type, CommandClassification command_classification) :
SubsystemCommand(SubsystemType::ADCS_SUBSYSTEM, command_classification),
m_adcs_command_type(adcs_command_type)
{
}

ADCSCommandType ADCSSubsystemCommand::getCommandType()
{
    return m_adcs_command_type;
}

std::string ADCSSubsystemCommand::getCommandTypeStr()
{
    switch(m_adcs_command_type)
    {
        case ADCSCommandType::CHANGE_ATTITUDE:
            return "CHANGE_ATTITUDE";
        case ADCSCommandType::GET_CHANGE_ATTITUDE_EXECUTION_STATE:
            return "GET_CHANGE_ATTITUDE_EXECUTION_STATE";
        case ADCSCommandType::CANCEL_CHANGE_ATTITUDE:
            return "CANCEL_CHANGE_ATTITUDE";
        case ADCSCommandType::GET_ATTITUDE:
            return "GET_ATTITUDE";
        case ADCSCommandType::GET_POSITION:
            return "GET_POSITION";
        default:
            return "UNKNOWN";
    }
}


