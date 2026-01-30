
/**
 * @file SatelliteSubsystemController.cpp
 * @brief Implementation of class SatelliteSubsystemController.
 */

#include "SatelliteSubsystemController.h"
#include "ADCS_Command_ChangeAttitude.h"
#include "ADCS_Command_GetChangeAttitudeExecutionState.h"
#include "ADCS_Command_CancelChangeAttitude.h"
#include "Propulsion_Command_StartThrust.h"
#include "Propulsion_Command_GetThrustExecutionState.h"
#include "Propulsion_Command_CancelThrust.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <atomic>

// global variable to simulate internal error in subsystem.
extern std::atomic<bool>  g_subsystemInternalErrorFlag;

using namespace std;

SatelliteSubsystemController::SatelliteSubsystemController() :
	m_adcs_subsystem(nullptr)
{
	cout << "SatelliteSubsystemController Log:::: SatelliteSubsystemController CREATED" << endl;
}

void SatelliteSubsystemController::addAdcsSubsystem(ADCS_SubsystemCommandInterface* adcs_subsystem)
{
	m_adcs_subsystem = adcs_subsystem;
}

void SatelliteSubsystemController::addPropulsionSubsystem(Propulsion_SubsystemCommandInterface* propulsion_subsystem)
{
	m_propulsion_subsystem = propulsion_subsystem;
}

void SatelliteSubsystemController::StartControl()
{
	Use_Case_Successful_Change_Attitute();
	std::this_thread::sleep_for(1000ms);
	Use_Case_Succesfull_Propulsion();
	std::this_thread::sleep_for(1000ms);
	Use_Case_Successfull_Sequential_Change_Attitude_And_Propulsion();
	std::this_thread::sleep_for(1000ms);
	Use_Case_Successfull_Parallel_Change_Attitude_And_Propulsion();
	std::this_thread::sleep_for(1000ms);
	Use_Case_Cancel_Change_Attitute();
	std::this_thread::sleep_for(1000ms);
	Use_Case_Cancel_Propulsion();
	std::this_thread::sleep_for(1000ms);
	Use_Case_Parallel_Change_Attitude_And_Propulsion_Cancel_Both();
	std::this_thread::sleep_for(1000ms);
	Use_Case_Subsystem_Internal_Error_Change_Attitute();
}

void SatelliteSubsystemController::commandExecutionStateNotification(
	                                       unsigned long command_id,
		                                   ADCSCommandType command_type,
										   SubsystemCommandExecutionState current_command_execution_state)
{
    cout << "SatelliteSubsystemController Log:::: received commandExecutionStateNotification from ACDS Subsystem:"
	     << " command_id = " << command_id
	     << " current_command_execution_state = " << getSubsystemCommandExecutionStateStr(current_command_execution_state) << endl;

	if(command_type != ADCSCommandType::CHANGE_ATTITUDE)
	{
		// Invalid command, it is not execution type command.
		return;
	}

	if(current_command_execution_state != SubsystemCommandExecutionState::Starting &&
	   current_command_execution_state != SubsystemCommandExecutionState::Executing)
	{
		// Remove from ongoing commands if command is no longer active.
	    if(auto iterator = m_ongoing_subsystem_commands.find(command_id); iterator != m_ongoing_subsystem_commands.end())
		{
            auto change_attitude_command = static_cast<ADCSCommand_ChangeAttitude*>(iterator->second.get());
			cout << "SatelliteSubsystemController Log:::: ongoing command no longer active, remove from ongoing commands map."
			     << " command_id = " << iterator->second->getCommandId()
			     << " command_type = " << change_attitude_command->getCommandTypeStr() << endl;
			m_ongoing_subsystem_commands.erase(iterator);
		}
	}
	
	if(m_ongoing_subsystem_commands.empty())
	{
		cout << "SatelliteSubsystemController Log:::: all commands have been executed" << endl;
		// All commands have been executed. Notify the condition variable.
		// The executing use case function waits this notification.
		{
			std::lock_guard lock_g(m_use_case_mutex);
			m_all_commands_are_executed = true;
		}
		m_use_case_cv.notify_one();
    }

}

void SatelliteSubsystemController::getAttitudeCommandNotification(float current_roll, float current_pitch, float current_yaw)
{
	cout << "SatelliteSubsystemController Log:::: received getAttitudeCommandNotification from ACDS Subsystem "
	     << "roll = " << current_roll << " pitch = " << current_pitch << " yaw =  " << current_yaw << endl;
}


void SatelliteSubsystemController::commandExecutionStateNotification(unsigned long command_id,
									   								PropulsionCommandType command_type,
									   								SubsystemCommandExecutionState current_command_execution_state)
{
    cout << "SatelliteSubsystemController Log:::: received commandExecutionStateNotification from Propulsion Subsystem:"
	     << " command_id = " << command_id
	     << " current_command_execution_state = " << getSubsystemCommandExecutionStateStr(current_command_execution_state) << endl;

	if(command_type != PropulsionCommandType::START_THRUST)
	{
		// Invalid command, it is not execution type command.
		return;
	}

	if(current_command_execution_state != SubsystemCommandExecutionState::Starting &&
	   current_command_execution_state != SubsystemCommandExecutionState::Executing)
	{
		// Remove from ongoing commands if command is no longer active.
	    if(auto iterator = m_ongoing_subsystem_commands.find(command_id); iterator != m_ongoing_subsystem_commands.end())
		{
            auto start_thrust_command = static_cast<PropulsionCommand_StartThrust*>(iterator->second.get());
			cout << "SatelliteSubsystemController Log:::: ongoing command no longer active, remove from ongoing commands map."
			     << " command_id = " << iterator->second->getCommandId()
			     << " command_type = " << start_thrust_command->getCommandTypeStr() << endl;
			m_ongoing_subsystem_commands.erase(iterator);
		}
	}
	
	if(m_ongoing_subsystem_commands.empty())
	{
		cout << "SatelliteSubsystemController Log:::: all commands have been executed" << endl;
		// All commands have been executed. Notify the condition variable.
		// The executing use case function waits this notification.
		{
			std::lock_guard lock_g(m_use_case_mutex);
			m_all_commands_are_executed = true;
		}
		m_use_case_cv.notify_one();
    }
}

/**
 * 
 * Functions that execute different use cases.
 * 
*/

void SatelliteSubsystemController::Use_Case_Successful_Change_Attitute()
{
	cout << "*********************************************************************************************************" << endl;
	cout << endl;
	cout << " USE CASE START: Successful_Change_Attitute" << endl;
	cout << endl;
	cout << "*********************************************************************************************************" << endl;
	cout << endl;

	float roll = 40;
	float pitch = 15;
	float yaw = 25;

	m_all_commands_are_executed = false;

	// Order ADCS subsystem to change attitude.
	StartChangeAttitude(roll, pitch, yaw);

	// Wait that command execution have started in the subsystem.
	std::this_thread::sleep_for(100ms);

	// Query the state of command execution.
	QueryChangeAttitudeExecutionState();

	// Wait that command execution has proceeeded in the subsystem
	std::this_thread::sleep_for(1000ms);

	// Query the state of command execution.
	QueryChangeAttitudeExecutionState();

	// Wait that command has been executed.
	WaitAllCommandsHaveBeenExecuted();

	cout << endl;
	cout << "************************************************************************************************************" << endl;
	cout << " USE CASE COMPLETED: Successful_Change_Attitute" << endl;
	cout << "************************************************************************************************************" << endl;
    cout << endl;
}

void SatelliteSubsystemController::Use_Case_Succesfull_Propulsion()
{
	cout << "*********************************************************************************************************" << endl;
	cout << endl;
	cout << " USE CASE START: Succesfull_Propulsion" << endl;
	cout << endl;
	cout << "*********************************************************************************************************" << endl;
	cout << endl;

	unsigned short thrust_level = 2000; // (max 100% = 10000)
	unsigned long thrust_duration_ms = 5000; // 5000 ms

	m_all_commands_are_executed = false;

	// Order Propulsion subsystem to start thrust.
	StartThrust(thrust_level, thrust_duration_ms);

	// Wait that command execution have started in the subsystem.
	std::this_thread::sleep_for(100ms);

	// Query the state of command execution.
	QueryThrustExecutionState();

	// Wait that command execution has proceeeded in the subsystem.
	std::this_thread::sleep_for(2500ms);

	// Query the state of command execution.
	QueryThrustExecutionState();

	// Wait that command has been executed.
	WaitAllCommandsHaveBeenExecuted();

	cout << endl;
	cout << "************************************************************************************************************" << endl;
	cout << " USE CASE COMPLETED: Succesfull_Propulsion" << endl;
	cout << "************************************************************************************************************" << endl;
    cout << endl;
}

void SatelliteSubsystemController::Use_Case_Successfull_Sequential_Change_Attitude_And_Propulsion()
{
	cout << "*********************************************************************************************************" << endl;
	cout << endl;
	cout << " USE CASE START: Successfull_Sequential_Change_Attitude_And_Propulsion" << endl;
	cout << endl;
	cout << "*********************************************************************************************************" << endl;
	cout << endl;

	m_all_commands_are_executed = false;

	float roll = 20;
	float pitch = 12;
	float yaw = 5;

	// Order ADCS subsystem to change attitude.
	StartChangeAttitude(roll, pitch, yaw);

	// Wait that command has been executed.
	WaitAllCommandsHaveBeenExecuted();

	m_all_commands_are_executed = false;

	unsigned short thrust_level = 7000; // (max 100% = 10000)
	unsigned long thrust_duration_ms = 6000; // 6000 ms

	// Order Propulsion subsystem to start thrust.
	StartThrust(thrust_level, thrust_duration_ms);

	// Wait that command has been executed.
	WaitAllCommandsHaveBeenExecuted();

	cout << endl;
	cout << "************************************************************************************************************" << endl;
	cout << " USE CASE COMPLETED: Successfull_Sequential_Change_Attitude_And_Propulsion" << endl;
	cout << "************************************************************************************************************" << endl;
    cout << endl;
}

void SatelliteSubsystemController::Use_Case_Successfull_Parallel_Change_Attitude_And_Propulsion()
{
	cout << "*********************************************************************************************************" << endl;
	cout << endl;
	cout << " USE CASE START: Successfull_Parallel_Change_Attitude_And_Propulsion" << endl;
	cout << endl;
	cout << "*********************************************************************************************************" << endl;
	cout << endl;

	m_all_commands_are_executed = false;

	float roll = 20;
	float pitch = 12;
	float yaw = 5;

	// Order ADCS subsystem to change attitude.
	StartChangeAttitude(roll, pitch, yaw);

	unsigned short thrust_level = 7000; // (max 100% = 10000)
	unsigned long thrust_duration_ms = 5000; // 5000 ms

	// Order Propulsion subsystem to start thrust.
	StartThrust(thrust_level, thrust_duration_ms);

	// Wait that all commands have been executed
	WaitAllCommandsHaveBeenExecuted();

	cout << endl;
	cout << "************************************************************************************************************" << endl;
	cout << " USE CASE COMPLETED: Successfull_Parallel_Change_Attitude_And_Propulsion" << endl;
	cout << "************************************************************************************************************" << endl;
    cout << endl;
}

void SatelliteSubsystemController::Use_Case_Cancel_Change_Attitute()
{
	cout << "*********************************************************************************************************" << endl;
	cout << endl;
	cout << " USE CASE START: Use_Case_Cancel_Change_Attitute" << endl;
	cout << endl;
	cout << "*********************************************************************************************************" << endl;
	cout << endl;

	float roll = 70;
	float pitch = 55;
	float yaw = 28;

	m_all_commands_are_executed = false;

	// Order ADCS subsystem to change attitude.
	StartChangeAttitude(roll, pitch, yaw);


	// Wait that command execution has proceeeded in the subsystem.
	std::this_thread::sleep_for(3000ms);

	// Query the state of command execution.
	QueryChangeAttitudeExecutionState();

	// Cancel the command execution.
	CancelChangeAttitudeExecution();

	// Wait that command has been executed (cancelled).
	WaitAllCommandsHaveBeenExecuted();

	cout << endl;
	cout << "************************************************************************************************************" << endl;
	cout << " USE CASE COMPLETED: Use_Case_Cancel_Change_Attitute" << endl;
	cout << "************************************************************************************************************" << endl;
    cout << endl;
}

void SatelliteSubsystemController::Use_Case_Cancel_Propulsion()
{
	cout << "*********************************************************************************************************" << endl;
	cout << endl;
	cout << " USE CASE START: Use_Case_Cancel_Propulsion" << endl;
	cout << endl;
	cout << "*********************************************************************************************************" << endl;
	cout << endl;

	unsigned short thrust_level = 5000; // (max 100% = 10000)
	unsigned long thrust_duration_ms = 6000; // 5000 ms

	m_all_commands_are_executed = false;

	// Order Propulsion subsystem to start thrust.
	StartThrust(thrust_level, thrust_duration_ms);

	// Wait that command execution has proceeeded in the subsystem.
	std::this_thread::sleep_for(3500ms);

	// Query the state of command execution.
	QueryThrustExecutionState();

	// Cancel the command execution.
	CancelThrustExecution();

	// Wait that command has been executed (cancelled).
	WaitAllCommandsHaveBeenExecuted();

	cout << endl;
	cout << "************************************************************************************************************" << endl;
	cout << " USE CASE COMPLETED: Use_Case_Cancel_Propulsion" << endl;
	cout << "************************************************************************************************************" << endl;
    cout << endl;
}

void SatelliteSubsystemController::Use_Case_Parallel_Change_Attitude_And_Propulsion_Cancel_Both()
{
	cout << "*********************************************************************************************************" << endl;
	cout << endl;
	cout << " USE CASE START: Parallel_Change_Attitude_And_Propulsion_Cancel_Both" << endl;
	cout << endl;
	cout << "*********************************************************************************************************" << endl;
	cout << endl;

	m_all_commands_are_executed = false;

	float roll = 20;
	float pitch = 12;
	float yaw = 5;

	// Order ADCS subsystem to change attitude.
	StartChangeAttitude(roll, pitch, yaw);

	unsigned short thrust_level = 600; // (max 100% = 10000)
	unsigned long thrust_duration_ms = 8000; // 4000 ms

	// Order Propulsion subsystem to start thrust.
	StartThrust(thrust_level, thrust_duration_ms);

	// Wait that command execution has proceeeded in the subsystems.
	std::this_thread::sleep_for(4000ms);

	// Cancel the thrust command execution
	CancelThrustExecution();

	// Cancel the change attitude command execution
	CancelChangeAttitudeExecution();

	// Wait that all commands have been executed (cancelled).
	WaitAllCommandsHaveBeenExecuted();

	cout << endl;
	cout << "************************************************************************************************************" << endl;
	cout << " USE CASE COMPLETED: Parallel_Change_Attitude_And_Propulsion_Cancel_Both" << endl;
	cout << "************************************************************************************************************" << endl;
    cout << endl;
}

void SatelliteSubsystemController::Use_Case_Subsystem_Internal_Error_Change_Attitute()
{
	cout << "*********************************************************************************************************" << endl;
	cout << endl;
	cout << " USE CASE START: Subsystem_Internal_Error_Change_Attitute" << endl;
	cout << endl;
	cout << "*********************************************************************************************************" << endl;
	cout << endl;

	float roll = 47;
	float pitch = 18;
	float yaw = 29;

	m_all_commands_are_executed = false;

	// Order ADCS subsystem to change attitude.
	StartChangeAttitude(roll, pitch, yaw);

	// Wait that command execution have started in the subsystem.
	std::this_thread::sleep_for(100ms);

	// Query the state of command execution.
	QueryChangeAttitudeExecutionState();

	// Wait that command execution has proceeeded in the subsystem
	std::this_thread::sleep_for(1000ms);

	// Query the state of command execution.
	QueryChangeAttitudeExecutionState();

	// Trigger subsystem internal error
	g_subsystemInternalErrorFlag.store(true);

	// Wait that command has been executed (execution status error)
	WaitAllCommandsHaveBeenExecuted();

	cout << endl;
	cout << "************************************************************************************************************" << endl;
	cout << " USE CASE COMPLETED: Subsystem_Internal_Error_Change_Attitute" << endl;
	cout << "************************************************************************************************************" << endl;
    cout << endl;
}

/**
 * 
 * Functions used to build use cases.
 * 
*/

void SatelliteSubsystemController::StartChangeAttitude(float roll, float pitch, float yaw)
{
	// Create change attitude command.
	auto command = std::make_shared<ADCSCommand_ChangeAttitude>(roll, pitch, yaw);

	// Insert the command in ongoing commands map.
	m_ongoing_subsystem_commands[command->getCommandId()] = command;

	// Order ADCS subsystem to execute the change attitude command.
	cout << "SatelliteSubsystemController Log:::: ORDER ADCS Subsystem to change attitude: "
	     << "roll = " << roll << ", pitch = " << pitch << ", yaw = " << yaw << endl;
	m_adcs_subsystem->ExecuteCommand(command);
}

void SatelliteSubsystemController::QueryChangeAttitudeExecutionState()
{
	// Create get change attitude execution state command.
	auto command = std::make_shared<ADCSCommand_GetChangeAttitudeExecutionState>();

	// Order ADCS subsystem to execute the command.
	cout << "SatelliteSubsystemController Log:::: ORDER ADCS Subsystem to get change attitude execution state" << endl;
	m_adcs_subsystem->ExecuteCommand(command);

	// The execution state is received in function callback commandExecutionStateNotification.
	// We do not check that is called, it is just visible in the log.
}

void SatelliteSubsystemController::CancelChangeAttitudeExecution()
{
	// Create cancel change attitude execution command.
	auto command = std::make_shared<ADCSCommand_CancelChangeAttitude>();

	// Order ADCS subsystem to execute the command.
	cout << "SatelliteSubsystemController Log:::: ORDER ADCS Subsystem to cancel the change attitude execution" << endl;
	m_adcs_subsystem->ExecuteCommand(command);

	// The notification of succusfull cancel is received in function callback commandExecutionStateNotification.
	
}

void SatelliteSubsystemController::StartThrust(unsigned short thrust_level, unsigned long thrust_duration_ms)
{
	// Create start thrust command.
	auto command = std::make_shared<PropulsionCommand_StartThrust>(thrust_level, thrust_duration_ms);

	// Insert the command in ongoing commands map.
	m_ongoing_subsystem_commands[command->getCommandId()] = command;
	
	// Order Propulsion subsystem to execute the start thrust command.
	cout << "SatelliteSubsystemController Log:::: ORDER Propulsion Subsystem to start thrust: "
		<< "thrust_level = " << thrust_level << ", thrust_duration_ms = " << thrust_duration_ms << endl;
	m_propulsion_subsystem->ExecuteCommand(command);
}

void SatelliteSubsystemController::QueryThrustExecutionState()
{
	// Create get thrust execution state command.
	auto command = std::make_shared<PropulsionCommand_GetThrustExecutionState>();

	// Order Propulsion subsystem to execute the command.
	cout << "SatelliteSubsystemController Log:::: ORDER Propulsion Subsystem to get thrust execution state" << endl;
	m_propulsion_subsystem->ExecuteCommand(command);

	// The execution state is received in function callback ocmmandExecutionStateNotification.
	// We do not check that is called, it is just visible in the log.
}

void SatelliteSubsystemController::CancelThrustExecution()
{
	// Create cancel thrust execution command.
	auto command = std::make_shared<PropulsionCommand_CancelThrust>();

	// Order Propulsion subsystem to execute the command.
	cout << "SatelliteSubsystemController Log:::: ORDER Propulsion Subsystem to cancel the thrust execution" << endl;
	m_propulsion_subsystem->ExecuteCommand(command);

	// The notification of succusfull cancel is received in function callback commandExecutionStateNotification.
	
}

void SatelliteSubsystemController::WaitAllCommandsHaveBeenExecuted()
{
	// In function commandExecutionStateNotification called by subsystem threads
	// one checks if all commands have been executed.
	// In that case the condition variable is notified.
	// This leads here that the wait of the condition variable ends.
 	{
        std::unique_lock lock_u(m_use_case_mutex);
        m_use_case_cv.wait(lock_u, [this]{ return this->m_all_commands_are_executed; });
    }
}