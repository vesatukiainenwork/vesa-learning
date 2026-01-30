/**
 * @file OneOneDrinkingGame.cpp
 * @brief Implementation of the OneOne drinking game.
 * 
 * This file (class OneOneDrinkingGame) contains the implementation of the OneOne drinking game.
 * The game rules are defined in the README file in the source directory
 */

#include "OneOneDrinkingGame.h"    
#include <sstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <unistd.h>
#include <climits>

OneOneDrinkingGame::OneOneDrinkingGame() :
m_current_number(1),
m_current_player(1),
m_game_name("one-one")
{
    CreateDescriptionText();
    m_game_configuration_ptr = std::make_unique<DrinkingGameBaseConfiguration>(m_game_name, m_game_description);
}

/*
* Function bool ParseCommandLineArguments(int argc, char*argv[])
*
* Parses the the arguments of one-one game.
* Delegates the parsing to configuration class.
*/
bool OneOneDrinkingGame::ParseCommandLineArguments(int argc, char*argv[])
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
* Executes the OneOne Game.
*/
void OneOneDrinkingGame::Run()
{
    std::cout << std::endl;
    std::cout << "------------- Starting one-one game -----------------" << std::endl;
    std::cout << "    number_of_players: " << m_game_configuration_ptr->getNumberOfPlayers() << std::endl;
    std::cout << "    number_of_turns: " << m_game_configuration_ptr->getNumberOfTurns() << std::endl;
    std::cout << "-----------------------------------------------------" << std::endl;
    std::cout << std::endl;


    // game loop
    while(m_current_number <= m_game_configuration_ptr->getNumberOfTurns())
    {
        // The current player says the current number or "One" as many times as there is digit 1 in the number

        std::stringstream audio_to_say_ss;
        unsigned int number_of_digit_one_in_current_number = GetAmountOfOnesInCurrentNumber();

        if(number_of_digit_one_in_current_number > 0)
        {
            std::stringstream one_one_ss;
            for(unsigned int i = 0; i < number_of_digit_one_in_current_number; i++)
            {
                one_one_ss << "one ";
            }
            std::cout << "Player " << m_current_player << ":  \"" << one_one_ss.str() << "\"" << std::endl;
            audio_to_say_ss << one_one_ss.str();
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
*  - game direction
*  - current player
*/
void OneOneDrinkingGame::SetNextPlayer()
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
void OneOneDrinkingGame::CreateDescriptionText()
{
    std::stringstream game_description_ss;
    game_description_ss
    << "OneOne is a (drinking) game played as follows:" << std::endl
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
    << "4. Whenever the called out number contains at least 1 as one of its digits:" << std::endl
    << "Instead of the number the player will say \"One\" as many times as there is digit 1 in the number." << std::endl
    << "The number is still incremented." << std::endl
    << std::endl
    << "5. The game ends, when someone violates some rule. The loser has to down a drink!" << std::endl
    << std::endl
    << " The OneOne game plays sober (read: flawless!) with the given number of players and turns." << std::endl
    << "It prints out the course of the game: which player shouted what." << std::endl
    << "Constraints:" << std::endl
    << "- The game has 1 or more turns, and 1 or more players." << std::endl
    << "- There are no artificial constraints, except machine integer size." << std::endl
    << "Sample output:" << std::endl
    << std::endl
    << "> ./drinking-games one-one 5 15" << std::endl
    << std::endl
    << "------------- Starting one-one game -----------------" << std::endl
    << "    number_of_players: 5" << std::endl
    << "    number_of_turns: 15" << std::endl
    << "------------------------------------------------------" << std::endl
    << std::endl
    << "Player 1:  \"one \"" << std::endl
    << "Player 2:  \"2\"" << std::endl
    << "Player 3:  \"3\"" << std::endl
    << "Player 4:  \"4\"" << std::endl
    << "Player 5:  \"5\"" << std::endl
    << "Player 1:  \"6\"" << std::endl
    << "Player 2:  \"7\"" << std::endl
    << "Player 3:  \"8\"" << std::endl
    << "Player 4:  \"9\"" << std::endl
    << "Player 5:  \"one \"" << std::endl
    << "Player 1:  \"one one \"" << std::endl
    << "Player 2:  \"one \"" << std::endl
    << "Player 3:  \"one \"" << std::endl
    << "Player 4:  \"one \"" << std::endl
    << "Player 5:  \"one \"" << std::endl
    << std::endl;
    m_game_description = game_description_ss.str();
}

/*
* Function unsigned int GetAmountOfOnesInCurrentNumber()
*
* Finds the amount of digit 1 in the current number
*/
unsigned int OneOneDrinkingGame::GetAmountOfOnesInCurrentNumber()
{
    // Get digits in the number (starting from smallest).
    // if digit is 1 increment counter
    long int temp_number = m_current_number;
    unsigned int number_of_ones = 0;
    unsigned int current_digit = 0;
    while(temp_number != 0 )
    {
        current_digit = temp_number%10;
        temp_number = temp_number/10;
        if(current_digit == 1)
        {
            number_of_ones++;
        }
    }

    return number_of_ones;
}