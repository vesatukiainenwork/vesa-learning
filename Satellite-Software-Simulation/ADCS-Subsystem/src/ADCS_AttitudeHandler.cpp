/**
 * @file ADCS_AttitudeHandler.cpp
 * @brief Implementation of class ADCS_AttitudeHandler.
 */

#include "ADCS_AttitudeHandler.h"
#include "ADCS_Subsystem.h"
#include "ADCS_Command_ChangeAttitude.h"
#include <iostream>
#include <thread>

// global variable to simulate error in maneuvering.
extern std::atomic<bool> g_subsystemInternalErrorFlag;

using namespace std;

ADCS_AttitudeHandler::ADCS_AttitudeHandler(ADCS_SubsystemListenerInterface* notification_listener) :
	m_change_attitude_state(SubsystemCommandExecutionState::Incative),
	m_notification_listener(notification_listener),
	m_change_attitude_stop_flag(false),
	m_get_change_attitude_execution_state_flag(false),
	m_change_attitude_cancelled_flag(false),
	m_change_attitude_thread(nullptr)
{
	cout << "ADCS_AttitudeHandler Log::::ADCS_AttitudeHandler CREATED" << endl;

}

ADCS_AttitudeHandler::~ADCS_AttitudeHandler()
{
	cout << "ADCS_AttitudeHandler Log::::ADCS_AttitudeHandler DESTROYED" << endl;
	// This call will stop the thread loop and delete the thread.
	stopChangeAttitude();
}

CommandInitiationResult ADCS_AttitudeHandler::startChangeAttitude(std::shared_ptr<ADCSSubsystemCommand> command)
{
	m_current_change_attitude_command = command;

	initializeChangeAttitude();

	// Start thread that executes the change attitude.
	m_change_attitude_thread.reset(new thread(&ADCS_AttitudeHandler::changeAttitudeTask, this, command));

	return CommandInitiationResult::SUCCESSFUL;
}

CommandInitiationResult ADCS_AttitudeHandler::startGetChangeAttitudeExecutionState()
{
	m_get_change_attitude_execution_state_flag.store(true);
	return CommandInitiationResult::SUCCESSFUL;
}

CommandInitiationResult ADCS_AttitudeHandler::startCancelChangeAttitude()
{
	m_change_attitude_cancelled_flag.store(true);
	return CommandInitiationResult::SUCCESSFUL;
}


void ADCS_AttitudeHandler::changeAttitudeTask(std::shared_ptr<ADCSSubsystemCommand> command)
{
    cout << "ADCS_AttitudeHandler Log::::changeAttitudeTask: start handling command: command_id = "
	     <<  command->getCommandId() << " command_type = " << command->getCommandTypeStr() << endl;

	ADCSCommand_ChangeAttitude* change_attitude_command = static_cast<ADCSCommand_ChangeAttitude*>(command.get());
	cout << "ADCS_AttitudeHandler Log:::: Start changing attitude to target: roll = "
	     << change_attitude_command->getRoll()
		 << ", pitch = " << change_attitude_command->getPitch()
		 << ", yaw = "  << change_attitude_command->getYaw() << endl;
	
	// Starting change attitude takes 500 milliseconds.
	unsigned long start_change_attitude_duration_ms = 500;
	updateCommandExecutionState(SubsystemCommandExecutionState::Starting);

	// Maneuvering to new attitude takes 10000 seconds.
	unsigned long change_attitude_maneuvering_duration_ms = 10000;

	unsigned long loopIndex = 0;
	// Maneuvering is simulated with loop.
	while (!m_change_attitude_stop_flag.load() && !m_change_attitude_cancelled_flag.load()
	       && !g_subsystemInternalErrorFlag && loopIndex < start_change_attitude_duration_ms + change_attitude_maneuvering_duration_ms)
	{
		std::this_thread::sleep_for(1ms);
		if(loopIndex <= start_change_attitude_duration_ms)
		{
			if(loopIndex%100 == 0)
			{
				cout << "ADCS_AttitudeHandler Log:::: starting change attitude ...................." << endl;
			}
		}
        else
		{
			if(loopIndex == start_change_attitude_duration_ms + 1)
			{
				updateCommandExecutionState(SubsystemCommandExecutionState::Executing);
			}
			if(loopIndex%1000 == 0)
			{
				cout << "ADCS_AttitudeHandler Log:::: executing maneuver to new attitude ...................." << endl;
			}
		}
		// Check if subsystem user has queried the command execution state.
		if(m_get_change_attitude_execution_state_flag.load())
		{
			m_get_change_attitude_execution_state_flag.store(false);

			// Inform the notification listener.
			m_notification_listener->commandExecutionStateNotification(m_current_change_attitude_command->getCommandId(),
		                                           					   m_current_change_attitude_command->getCommandType(),
												   					   m_change_attitude_state);		
		}

		loopIndex++;
	}
	// Check if change attitude execution  was interrupted.
	if (m_change_attitude_stop_flag.load())
	{
		cout << "ADCS_AttitudeHandler Log::::execution of change attitude interrupted before completion" << endl;
		updateCommandExecutionState(SubsystemCommandExecutionState::Finished);
	}
	else if(m_change_attitude_cancelled_flag.load())
	{
		cout << "ADCS_AttitudeHandler Log::::execution of change attitude cancelled before completion" << endl;
		updateCommandExecutionState(SubsystemCommandExecutionState::Cancelled);
	}
	// Check if there was internal error.
	else if (g_subsystemInternalErrorFlag)
	{
		cout << "ADCS_AttitudeHandler Log::::execution of change attitude internal ERROR" << endl;
		updateCommandExecutionState(SubsystemCommandExecutionState::Error);
	}
	// Change attitude execution was successfull.
	else
	{
		cout << "ADCS_AttitudeHandler Log::::change attitude FINISHED succesfully" << endl;
		updateCommandExecutionState(SubsystemCommandExecutionState::Finished);
	}
}

void ADCS_AttitudeHandler::initializeChangeAttitude()
{
	stopChangeAttitude();
	m_change_attitude_state = SubsystemCommandExecutionState::Incative;
	m_change_attitude_stop_flag = false;
	m_get_change_attitude_execution_state_flag = false;
	m_change_attitude_cancelled_flag = false;
}

void ADCS_AttitudeHandler::stopChangeAttitude()
{
	if (m_change_attitude_thread)
	{
		 // To exit the maneuvering loop.
		m_change_attitude_stop_flag.store(true);

		// Detach thread so we can delete it safely.
		m_change_attitude_thread->detach();
		m_change_attitude_thread.reset(nullptr);
	}
}

void ADCS_AttitudeHandler::updateCommandExecutionState(SubsystemCommandExecutionState newState)
{
	if(newState != m_change_attitude_state)
	{
		cout << "ADCS_AttitudeHandler Log:::: command execution state change: "
			<< getSubsystemCommandExecutionStateStr(m_change_attitude_state)
			<< "  ---------->  " << getSubsystemCommandExecutionStateStr(newState) << endl;
		
		m_change_attitude_state = newState;
	
		// Inform the notification listener.
		m_notification_listener->commandExecutionStateNotification(m_current_change_attitude_command->getCommandId(),
													m_current_change_attitude_command->getCommandType(),
													m_change_attitude_state);
	}

}