/**
 * @file ADCS_SubsystemCommand.h
 * @brief Header file for class ADCSSubsystemCommand.
 */

#pragma once

#include "SubsystemCommand.h"
#include <string>

enum class ADCSCommandType {
    CHANGE_ATTITUDE,
    GET_CHANGE_ATTITUDE_EXECUTION_STATE,
    CANCEL_CHANGE_ATTITUDE,
    GET_ATTITUDE,  // Not implemented, for future use.
    GET_POSITION  // Not implemented, for future use.
};

/** 
 * @class ADCSSubsystemCommand
 * @brief Base class for all ADCS subsystem commands.
 * 
 * This class needs to be inherited by all ADCS subsystem commands
 * 
*/

class ADCSSubsystemCommand : public SubsystemCommand{
public:

    ADCSSubsystemCommand() = delete; // Prevent using default constructor
    ADCSSubsystemCommand(ADCSCommandType adcs_command_type, CommandClassification command_classification);
	virtual ~ADCSSubsystemCommand() {}
    ADCSCommandType getCommandType();
    std::string getCommandTypeStr();
    

protected:
    ADCSCommandType m_adcs_command_type;
};
