/**
 * @file ThreeSixSlapDrinkingGame.cpp
 * @brief Implementation of the ThreeSixSlap drinking game.
 * 
 * This file (class ThreeSixSlapDrinkingGame) contains the implementation of the ThreeSixSlap drinking game.
 * The game rules are defined in the README file in the source directory
 */

#include "ThreeSixSlapDrinkingGame.h"    
#include <sstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <unistd.h>
#include <climits>

ThreeSixSlapDrinkingGame::ThreeSixSlapDrinkingGame() :
m_current_number(1),
m_current_player(1),
m_game_name("three-six-slap")
{
    CreateDescriptionText();
    m_game_configuration_ptr = std::make_unique<DrinkingGameBaseConfiguration>(m_game_name, m_game_description);
}

/*
* Function bool ParseCommandLineArguments(int argc, char*argv[])
*
* Parses the the arguments of ThreeSixSlap game
* Delegates the parsing to configuration class.
*/
bool ThreeSixSlapDrinkingGame::ParseCommandLineArguments(int argc, char*argv[])
{
    std::stringstream error_text_ss;
    if(!m_game_configuration_ptr->ParseCommandLineArguments(argc, argv, error_text_ss))
    {
        // Invalid command line arguments.
        std::cout << error_text_ss.str();
        return false;
    }
    return true;
    
}

/*
* Function void void Run()
*
* Executes the ThreeSixSlap Game.
*/
void ThreeSixSlapDrinkingGame::Run()
{
    std::cout << std::endl;
    std::cout << "------------- Starting three-six-slap game ----------------" << std::endl;
    std::cout << "    number_of_players: " << m_game_configuration_ptr->getNumberOfPlayers() << std::endl;
    std::cout << "    number_of_turns: " << m_game_configuration_ptr->getNumberOfTurns() << std::endl;
    std::cout << "-----------------------------------------------------------" << std::endl;
    std::cout << std::endl;


    // game loop
    while(m_current_number <= m_game_configuration_ptr->getNumberOfTurns())
    {
        // The current player says the current number or slaps hands

        std::stringstream audio_to_say_ss;
    
        if(IsCurrentNumberSlapNumber())
        {
            std::cout << "Player " << m_current_player << ":  \"" << "Slap !!!!!!" << "\"" << std::endl;
            audio_to_say_ss << "slap";
        }
        else
        {
            std::cout << "Player " << m_current_player << ":  \"" <<  m_current_number << "\"" << std::endl;
            audio_to_say_ss << m_current_number;
        }

        if(m_game_configuration_ptr->isVoiceOn())
        {
            // Generate audio with linux shell command "festival"
            std::stringstream audio_command_ss;
            audio_command_ss << "echo " << audio_to_say_ss.str() << " | festival --tts";
            system(audio_command_ss.str().c_str());
            // wait 2 seconds
            sleep(2);
        }

        // Sets next player (sets new value to m_current_player)
        SetNextPlayer();

        m_current_number++;
    }
    
}

/*
Function SetNextPlayer()
*
* Sets the next player (updates the value of m_current_player) based on the
*  - number of players
*  - current player
*/
void ThreeSixSlapDrinkingGame::SetNextPlayer()
{
    if(m_game_configuration_ptr->getNumberOfPlayers() == 1)
    {
        // special case 1 player
        m_current_player = 1;
    }
    else if(m_game_configuration_ptr->getNumberOfPlayers() == 2)
    {
        // special case 2 players
        if(m_current_player == 1)
        {
            m_current_player = 2;
        }
        else if(m_current_player == 2)
        {
            m_current_player = 1;
        }
    }
    else
    {
        // 3 or more players
        if(m_current_player == m_game_configuration_ptr->getNumberOfPlayers())
        {
            m_current_player = 1;
        }
        else
        {
            m_current_player++;
        }
  
    }
}

/*
* Creates description text for drinking game
*/
void ThreeSixSlapDrinkingGame::CreateDescriptionText()
{
    std::stringstream game_description_ss;
    game_description_ss
    << "ThreeSixSlap is a (drinking) game played as follows:" << std::endl
    << "1. Players are arranged in a ring. Let the first player be 1, and the last N, clockwise. Player 1 starts the game." << std::endl
    << "The example game with 8 players:" << std::endl
    << "   (1)" << std::endl
    << "(8)   (2)" << std::endl
    << "(7)   (3)" << std::endl
    << "(6)   (4)" << std::endl
    << "   (5)" << std::endl
    << std::endl
    << "2. In each turn of the game, the player in turn calls out the number one greater than the previous player." << std::endl
    << "Then the turn passes to the next player. The called out numbers start from 1 and are consecutive natural numbers." << std::endl
    << std::endl
    << "3. The game starts clockwise: first player 1, then 2 etc." << std::endl
    << std::endl
    << "4. Whenever the called out number satisfies at least one of the following conditions:" << std::endl
    << "b. contains 3 as one of its digits" << std::endl
    << "b. contains 6 as one of its digits" << std::endl 
    << "The player will slap hands instead of saying the number. The number is still incremented." << std::endl
    << std::endl
    << "5. The game ends, when someone violates some rule. The loser has to down a drink!" << std::endl
    << std::endl
    << "However, this three-six-slap plays sober (read: flawless!) game with the given number of players and turns." << std::endl
    << "It prints out the course of the game: which player shouted what." << std::endl
    << "Constraints:" << std::endl
    << "- The game has 1 or more turns, and 1 or more players." << std::endl
    << "- There are no artificial constraints, except machine integer size." << std::endl
    << "Sample output:" << std::endl
    << std::endl
    << "$ ./drinking-games three-six-slap 5 20" << std::endl
    << "------------- Starting three-six-slap game -----------------" << std::endl
    << "    number_of_players: 5" << std::endl
    << "    number_of_turns: 20" << std::endl
    << "-----------------------------------------------------------" << std::endl

    << "Player 1:  \"1\"" << std::endl
    << "Player 2:  \"2\"" << std::endl
    << "Player 3:  \"Slap !!!!!!\"" << std::endl
    << "Player 4:  \"4\"" << std::endl
    << "Player 5:  \"5\"" << std::endl
    << "Player 1:  \"Slap !!!!!!\"" << std::endl
    << "Player 2:  \"7\"" << std::endl
    << "Player 3:  \"8\"" << std::endl
    << "Player 4:  \"9\"" << std::endl
    << "Player 5:  \"10\"" << std::endl
    << "Player 1:  \"11\"" << std::endl
    << "Player 2:  \"12\"" << std::endl
    << "Player 3:  \"Slap !!!!!!\"" << std::endl
    << "Player 4:  \"14\"" << std::endl
    << "Player 5:  \"15\"" << std::endl
    << "Player 1:  \"Slap !!!!!!\"" << std::endl
    << "Player 2:  \"17\"" << std::endl
    << "Player 3:  \"18\"" << std::endl
    << "Player 4:  \"19\"" << std::endl
    << "Player 5:  \"20\"" << std::endl
    << std::endl;

    m_game_description = game_description_ss.str();
}

/*
* Function bool IsCurrentNumberSlapNumber()
*
* Checks if current number is "Slap" number.
* This means that instead of the current number current player must slap hands.
* 
* Whenever the current number satisfies at least one of the following conditions:
* a. contains 3 as one of its digits
* b. contains 6 as one of its digits
* The current player will slap hands
*/
bool ThreeSixSlapDrinkingGame::IsCurrentNumberSlapNumber()
{
    // Get digits in the number (starting from smallest).
    std::vector <int> digits; 
    long int temp_number = m_current_number;
    while(temp_number != 0 )
    {
        digits.push_back(temp_number%10); 
        temp_number = temp_number/10;
    }

    // Check if there is digit 3 in the number.
    if(std::find(digits.begin(), digits.end(), 3) != digits.end())
    {
        return true;
    }

    // Check if there is digit 3 in the number.
    if(std::find(digits.begin(), digits.end(), 6) != digits.end())
    {
        return true;
    }

    return false;
}