/**
 * @file ADCS_Subsystem.cpp
 * @brief Implementation of class ADCS_Subsystem.
 */

#include "ADCS_Subsystem.h"
#include "ADCS_Command_ChangeAttitude.h"
#include <iostream>

using namespace std;

ADCS_Subsystem::ADCS_Subsystem(ADCS_SubsystemListenerInterface* notification_listener) :
	m_attitude_handler(notification_listener)
{
	cout << "ADCS_Subsystem Log::::ADCS Subsystem CREATED" << endl;
}

ADCS_Subsystem::~ADCS_Subsystem()
{
	cout << "ADCS_Subsystem Log::::ADCS Subsystem DESTROYED" << endl;
}

CommandInitiationResult ADCS_Subsystem::ExecuteCommand(std::shared_ptr<ADCSSubsystemCommand> command)
{
	if(!command)
	{
		return CommandInitiationResult::ERROR_INVALID_PARAMETERS;
	}

	cout << "ADCS_Subsystem Log::::ExecuteCommand: command_id = " << command->getCommandId()
		<< " command_type = " << command->getCommandTypeStr() << endl;
		
	switch(command->getCommandType())
	{
	    case ADCSCommandType::CHANGE_ATTITUDE:
		{
			return m_attitude_handler.startChangeAttitude(command);
		}
		case ADCSCommandType::GET_CHANGE_ATTITUDE_EXECUTION_STATE:
		    return m_attitude_handler.startGetChangeAttitudeExecutionState();
		
		case ADCSCommandType::CANCEL_CHANGE_ATTITUDE:
		    return m_attitude_handler.startCancelChangeAttitude();

    	case ADCSCommandType::GET_ATTITUDE:
			// Not implemented yet.
			// return m_attitude_handler.startGetAttitude();
			break;

    	case ADCSCommandType::GET_POSITION:
		    // Not implemented yet.
			// return m_position_handler.startGetPosition();
			break;
		default:
			break;
		
	}
	return CommandInitiationResult::ERROR_COMMAND_NOT_SUPPORTED;
}