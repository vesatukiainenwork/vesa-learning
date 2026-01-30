/**
 * @file ADCS_Subsystem.h
 * @brief Header file for class ADCS_Subsystem.
 */

#pragma once

#include "ADCS_SubsystemCommandInterface.h"
#include "ADCS_SubsystemListenerInterface.h"
#include "ADCS_AttitudeHandler.h"
#include <memory>

/** 
 * @class ADCS_Subsystem
 * @brief ADCS_Subsystem class represents the ADCS Subsystem.
 * 
 * ADCS_Subsystem class represents the ADCS Subsystem.
 * This subsystem is responsible to maneuver the the satellite to new attitude (roll, pitch, yaw).
 *
 * ADCS_Subsystem class implements the ADCS_SubsystemCommandInterface, that is used by satellite application.
 *
 * The attitude handling is delegated to ADCS_AttitudeHandler class instance.
 * 
*/

class ADCS_Subsystem : public ADCS_SubsystemCommandInterface {
public:
    
	ADCS_Subsystem() = delete; // Prevent using default constructor.
	ADCS_Subsystem(ADCS_SubsystemListenerInterface* notification_listener);
	~ADCS_Subsystem();

	// ADCS_SubsystemCommandInterface implementation.
	CommandInitiationResult ExecuteCommand(std::shared_ptr<ADCSSubsystemCommand> command) override final;


private:
	// Instance responsible for attitude handling.
	ADCS_AttitudeHandler m_attitude_handler;
};
