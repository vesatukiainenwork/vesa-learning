#ifndef DRINKINGGAMES_H
#define DRINKINGGAMES_H

/**
 * @file DrinkingGames.h
 * @brief Header file for class DrinkingGames.
 */

#include "DrinkingGameFactoryInterface.h"
#include <memory>

/**
 * @class DrinkingGames
 * @brief Class DrinkingGames contains the logic to run chosen drinking game
 * 
 * Class DrinkingGame is used to run chosen drinking game.
 * First one must parse the command line arguments by calling fuction ParseCommandLineArguments.
 * Then the game chosen game logic can be executed by calling function Run
 * 
 * Each game is implemened in own subdirectory and
 * the game rules are defined in the README file in that directory.
 */

class DrinkingGames
{
public:
    /**
     * Contructor to be used
     */
    DrinkingGames(std::shared_ptr<DrinkingGameFactoryInterface> game_factory);

    DrinkingGames() = delete;
    ~DrinkingGames() = default;

    /**
     * Parses first argument of drinking_games command.
     * If the first argument is valid name of drinking game, delegates
     * parsing of the remaining arguments to that game
     * 
     * @param argc number of command line arguments including the drinking_games command
     * @param argv array containing the arguments as strings including the drinking_games command
     * 
     * @return true if parsing is successfull, false if arguments are invalid
     */
    bool ParseCommandLineArguments(int argc, char*argv[]);

    /**
     * Executes the chosen game
     */
    void Run();

private:

    /*
    * Creates usage and help text for grinking_games command and stores these to m_usage_text and m_help_text
    */
    void CreateUsageText();

    /*
    * The factory instance used to create specific drinking game instance based on the game name.
    */
    std::shared_ptr<DrinkingGameFactoryInterface> m_game_factory_ptr;
    std::shared_ptr<DrinkingGameInterface> m_game_ptr;
    std::string m_usage_text;
    const std::string m_supported_game_names = "liftoff, three-six-slap, one-one";
};

#endif /* DRINKINGGAMES_H */