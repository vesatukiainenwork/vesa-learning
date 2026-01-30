#ifndef DRINKINGGAMEBASECONFIGURATION_H
#define DRINKINGGAMEBASECONFIGURATION_H

/**
 * @file DrinkingGameBaseConfiguration.h
 * @brief header file for class DrinkingGameBaseConfiguration
 */

#include <string>
#include <sstream>

/** 
 * @class DrinkingGameBaseConfiguration
 * @brief This class is used to parse the command line arguments of drinking game and store the values.
 * 
 * This class is used to parse the command line arguments of drinking game.
 * These are originally given to main program.
 * The argument values are stored to integers.
 * 
*/

class DrinkingGameBaseConfiguration
{
public:
    /**
     * Constructor to be used
     * 
     * @param game_name name of drinking game
     * @param game_description description of the game
     */
    DrinkingGameBaseConfiguration(const std::string& game_name, const std::string& game_description);

    DrinkingGameBaseConfiguration() = delete;
    ~DrinkingGameBaseConfiguration() = default;

    /**
     * Parses the command line arguments of drinking game and stores the values.
     * In case of invalid arguments, returns false and fills error_text_ss.
     * 
     * @param argc total number of arguments to the drinking game
     * @param argv[] list of character strings containing the value of each argument
     * @param error_text_ss in case of invalid arguments, error_text_ss is filled with text that explains the error.
     * 
     * @return returns true if arguments are parsed and stored successfully. If arguments are invalid returns false.
    */
    bool ParseCommandLineArguments(int argc, char*argv[], std::stringstream& error_text_ss);

    /**
     * After successfull parsing one can use this function to get number_of_players
     */
    long int getNumberOfPlayers();

    /**
     * After successfull parsing one can use this function to get number_of_turns
     */
    long int getNumberOfTurns();

    /**
     * After successfull parsing one can use this function to check if voice is on
     */
    bool isVoiceOn();

private:
    /**
     * Creates usage text for drinking game command
     */
    void CreateUsageText();

    /**
     * Checks if all characters in argument value are digits.
     * 
     * @param value argument value to be checked
     * 
     * @return returns true if all characters in argument value are digits, othervise returns false
    */
    bool AreAllDigits(char* value); 

    /**
     * @brief Reads and validates one drinking game command line argument.
     * 
     * Reads and validates one drinking game command line positional integer argument and writes the value to integer variable.
     * valid argument is positive integer, maximum value is LONG_MAX.
     * In case of invalid argument, returns false and fills error_text_ss.
     * 
     * @param arg_value argument value in command line as string
     * @param argument_name argument name
     * @param ret_val_arg_as_int after succesfull validation, the argument value as integer is written here
     * @param error_text_ss in case of invalid argument, error_text_ss is filled with explanation of the error
     * 
     * @return return true if argument is valid, othervise return false 
     */
    bool ReadIntegerCommandArgument(char* arg_value,
                             const std::string& argument_name,
                             long int& ret_val_arg_as_int,
                             std::stringstream& error_text_ss);

    /**
     * Creates final error text based on the specific error.
     * 
     * @param specific_error contains specific error text
     * @param error_txts_ss final error text is written to this parameter
     */
    void fillErrorText(const std::stringstream& specific_error, std::stringstream& error_text_ss);

    std::string m_game_name; //*< name of the drinking game
    std::string m_game_description; //*< description of the game
    long int m_number_of_players; //*< number of players in drinking game game
    long int m_number_of_turns;  //*< number of turns in drinking game game
    bool m_voice_on;
    std::string m_usage_text;

};

#endif /* DRINKINGGAMEBASECONFIGURATION_H */