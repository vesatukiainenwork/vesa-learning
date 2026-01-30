/**
 * @file Thruster.h
 * @brief header file for class Thruster.
 */

#pragma once

#include "Propulsion_SubsystemListenerInterface.h"
#include "Propulsion_SubsystemCommandInterface.h"
#include <atomic>
#include <thread>
#include <string>
#include <memory>

/** 
 * @class Thruster
 * @brief Thruster class controls the Propulsion system thruster.
 * 
 * Thruster class instance resposible of moving the satellite  by igniting a truster.
 *
 * Currently this class just simulates the thrust.
 * Separate thread is created to execute the thrust.
 *
 * A notification listener is given to Thruster in the constructor.
 * When thrusting execution state changes, Thruster instance must send notification
 * to the notification listener.
 * 
*/

class Thruster {
public:
	Thruster(Propulsion_SubsystemListenerInterface* notificationListener);
	Thruster() = delete;  // Prevent using default constructor.
	Thruster(Thruster& otherManeuverHandler) = delete; // Prevent using copy constructor.
	Thruster& operator=(const Thruster& otherManeuverHandler) = delete; // Prevent using assignment operator.
	~Thruster();

	// Function to be called when Propulsion Subsystem receives START_THRUST command
	CommandInitiationResult startThrust(std::shared_ptr<PropulsionSubsystemCommand> command);

	// Function to be called when Propulsion Subsystem receives GET_THRUST_EXECUTION_STATE command
	CommandInitiationResult startGetThrustExecutionState();

	// Function to be called when Propulsion Subsystem receives CANCEL_THRUST command
	CommandInitiationResult startCancelThrust();

private:
	// Stores the current START_THRUST command execution state. 
	std::atomic<SubsystemCommandExecutionState> m_thrust_state;

	// When START_THRUST command execution state is changed, the m_notification_listener must be informed.
	Propulsion_SubsystemListenerInterface* m_notification_listener;

	// Flag used to exit the loop in thrustTask function and so terminate the thread
	std::atomic<bool> m_thrust_stop_flag;

	// Flag is set when startGetThrustExecutionState is called.
	// when the flag is set, the loop in thrustTask function sends once a
	// command execution state notification to m_notification_listener.
	std::atomic<bool> m_get_thrust_execution_state_flag;

	// Flag is set when startCancelThrust is called.
	// One then exit the loop in thrustTask function and send
	// command execution state notification to m_notification_listener
	std::atomic<bool> m_thrust_cancelled_flag;

	// Thread where thrust operation is executed.
	std::unique_ptr<std::thread> m_thrust_thread;

	// Stores the current START_THRUST command that was received by Propulsion subsystem.
	std::shared_ptr<PropulsionSubsystemCommand> m_current_thrust_command;

	// Function to be executed in thrust thread
	void thrustTask(std::shared_ptr<PropulsionSubsystemCommand> command);

	// When new START_THRUST command is received, this function is used to
	// stop ongoing thread and to initialize variables.
	void initializeThrust();

	// Breaks the loop in thrustTask and terminates thread.
	void stopThrust();

	// To be called when START_THRUST command execution state changes.
	void updateCommandExecutionState(SubsystemCommandExecutionState newState);

};