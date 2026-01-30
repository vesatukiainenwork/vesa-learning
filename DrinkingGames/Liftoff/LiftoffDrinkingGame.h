
#ifndef LIFTOFFDRINKINGGAME_H
#define LIFTOFFDRINKINGGAME_H

/**
 * @file LiftoffDrinkingGame.h
 * @brief Header file for class LiftoffDrinkingGame.
 */

#include "DrinkingGameInterface.h"
#include "DrinkingGameBaseConfiguration.h"

/**
 * @class LiftoffDrinkingGame
 * @brief Class LiftoffDrinkingGame contains the logic to run the Liftoff drinking game.
 * 
 * Class LiftoffDrinkingGame is used to run the Liftoff drinking game.
 * First one must parse the command line arguments by calling fuction ParseCommandLineArguments.
 * Then the game logic can be executed by calling function Run
 * 
 * The game rules are defined in the README file in the source directory.
 */

class LiftoffDrinkingGame : public DrinkingGameInterface
{
    enum GameDirection
    {
        CLOCKWISE = 1,
        COUNTER_CLOCKWISE = 2

    };

public:
    /**
     * Default contructor
     */
    LiftoffDrinkingGame();
    ~LiftoffDrinkingGame() = default;

    /**
     * Parses arguments of liftoff game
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
     * Executes the liftoff game.
     * Implementation of DrinkingGameInterface.
     */
    void Run() override;

private:

    /**
     * Creates description text for drinking game
     */
    void CreateDescriptionText();

    /**
     * Checks if current number is the liftoff number.
     * This means that instead of the current number current player must call "liftoff".
     * 
     * Whenever the current number satisfies at least one of the following conditions:
     * a. divisible by 7
     * b. contains 7 as one of its digits
     * c. the sum of the digits is seven
     * The current player will call "Liftoff" instead of the current number.
     */
    bool IsCurrentNumberLiftOffNumber();

    /**
     * Checks if m_current number is such that the direction of the game changes.
     * If the current number has more than 1 digits, and all of the digits are the same (such as 11, 33, or 444)
     * the game direction changes.
     */
    bool IsCurrentNumberChangeDirectionNumber();

    /**
     * Sets the new direction of the game based on current number and current direction.
     */
    void SetDirection();

    /**
     * Sets the next player in turn.
     * 
     * Sets the next player (updates the value of m_current_player) based on the
     * - number of players
     * - game direction
     * - current player
     */
    void SetNextPlayer();

    /**
     * Arguments of liftoff command are stored to this class instance.
    */
    std::unique_ptr<DrinkingGameBaseConfiguration> m_game_configuration_ptr;

    long int m_current_number;  /**< The number to be said by current player in turn */
    long int m_current_player;  /**< The current player that has turn in the game */
    GameDirection m_current_direction = CLOCKWISE;  /**< The current direction of the game */
    std::string m_game_name;
    std::string m_game_description;

};

#endif /* LIFTOFFDRINKINGGAME_H */