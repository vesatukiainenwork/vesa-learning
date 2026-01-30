/**
 * @file DrinkingGameBaseConfiguration.cpp
 * @brief Implementation of class DrinkingGameBaseConfiguration.
 * 
 * Contains logic for parsing the command line arguments common to all drinking games.
 * Stores the argument values.
 */

#include "DrinkingGameBaseConfiguration.h"    
#include <sstream>
#include <iostream>
#include <cstdlib> // strtol(...)
#include <cctype> // isdigit(...)
#include <algorithm> // all_of(...)
#include <climits>

DrinkingGameBaseConfiguration::DrinkingGameBaseConfiguration(const std::string& game_name, const std::string& game_description) :
m_game_name(game_name),
m_game_description(game_description),
m_number_of_players(0),
m_number_of_turns(0),
m_voice_on(false)
{
    CreateUsageText();
}

/*
 * Parses the command line arguments common to all drinking games and stores the values.
 * In case of invalid arguments, returns false and fills error_text_ss.
 * 
 * @param argc total number of arguments to the game
 * @param argv[] list of character strings containing the value of each argument
 * @param error_text_ss in case of invalid arguments, error_text_ss is filled with text that explains the error
 * 
 * @return returns true if arguments are parsed and stored successfully. If arguments are invalid returns false.
*/
bool DrinkingGameBaseConfiguration::ParseCommandLineArguments(int argc, char*argv[], std::stringstream& error_text_ss)
{
    if(argc == 0)
    {
        std::stringstream specific_error;
        specific_error << "Invalid number of arguments!";
        fillErrorText(specific_error, error_text_ss);
        return false;
    }

    if(argc == 1 && std::string(argv[0]) == "--help")
    {
        // <game name> --help
        // print help text
        error_text_ss << std::endl;
        error_text_ss << m_usage_text << std::endl;
        error_text_ss << std::endl;
        error_text_ss << m_game_description;
        return false;
    }


    int correct_number_of_positional_arguments = 2;
    int num_options = 0;
    if(std::string(argv[0]) == "--voice")
    {
        // <game name> --voice <number_of_players> <number_of_turns>
        m_voice_on = true;
        num_options++;
    }

    if(argc != (correct_number_of_positional_arguments + num_options))
    {
        std::stringstream specific_error;
        specific_error << "Invalid number of arguments!";
        fillErrorText(specific_error, error_text_ss);
        return false;
    }
    else
    {
        unsigned int positional_argument_start_index = num_options;
        
        // <game name> <number_of_players> <number_of_turns> or
        // <game name> --voice <number_of_players> <number_of_turns>

        // Read number of players to integer m_number_of_players.
        // error_text_ss is filled in case of invalid argument
        if(!ReadIntegerCommandArgument(argv[positional_argument_start_index], "number_of_players", m_number_of_players, error_text_ss))
        {
            return false;
        }
        // Read number of turns to integer m_number_of_turns.
        // error_text_ss is filled in case of invalid argument
        if(!ReadIntegerCommandArgument(argv[positional_argument_start_index + 1], "number_of_turns", m_number_of_turns, error_text_ss))
        {
            return false;
        }
        return true;
    }
}

long int DrinkingGameBaseConfiguration::getNumberOfPlayers()
{
    return m_number_of_players;
}

long int DrinkingGameBaseConfiguration::getNumberOfTurns()
{
    return m_number_of_turns;
}

bool DrinkingGameBaseConfiguration::isVoiceOn()
{
    return m_voice_on;
}

/**
 * Checks if all characters in argument value are digits.
 */
bool DrinkingGameBaseConfiguration::AreAllDigits(char* value)
{
    std::string value_str(value);
    bool all_characters_are_digits = std::all_of(value_str.begin(), value_str.end(), ::isdigit);
    return all_characters_are_digits;
}

/*
* @brief Reads and validates one command line argument.
* 
* Reads and validates one command line argument and writes the value to integer variable.
* valid argumenr is positive integer, maximum value is LONG_MAX.
* In case of invalid argument, returns false and fills error_text_ss.
* 
* @param arg_value argument value in command line as string
* @param argument_name argument name
* @param ret_val_arg_as_int after succesfull validation, the argument value as integer is written here
* @param error_text_ss in case of invalid argument, error_text_ss is filled with explanation of the error
* 
* @return return true if argument is valid, othervise return false 
*/
bool DrinkingGameBaseConfiguration::ReadIntegerCommandArgument(char* arg_value,
                                               const std::string& argument_name,
                                               long int& ret_val_arg_as_int,
                                               std::stringstream& error_text_ss)
{
    ret_val_arg_as_int = 0;
    if(!AreAllDigits(arg_value))
    {
        std::stringstream specific_error;
        specific_error << "Invalid argument \"" << arg_value << "\"." << std::endl
                       << "Argument <" << argument_name << "> must be positive integer (without sign),"
                       << " it can not contain characters";
        fillErrorText(specific_error, error_text_ss);
        return false;
    }

    long int argument_as_integer = strtol(arg_value, NULL, 10);

    if(argument_as_integer == 0)
    {
        std::stringstream specific_error;
        specific_error << "Invalid argument \"" << arg_value << "\"." << std::endl
                       << "Can not convert argument <" << argument_name << "> to integer." << std::endl
                       << "It must be positive integer (without sign)";
        fillErrorText(specific_error, error_text_ss);
        return false;
    }
    if(argument_as_integer == LONG_MAX)
    {
        std::stringstream specific_error;
        specific_error << "Invalid argument \"" << arg_value << "\"." << std::endl
                       << "Argument <" << argument_name << "> contains too large integer. Maximum value is " << LONG_MAX;
        fillErrorText(specific_error, error_text_ss);
        return false;
    }
    
    // valid positive integer argument
    ret_val_arg_as_int = argument_as_integer;
    return true;

}

/*
 * Creates usage text for drinking game
 */
void DrinkingGameBaseConfiguration::CreateUsageText()
{
    std::stringstream usage_ss;
    usage_ss
    << "Usage: " << m_game_name << " [OPTIONS] <number_of_players> <number_of_turns>" << std::endl
    << std::endl
    << "OPTIONS:" << std::endl
    << "   --help: gives more information about the drinking game" << std::endl
    << "   --voice: turns audio on so that one can hear what each player says" << std::endl
    << std::endl
    << "<number_of_players> : positive integer, maximum value is " << LONG_MAX << std::endl
    << "<number_of_turns> : positive integer, maximum value is " << LONG_MAX << std::endl
    << std::endl;
    m_usage_text = usage_ss.str();

}

 /*
 * Creates final error text based on the specific error.
 * 
 * @param specific_error contains specific error text
 * @param error_txts_ss final error text is written to this parameter
 */
void DrinkingGameBaseConfiguration::fillErrorText(const std::stringstream& specific_error, std::stringstream& error_text_ss)
{
    error_text_ss << std::endl;
    error_text_ss << m_game_name << " : error: " << std::endl;
    error_text_ss << specific_error.str() << std::endl;
    error_text_ss << std::endl;
    error_text_ss << m_usage_text;
    error_text_ss << std::endl;
}