/**
 * @file Thruster.cpp
 * @brief Implementation of class Thruster.
 */

#include "Thruster.h"
#include "Propulsion_Subsystem.h"
#include "Propulsion_Command_StartThrust.h"
#include <iostream>
#include <thread>

// global variable to simulate error in thrust.
extern std::atomic<bool> g_subsystemInternalErrorFlag;

using namespace std;

Thruster::Thruster(Propulsion_SubsystemListenerInterface* notification_listener) :
	m_thrust_state(SubsystemCommandExecutionState::Incative),
	m_notification_listener(notification_listener),
	m_thrust_stop_flag(false),
	m_get_thrust_execution_state_flag(false),
	m_thrust_cancelled_flag(false),
	m_thrust_thread(nullptr)
{
	cout << "Thruster Log::::Thruster CREATED" << endl;

}

Thruster::~Thruster()
{
	cout << "Thruster Log::::Thruster DESTROYED" << endl;
	// This call will stop the thread loop and delete the thread.
	stopThrust();
}

CommandInitiationResult Thruster::startThrust(std::shared_ptr<PropulsionSubsystemCommand> command)
{
	m_current_thrust_command = command;

	initializeThrust();

	// Start thread that ecexutes the thrust.
	m_thrust_thread.reset(new thread(&Thruster::thrustTask, this, command));
	return CommandInitiationResult::SUCCESSFUL;
}

CommandInitiationResult Thruster::startGetThrustExecutionState()
{
	m_get_thrust_execution_state_flag.store(true);
	return CommandInitiationResult::SUCCESSFUL;
}

CommandInitiationResult Thruster::startCancelThrust()
{
	m_thrust_cancelled_flag.store(true);
	return CommandInitiationResult::SUCCESSFUL;
}


void Thruster::thrustTask(std::shared_ptr<PropulsionSubsystemCommand> command)
{
    cout << "Thruster Log::::thrustTask: start handling command: command_id = "
	     <<  command->getCommandId() << " command_type = " << command->getCommandTypeStr() << endl;

	PropulsionCommand_StartThrust* start_thrust_command = static_cast<PropulsionCommand_StartThrust*>(command.get());
	cout << "Thruster Log:::: Starting thrust: thrust_level = " << start_thrust_command->getThrustLevel()
	     << " thrust_duration_ms = " << start_thrust_command->getThrustDuration() << endl;
	
	// Starting thrust takes 600 ms.
	unsigned long start_thrust_duration_ms = 600;
	updateCommandExecutionState(SubsystemCommandExecutionState::Starting);

	unsigned long loopIndex = 0;
	// Thrust is simulated with loop.
	while (!m_thrust_stop_flag.load()&& !m_thrust_cancelled_flag.load() &&
	       !g_subsystemInternalErrorFlag.load() && loopIndex < start_thrust_command->getThrustDuration() + start_thrust_duration_ms)
	{
		std::this_thread::sleep_for(1ms);
		if(loopIndex <= start_thrust_duration_ms)
		{
			if(loopIndex%100 == 0)
			{
				cout << "Thruster Log:::: starting thrust ...................." << endl;
			}
		}
        else
		{
			if(loopIndex == start_thrust_duration_ms + 1)
			{
				updateCommandExecutionState(SubsystemCommandExecutionState::Executing);
			}
			if(loopIndex%1000 == 0)
			{
				cout << "Thruster Log:::: executing thrust ...................." << endl;
			}
		}
		// Check id Propulsion subsystem user has queried the command execution state.
		if(m_get_thrust_execution_state_flag.load())
		{
			m_get_thrust_execution_state_flag.store(false);

			// Inform the notification listener.
			m_notification_listener->commandExecutionStateNotification(m_current_thrust_command->getCommandId(),
		                                           					   m_current_thrust_command->getCommandType(),
												   					   m_thrust_state);		
		}

		loopIndex++;
	}

	// Check if thrust was interrupted.
	if (m_thrust_stop_flag.load())
	{
		cout << "Thruster Log::::execution of thrust interrupted before completion" << endl;
		updateCommandExecutionState(SubsystemCommandExecutionState::Finished);
	}
	// Check if thrust was cancelled.
	else if(m_thrust_cancelled_flag.load())
	{
		cout << "Thruster Log::::execution of thrust cancelled before completion" << endl;
		updateCommandExecutionState(SubsystemCommandExecutionState::Cancelled);
	}
	// Check if there was internal error in thrust.
	else if (g_subsystemInternalErrorFlag.load())
	{
		cout << "Thruster Log::::execution thrust internal ERROR" << endl;
		updateCommandExecutionState(SubsystemCommandExecutionState::Error);
	}
	// Thrust was successfull.
	else
	{
		cout << "Thruster Log::::thrust FINISHED succesfully" << endl;
		updateCommandExecutionState(SubsystemCommandExecutionState::Finished);
	}
}

void Thruster::initializeThrust()
{
	stopThrust();
	m_thrust_state = SubsystemCommandExecutionState::Incative;
	m_thrust_stop_flag = false;
	m_get_thrust_execution_state_flag = false;
	m_thrust_cancelled_flag = false;
}

void Thruster::stopThrust()
{
	if (m_thrust_thread)
	{
		// To exit the thrust loop.
		m_thrust_stop_flag.store(true); 

		// Detach thread so we can delete it safely.
		m_thrust_thread->detach();
		m_thrust_thread.reset(nullptr);
	}
}

void Thruster::updateCommandExecutionState(SubsystemCommandExecutionState newState)
{
	if(newState != m_thrust_state)
	{
		cout << "Thruster Log:::: command execution state change: "
			<< getSubsystemCommandExecutionStateStr(m_thrust_state)
			<< "  ---------->  " << getSubsystemCommandExecutionStateStr(newState) << endl;
		
		m_thrust_state = newState;

		// Inform the notification listener.
		m_notification_listener->commandExecutionStateNotification(m_current_thrust_command->getCommandId(),
													m_current_thrust_command->getCommandType(),
													m_thrust_state);
	}

}