/**
 * @file SatelliteSubsystemController.h
 * @brief Header file for Satellite subsystem controller.
 */

#pragma once

#include "ADCS_SubsystemCommandInterface.h"
#include "Propulsion_SubsystemCommandInterface.h"
#include "ADCS_SubsystemListenerInterface.h"
#include "Propulsion_SubsystemListenerInterface.h"
#include <map>
#include <condition_variable>
#include <mutex>

/** 
 * @class SatelliteSubsystemController
 * @brief SatelliteSubsystemController class represents the satellite application that controls the subsystems.
 * 
 * SatelliteSubsystemController class controls the satellite subsystems. Current implementation controls two
 * subsystems:
 * 
 * ADCS subsystem: used to maneuver the satellite to desired attitude
 * Propulsion subsystem: used to start and stop the thruster in satellite propulsion system, to change the satellite position
 * 
 * SatelliteSubsystemController gives commands to subsystems via
 * C++ interfaces. Each subsystem has own inteface:
 * 
 * ADCS_SubsystemCommandInterface
 * Propulsion_SubsystemCommandInterface
 * 
 * The interfaces are asynchronous.
 * After the command is given to the subsystem, the command response is later received via notification.
 * In order to receive notification from the subsystems, SatelliteSubsystemController inherits and implements
 * two listener interfaces:
 * 
 * ADCS_SubsystemListenerInterface
 * Propulsion_SubsystemListenerInterface
 * 
 * SatelliteSubsystemController implements use case functions that simulate the control of the subsystems:
 * 
 * void Use_Case_Successful_Change_Attitute();
 * void Use_Case_Succesfull_Propulsion();
 * void Use_Case_Successfull_Sequential_Change_Attitude_And_Propulsion();
 * void Use_Case_Successfull_Parallel_Change_Attitude_And_Propulsion();
 * void Use_Case_Cancel_Change_Attitute();
 * void Use_Case_Cancel_Propulsion();
 * void Use_Case_Parallel_Change_Attitude_And_Propulsion_Cancel_Both();
 * void Use_Case_Subsystem_Internal_Error_Change_Attitute();
 *
 * Function StartControl executes all these use case functions.
 * 
 * StartControl function is called from the main function of this satellite simulation project
 * 
*/

class SatelliteSubsystemController : public ADCS_SubsystemListenerInterface, public Propulsion_SubsystemListenerInterface {
public:
	SatelliteSubsystemController();
	void addAdcsSubsystem(ADCS_SubsystemCommandInterface* adcs_subsystem);
	void addPropulsionSubsystem(Propulsion_SubsystemCommandInterface* propulsion_subsystem);

	// This function executes different use cases that real subsytem controller would possibly do
	void StartControl();

	// ADCS_SubsystemListenerInterface implementation
	void commandExecutionStateNotification(unsigned long command_id,
		                                   ADCSCommandType command_type,
										   SubsystemCommandExecutionState current_command_execution_state) override final;
	void getAttitudeCommandNotification(float current_roll, float current_pitch, float current_yaw) override final;
	//

	// Propulsion_SubsystemListenerInterface implementation
	void commandExecutionStateNotification(unsigned long command_id,
		                                    PropulsionCommandType command_type,
											SubsystemCommandExecutionState current_command_execution_state) override final;
	//

private:
	// Interface used to control ADCS subsystem.
	ADCS_SubsystemCommandInterface* m_adcs_subsystem;

	// Interface used to control Propulsion subsystem.
	Propulsion_SubsystemCommandInterface* m_propulsion_subsystem;

	// Map stores the ongoing subsystem commands.
	// When commandExecutionStateNotification is called (from the subsystem) and execution state indicates that
	// command is no longer executing, the command is then removed from the map.
	std::map<unsigned long, std::shared_ptr<SubsystemCommand> > m_ongoing_subsystem_commands;

	// Flag used in to check that all commands given to subsystems have been executed.
	// The flag is set in commandExecutionStateNotification call when m_ongoing_subsystem_commands is empty.
	bool m_all_commands_are_executed;

	// mutex for the protection of m_all_commands_are_executed as it is accessed both from SatelliteSubsystemController thread
	// and from subsystem threads.
	std::mutex m_use_case_mutex;
	
	// Condition variable for synchronizing SatelliteSubsystemController thread that runs the use cases and
	// Subsystem threads that call commandExecutionStateNotification.
	// the SatelliteSubsystemController thread is notified via m_use_case_cv that all commands have been executed
    std::condition_variable m_use_case_cv;
    
	// Functions that execute different use cases.
	void Use_Case_Successful_Change_Attitute();
	void Use_Case_Succesfull_Propulsion();
	void Use_Case_Successfull_Sequential_Change_Attitude_And_Propulsion();
	void Use_Case_Successfull_Parallel_Change_Attitude_And_Propulsion();
	void Use_Case_Cancel_Change_Attitute();
	void Use_Case_Cancel_Propulsion();
	void Use_Case_Parallel_Change_Attitude_And_Propulsion_Cancel_Both();
	void Use_Case_Subsystem_Internal_Error_Change_Attitute();


	// Functions used to build use cases.
	void StartChangeAttitude(float roll, float pitch, float yaw);
	void QueryChangeAttitudeExecutionState();
	void CancelChangeAttitudeExecution();
	void StartThrust(unsigned short thrust_level, unsigned long thrust_duration_ms);
	void QueryThrustExecutionState();
	void CancelThrustExecution();
	void WaitAllCommandsHaveBeenExecuted();
};