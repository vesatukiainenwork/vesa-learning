#ifndef DRINKINGGAMEFACTORYINTERFACE
#define DRINKINGGAMEFACTORYINTERFACE

/**
 * @file DrinkingGameFactoryInterface.h
 * @brief Header file for interface class DrinkingGameFActoryInterface.
 */

#include "DrinkingGameInterface.h"
#include <memory>
#include <string>
#include <vector>

/**
 * @class DrinkingGameFactoryInterface
 * @brief Class DrinkingGameFactoryInterface contains interface to factory
 * for creation of specific drinking game class instance
 * 
 * Each game is implemented in own subdirectory
 */

class DrinkingGameFactoryInterface
{
public:

    virtual ~DrinkingGameFactoryInterface() {}

    /**
     * Method creates specific drinking game class intance based on the game name and returns 
     * an interface to that instance.
     * 
     * @return returs the specific drinking game instance if game name is valid, othervise nullptr
     */
    virtual std::shared_ptr< DrinkingGameInterface > CreateDrinkingGame(const std::string& game_name) = 0;

};

#endif /* DRINKINGGAMEFACTORYINTERFACE */