/**
 * @file ADCS_Command_ChangeAttitude.h
 * @brief Header file for class ADCSCommand_ChangeAttitude.
 */

#pragma once

#include "ADCS_SubsystemCommand.h"

/** 
 * @class ADCSCommand_ChangeAttitude
 * @brief Command for changing satellite attitude.
 * 
*/

class ADCSCommand_ChangeAttitude : public ADCSSubsystemCommand {
public:
    ADCSCommand_ChangeAttitude() = delete;  // Prevent using default constructor.
    ADCSCommand_ChangeAttitude(float roll, float pitch, float yaw);
	~ADCSCommand_ChangeAttitude() = default;
    float getRoll();
    float getPitch();
    float getYaw();

private:
    float m_roll;
    float m_pitch;
    float m_yaw;
};
