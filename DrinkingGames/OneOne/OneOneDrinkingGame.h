
#ifndef ONEONEDRINKINGGAME_H
#define ONEONEDRINKINGGAME_H

/**
 * @file OneOneDrinkingGame.h
 * @brief Header file for class OneOneDrinkingGame.
 */

#include "DrinkingGameInterface.h"
#include "DrinkingGameBaseConfiguration.h"

/**
 * @class OneOneDrinkingGame
 * @brief Class OneOneDrinkingGame contains the logic to run the OneOne drinking game.
 * 
 * Class OneOneDrinkingGame is used to run the OneOne drinking game.
 * First one must parse the command line arguments by calling fuction ParseCommandLineArguments.
 * Then the game logic can be executed by calling function Run
 * 
 * The game rules are defined in the README file in the source directory.
 */

class OneOneDrinkingGame : public DrinkingGameInterface
{

public:
    /**
     * Default contructor
     */
    OneOneDrinkingGame();
    ~OneOneDrinkingGame() = default;

    /**
     * Parses arguments of OneOne game
     * Implementation of DrinkingGameInterface.
     * 
     * @param argc number of command line arguments for the drinking game
     * @param argv array containing the arguments as strings
     * 
     * @return true if parsing is successfull, false if arguments are invalid
     */
    // 
    bool ParseCommandLineArguments(int argc, char*argv[]) override;

    /**
     * Executes the OneOne game.
     * Implementation of DrinkingGameInterface.
     */
    void Run() override;

private:

    /**
     * Sets the next player in turn.
     * 
     * Sets the next player (updates the value of m_current_player) based on the
     * - number of players
     * - current player
     */
    void SetNextPlayer();

    /**
     * Creates description text for drinking game
     */
    void CreateDescriptionText();

    /**
    *
    * Finds the amount of digit 1 in the current number
    */
    unsigned int GetAmountOfOnesInCurrentNumber();

    /**
     * Arguments of OneOne command are stored to this class instance.
    */
    std::unique_ptr<DrinkingGameBaseConfiguration> m_game_configuration_ptr;

    long int m_current_number;  /**< The number to be said by current player in turn */
    long int m_current_player;  /**< The current player that has turn in the game */
    std::string m_game_name;
    std::string m_game_description;

};

#endif /* ONEONEDRINKINGGAME_H */