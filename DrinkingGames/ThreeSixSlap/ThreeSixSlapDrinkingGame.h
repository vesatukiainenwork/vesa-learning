
#ifndef THREESIXSLAPDINKINGGAME_H
#define THREESIXSLAPDINKINGGAME_H

/**
 * @file ThreeSixSlapDrinkingGame.h
 * @brief Header file for class ThreeSixSlapDrinkingGame.
 */

#include "DrinkingGameInterface.h"
#include "DrinkingGameBaseConfiguration.h"

/**
 * @class ThreeSixSlapDrinkingGame
 * @brief Class ThreeSixSlapDrinkingGame contains the logic to run the ThreeSixSlap drinking game.
 * 
 * Class ThreeSixSlapDrinkingGame is used to run the ThreeSixSlap drinking game.
 * First one must parse the command line arguments by calling fuction ParseCommandLineArguments.
 * Then the game logic can be executed by calling function Run
 * 
 * The game rules are defined in the README file in the source directory.
 */

class ThreeSixSlapDrinkingGame : public DrinkingGameInterface
{

public:
    /**
     * Default contructor
     */
    ThreeSixSlapDrinkingGame();
    ~ThreeSixSlapDrinkingGame() = default;

    /**
     * Parses arguments of ThreeSixSlap game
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
     * Executes the ThreeSixSlap game.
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
     * Checks if current number is "Slap" number.
     * This means that instead of the current number current player must slap hands.
     * 
     * Whenever the current number satisfies at least one of the following conditions:
     * a. contains 3 as one of its digits
     * b. contains 6 as one of its digits
     * The current player will slap hands
    */
    bool IsCurrentNumberSlapNumber();

    /**
     * Arguments of ThreeSixSlap command are stored to this class instance.
    */
    std::unique_ptr<DrinkingGameBaseConfiguration> m_game_configuration_ptr;

    long int m_current_number;  /**< The number to be said by current player in turn */
    long int m_current_player;  /**< The current player that has turn in the game */
    std::string m_game_name;
    std::string m_game_description;

};

#endif /* THREESIXSLAPDINKINGGAME_H */