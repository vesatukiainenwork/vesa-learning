/**
 * @file ADCS_AttitudeHandler.h
 * @brief Header file for class ADCS_AttitudeHandler.
 */

#pragma once

#include "ADCS_SubsystemListenerInterface.h"
#include "ADCS_SubsystemCommandInterface.h"
#include <atomic>
#include <thread>
#include <string>
#include <memory>

/** 
 * @class ADCS_AttitudeHandler
 * @brief ADCS_AttitudeHandler class is handling the satellite attitude.
 * 
 * ADCS_AttitudeHandler class is resposible of moving the satellite to a specific target attitude (roll, pitch, yaw).
 *
 * Currently this class just simulates the maneuver.
 * Separate thread is created to execute the maneuver.
 *
 * A notification listener is given to ADCS_AttitudeHandler in the constructor.
 * When maneuvering state changes, ADCS_AttitudeHandler instance must send notification
 * to the notification listener.
 * 
*/

class ADCS_AttitudeHandler {
public:
	ADCS_AttitudeHandler(ADCS_SubsystemListenerInterface* notificationListener);
	ADCS_AttitudeHandler() = delete;  // Prevent using default constructor.
	ADCS_AttitudeHandler(ADCS_AttitudeHandler& otherManeuverHandler) = delete; // Prevent using copy constructor.
	ADCS_AttitudeHandler& operator=(const ADCS_AttitudeHandler& otherManeuverHandler) = delete; // Prevent using assignment operator.
	~ADCS_AttitudeHandler();

	// Function to be called when ADCS Subsystem receives CHANGE_ATTITUDE command.
	CommandInitiationResult startChangeAttitude(std::shared_ptr<ADCSSubsystemCommand> command);

	// Function to be called when ADCS Subsystem receives GET_CHANGE_ATTITUDE_EXECUTION_STATE command.
	CommandInitiationResult startGetChangeAttitudeExecutionState();

	// Function to be called when ADCS Subsystem receives CANCEL_CHANGE_ATTITUDE command.
	CommandInitiationResult startCancelChangeAttitude();

private:
	// Stores the current CHANGE_ATTITUDE  command execution state. 
	std::atomic<SubsystemCommandExecutionState> m_change_attitude_state;

	// When CHANGE_ATTITUDE  command execution state is changed, the m_notification_listener must be informed.
	ADCS_SubsystemListenerInterface* m_notification_listener;

	// Flag used to exit the loop in changeAttitudeTask function and so terminate the thread.
	std::atomic<bool> m_change_attitude_stop_flag;

	// Flag is set when startGetChangeAttitudeExecutionState is called.
	// when the flag is set, the loop in changeAttitudeTask function sends once a
	// command execution state notification to m_notification_listener.
	std::atomic<bool> m_get_change_attitude_execution_state_flag;

	// Flag is set when startCancelChangeAttitude is called.
	// One then exit the loop in changeAttitudeTask function and send
	// command execution state notification to m_notification_listener.
	std::atomic<bool> m_change_attitude_cancelled_flag;

	// Thread where change attitude operation is executed.
	std::unique_ptr<std::thread> m_change_attitude_thread;

	// Stores the current CHANGE_ATTITUDE command that was received by ADCS subsystem.
	std::shared_ptr<ADCSSubsystemCommand> m_current_change_attitude_command;

	// Function to be executed in change attitude thread.
	void changeAttitudeTask(std::shared_ptr<ADCSSubsystemCommand> command);

	// When new CHANGE_ATTITUDE command is received, this function is used to
	// stop ongoing thread and to initialize variables.
	void initializeChangeAttitude();

	// Breaks the loop in ChangeAttitudeTask and terminates thread.
	void stopChangeAttitude();

	// To be called when CHANGE_ATTITUDE command execution state changes.
	void updateCommandExecutionState(SubsystemCommandExecutionState newState);

};