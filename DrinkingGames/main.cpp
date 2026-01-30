/**
 * @file main.cpp
 * 
 * @brief Implementation of "drinking_games" command.
 * 
 * Main function that implements the drinking_games command.
 * The command executes a drinking game based on the command line arguments.
 * The first argument is the name of the game and the next ones are arguments to the game itself.
 * 
 * Usage: drinking_games <game_name> <arguments to game>
 *  
 */

#include "DrinkingGames.h"
#include "DrinkingGameFactory.h"

int main(int argc, char*argv[])
{


    auto game_factory = std::make_shared<DrinkingGameFactory>();
    DrinkingGames drinking_games(game_factory);

    // Parse command line arguments.
    if(!drinking_games.ParseCommandLineArguments(argc, argv))
    {
        return 1;
    }

    // The arguments are valid, we can start the game.
    drinking_games.Run();

    return 0;
}