/**
 * @file Propulsion_Command_StartThrust.h
 * @brief header file for class PropulsionCommand_StartThrust.
 */

#pragma once

#include "Propulsion_SubsystemCommand.h"

/** 
 * @class PropulsionCommand_StartThrust
 * @brief Command for starting the thruster.
 * 
*/

class PropulsionCommand_StartThrust : public PropulsionSubsystemCommand {
public:
    PropulsionCommand_StartThrust() = delete;  // Prevent using default constructor.
    PropulsionCommand_StartThrust(
        unsigned short thrust_level,        // 0 - 10000
        unsigned long thrust_duration_ms    // thrust duration in milliseconds
        ); 
	~PropulsionCommand_StartThrust() = default;
    unsigned short getThrustLevel();
    unsigned long getThrustDuration();

private:
    unsigned short m_thrust_level;
    unsigned long m_thrust_duration_ms;
};
