
#ifndef DRINKINGGAMEINTERFACE_H
#define DRINKINGGAMEINTERFACE_H

/**
 * @file DrinkingGameInterface.h
 * @brief Header file for intetface class DrinkingGameInterface.
 */

#include <memory>

/**
 * @class DrinkingGameInterface
 * @brief Class DrinkingGames contains interface that each drinking game must implement
 * 
 * Each game is implemented in own subdirectory and
 * the game rules are defined in the README file in that directory.
 */

class DrinkingGameInterface
{
public:

    ~DrinkingGameInterface() = default;

    /**
     * Parses arguments for the drinking game
     * 
     * @param argc number of command line arguments for the drinking game
     * @param argv array containing the arguments as strings
     * 
     * @return true if parsing is successfull, false if arguments are invalid
     */
    // 
    virtual bool ParseCommandLineArguments(int argc, char*argv[]) = 0;

    /**
     * Executes the game
     */
    virtual void Run() = 0;

};

#endif /* DRINKINGGAMEINTERFACE_H */