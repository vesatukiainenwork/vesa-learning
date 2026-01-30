/**
 * @file Propulsion_Command_StartThrust.cpp
 * @brief Implementation of class PropulsionCommand_StartThrust.
 */

#include "Propulsion_Command_StartThrust.h"

PropulsionCommand_StartThrust::PropulsionCommand_StartThrust(unsigned short thrust_level, unsigned long thrust_duration_ms) :
PropulsionSubsystemCommand(PropulsionCommandType::START_THRUST, CommandClassification::LONG_EXECUTION_COMMAND),
m_thrust_level(thrust_level),
m_thrust_duration_ms(thrust_duration_ms)
{
}

unsigned short PropulsionCommand_StartThrust::getThrustLevel()
{
    return m_thrust_level;
}

unsigned long PropulsionCommand_StartThrust::getThrustDuration()
{
    return m_thrust_duration_ms;
}

