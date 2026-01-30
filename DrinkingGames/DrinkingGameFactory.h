#ifndef DRINKINGGAMEFACTORY_H
#define DRINKINGGAMEFACTORY_H

/**
 * @file DrinkingGameFactory.h
 * @brief Header file for class DrinkingGameFactory.
 */

#include "DrinkingGameFactoryInterface.h"

/**
 * @class DrinkingGameFactory
 * @brief Class DrinkingGameFactory creates specific drinking game class instance based on the game name.
 * 
 * Class DrinkingGameFactory implements the DrinkingGameFactoryInterface.
 * Function CreateDrinkingGame creates specific drinking game class instance based on the game name.
 * 
 * Each game is implemented in own subdirectory
 */

class DrinkingGameFactory : public DrinkingGameFactoryInterface
{
public:

    DrinkingGameFactory() = default;
    ~DrinkingGameFactory() = default;

    /**
     * Method creates specific drinking game class intance based on the game name and returns 
     * an interface to that instance.
     * 
     * @return returs the specific drinking game instance if game name is valid, othervise nullptr
     */
    std::shared_ptr<DrinkingGameInterface> CreateDrinkingGame(const std::string& game_name) override;

};

#endif /* DRINKINGGAMEFACTORY_H */