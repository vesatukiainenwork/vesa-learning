/**
 * @file DrinkingGames.cpp
 * @brief Implementation of class DrinkingGames.
 */

#include "DrinkingGames.h"
#include <iostream>
#include <sstream>

DrinkingGames::DrinkingGames(std::shared_ptr<DrinkingGameFactoryInterface> game_factory):
m_game_factory_ptr(game_factory)
{
    CreateUsageText();
}

/**
 * Parses first argument of drinking_games command.
 * If the first argument is valid name of drinking game, delegates
 * parsing of the remaining arguments to that game
 * 
 * @param argc number of command line arguments incluging the drinking_games command
 * @param argv array containing the arguments as strings drinking_games command
 * 
 * @return true if parsing is successfull, false if arguments are invalid
 */
bool DrinkingGames::ParseCommandLineArguments(int argc, char*argv[])
{
    if(argc == 2 && std::string(argv[1]) == "--help")
    {
        std::cout << std::endl;
        std::cout << m_usage_text << std::endl;
        std::cout << std::endl;
        return false;
    }
    else if(argc < 2)
    {
        std::cout << std::endl;
        std::cout << "Invalid number of command line arguments!" << std::endl;
        std::cout << std::endl;
        std::cout << m_usage_text << std::endl;
        std::cout << std::endl;
        return false;
    }

    m_game_ptr = m_game_factory_ptr->CreateDrinkingGame(std::string(argv[1]));

    if(!m_game_ptr)
    {
        std::cout << std::endl;
        std::cout << "Invalid game name!" << std::endl;
        std::cout << std::endl;
        std::cout << m_usage_text << std::endl;
        std::cout << std::endl;
        return false;
    }
    if(!m_game_ptr->ParseCommandLineArguments(argc-2, &argv[2]))
    {
        return false;
    }

    return true;
}

/**
 * Executes the chosen game
 */
void DrinkingGames::Run()
{
    if(!m_game_ptr)
    {
        std::cout << std::endl;
        std::cout << "Internal error!" << std::endl;
        std::cout << std::endl;
        return;
    }
    m_game_ptr->Run();
}

/**
 * Creates usage and help text for grinking_games command and stores these to m_usage_text and m_help_text
 */
void DrinkingGames::CreateUsageText()
{
    std::stringstream usage_ss;
    usage_ss
    << "Usage: drinking-games <game_name> <arguments to game>" << std::endl
    << std::endl
    << "The <game_name> can be one of: " << m_supported_game_names << std::endl
    << std::endl
    << "To show help and arguments related to specific game, give command" << std::endl
    << std::endl
    << "drinking-games <game_name> --help" << std::endl
    << std::endl;
    m_usage_text = usage_ss.str();

}

