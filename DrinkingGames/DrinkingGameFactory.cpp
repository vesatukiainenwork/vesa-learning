/**
 * @file DrinkingGameFactory.cpp
 * @brief Implementation of class DrinkingGameFactory.
 */

#include "DrinkingGameFactory.h"
#include "LiftoffDrinkingGame.h"
#include "ThreeSixSlapDrinkingGame.h"
#include "OneOneDrinkingGame.h"

/**
 * Method creates specific drinking game class intance based on the game name and returns 
 * an interface to that instance.
 * 
 * @return returs the specific drinking game instance if game name is valid, othervise nullptr
 */
std::shared_ptr< DrinkingGameInterface > DrinkingGameFactory::CreateDrinkingGame(const std::string& game_name)
{
    if(game_name == "liftoff")
    {
        return std::make_shared<LiftoffDrinkingGame>();
    }
    if(game_name == "three-six-slap")
    {
        return std::make_shared<ThreeSixSlapDrinkingGame>();
    }
    if(game_name == "one-one")
    {
        return std::make_shared<OneOneDrinkingGame>();
    }

    return nullptr;
}