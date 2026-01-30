/**
 * @file ADCS_Command_ChangeAttitude.cpp
 * @brief Implementation of class ADCSCommand_ChangeAttitude.
 */

#include "ADCS_Command_ChangeAttitude.h"

ADCSCommand_ChangeAttitude::ADCSCommand_ChangeAttitude(float roll, float pitch, float yaw) :
ADCSSubsystemCommand(ADCSCommandType::CHANGE_ATTITUDE, CommandClassification::LONG_EXECUTION_COMMAND),
m_roll(roll),
m_pitch(pitch),
m_yaw(yaw)
{
}

float ADCSCommand_ChangeAttitude::getRoll()
{
    return m_roll;
}

float ADCSCommand_ChangeAttitude::getPitch()
{
    return m_pitch;
}

float ADCSCommand_ChangeAttitude::getYaw()
{
    return m_yaw;
}

