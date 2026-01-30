/**
 * @file ADCS_Command_CancelChangeAttitude.h
 * @brief Header file for class ADCSCommand_CancelChangeAttitude.
 */

#pragma once

#include "ADCS_SubsystemCommand.h"

/** 
 * @class ADCSCommand_CancelChangeAttitude
 * @brief Command for cancelling the execution of changing satellite attitude.
 * 
 * The command does not contain any parameters. One can just create it with
 * default constructor and it automatically contains all the needed information
 * to use it.
*/

class ADCSCommand_CancelChangeAttitude : public ADCSSubsystemCommand {
public:
    ADCSCommand_CancelChangeAttitude();
	~ADCSCommand_CancelChangeAttitude() = default;
};
