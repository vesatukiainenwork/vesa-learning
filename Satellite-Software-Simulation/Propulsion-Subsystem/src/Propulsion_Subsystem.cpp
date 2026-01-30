/**
 * @file Propulsion_Subsystem.cpp
 * @brief Implementation of class Propulsion_Subsystem.
 */

#include "Propulsion_Subsystem.h"
#include "Propulsion_Command_StartThrust.h"
#include <iostream>

using namespace std;

Propulsion_Subsystem::Propulsion_Subsystem(Propulsion_SubsystemListenerInterface* notification_listener) :
	m_thruster(notification_listener)
{
	cout << "Propulsion_Subsystem Log::::Propulsion Subsystem CREATED" << endl;
}

Propulsion_Subsystem::~Propulsion_Subsystem()
{
	cout << "Propulsion_Subsystem Log::::Propulsion Subsystem DESTROYED" << endl;
}

CommandInitiationResult Propulsion_Subsystem::ExecuteCommand(std::shared_ptr<PropulsionSubsystemCommand> command)
{
	if(!command)
	{
		return CommandInitiationResult::ERROR_INVALID_PARAMETERS;
	}

	cout << "Propulsion_Subsystem Log::::ExecuteCommand: command_id = " << command->getCommandId()
		<< " command_type = " << command->getCommandTypeStr() << endl;
		
	switch(command->getCommandType())
	{
	    case PropulsionCommandType::START_THRUST:
			return m_thruster.startThrust(command);
		
		case PropulsionCommandType::GET_THRUST_EXECUTION_STATE:
		    return m_thruster.startGetThrustExecutionState();
			
		case PropulsionCommandType::CANCEL_THRUST:
		    return m_thruster.startCancelThrust();
			
		default:
			break;
		
	}
	return CommandInitiationResult::ERROR_COMMAND_NOT_SUPPORTED;
}