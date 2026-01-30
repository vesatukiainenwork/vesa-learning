/**
 * @file LiftoffDrinkingGame.cpp
 * @brief Implementation of the Liftoff drinking game.
 * 
 * This file (class LiftoffDrinkingGame) contains the implementation of the Liftoff drinking game.
 * The game rules are defined in the README file in the source directory
 */

#include "LiftoffDrinkingGame.h"    
#include <sstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <unistd.h>
#include <climits>

LiftoffDrinkingGame::LiftoffDrinkingGame() :
m_current_number(1),
m_current_player(1),
m_current_direction(CLOCKWISE),
m_game_name("liftoff")
{
    CreateDescriptionText();
    m_game_configuration_ptr = std::make_unique<DrinkingGameBaseConfiguration>(m_game_name, m_game_description);
}

/*
* Function bool ParseCommandLineArguments(int argc, char*argv[])
*
* Parses the the arguments of Liftoff game.
* Delegates the parsing to configuration class.
*/
bool LiftoffDrinkingGame::ParseCommandLineArguments(int argc, char*argv[])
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
* Executes the Liftoff Game.
*/
void LiftoffDrinkingGame::Run()
{
    std::cout << std::endl;
    std::cout << "------------- Starting liftoff game -----------------" << std::endl;
    std::cout << "    number_of_players: " << m_game_configuration_ptr->getNumberOfPlayers() << std::endl;
    std::cout << "    number_of_turns: " << m_game_configuration_ptr->getNumberOfTurns() << std::endl;
    std::cout << "-----------------------------------------------------" << std::endl;
    std::cout << std::endl;


    // game loop
    while(m_current_number <= m_game_configuration_ptr->getNumberOfTurns())
    {
        // The current player says the current number or "Liftoff"

        std::stringstream audio_to_say_ss;
    
        if(IsCurrentNumberLiftOffNumber())
        {
            std::cout << "Player " << m_current_player << ":  \"" << "Liftoff!!!!!!" << "\"" << std::endl;
            audio_to_say_ss << "liftoff";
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

        // Sets new game direction.
        SetDirection();
    
        // Sets next player (sets new value to m_current_player)
        SetNextPlayer();
    
        m_current_number++;
    }
    
}

/*
* Creates description text for drinking game
*/
void LiftoffDrinkingGame::CreateDescriptionText()
{
    std::stringstream game_description_ss;
    game_description_ss
    << "Liftoff is a (drinking) game played as follows:" << std::endl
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
    << "4. If the called out number has more than 1 digits, and all of the digits are the same (such as 11, 33, or 444)," << std::endl
    << "the game direction changes AFTER such number is called out. Example: if player 2 called 10, player 3 called 11," << std::endl
    << "player 2 will call 12." << std::endl
    << std::endl
    << "5. Whenever the called out number satisfies at least one of the following conditions:" << std::endl
    << "a. divisible by 7" << std::endl
    << "b. contains 7 as one of its digits" << std::endl
    << "c. the sum of the digits is seven" << std::endl
    << "The player will call \"Liftoff\" instead of the number. The number is still incremented." << std::endl
    << "A number (such as 77) may both change the direction and be called \"Liftoff\"" << std::endl
    << std::endl
    << "6. The game ends, when someone violates some rule. The loser has to down a drink!" << std::endl
    << std::endl
    << "liftoff command plays sober (read: flawless!) Liftoff game with the given number of players and turns." << std::endl
    << "It prints out the course of the game: which player shouted what." << std::endl
    << "Constraints:" << std::endl
    << "- The game has 1 or more turns, and 1 or more players." << std::endl
    << "- There are no artificial constraints, except machine integer size." << std::endl
    << "- Although the real life game is perhaps interesting only with 3 to 10 players," << std::endl
    << "the cases of 1, 2 and >10 players are well defined, and should be handled." << std::endl
    << "Sample output:" << std::endl
    << std::endl
    << "> drinking-games liftoff 5 20" << std::endl
    << "---------- Starting liftoff game --------------" << std::endl
    << "    number_of_players: 5" << std::endl
    << "    number_of_turns: 20" << std::endl
    << "-----------------------------------------------" << std::endl
    << std::endl
    << "Player 1: \"1\"" << std::endl
    << "Player 2: \"2\"" << std::endl
    << "Player 3: \"3\"" << std::endl
    << "Player 4: \"4\"" << std::endl
    << "Player 5: \"5\"" << std::endl
    << "Player 1: \"6\"" << std::endl
    << "Player 2: \"Liftoff!\"" << std::endl
    << "Player 3: \"8\"" << std::endl
    << "Player 4: \"9\"" << std::endl
    << "Player 5: \"10\"" << std::endl
    << "Player 1: \"11\"" << std::endl
    << "Player 5: \"12\"" << std::endl
    << "Player 4: \"13\"" << std::endl
    << "Player 3: \"Liftoff!\"" << std::endl
    << "Player 2: \"15\"" << std::endl
    << "Player 1: \"Liftoff!\"" << std::endl
    << "Player 5: \"Liftoff!\"" << std::endl
    << "Player 4: \"18\"" << std::endl
    << "Player 3: \"19\"" << std::endl
    << "Player 2: \"20\"" << std::endl;

    m_game_description = game_description_ss.str();
}

/*
* Function bool IsCurrentNumberLiftOffNumber()
*
* Checks if current player must call "Liftoff" instead of current number.
*
* Whenever the current number satisfies at least one of the following conditions:
* a. divisible by 7
* b. contains 7 as one of its digits
* c. the sum of the digits is seven
* The current player will call "Liftoff" instead of the current number.
*/
bool LiftoffDrinkingGame::IsCurrentNumberLiftOffNumber()
{
    // Check if number is divisible by 7.
    if(m_current_number%7 == 0)
    {
        return true;
    }

    // Get digits in the number (starting from smallest).
    std::vector <int> digits; 
    long int temp_number = m_current_number;
    while(temp_number != 0 )
    {
        digits.push_back(temp_number%10); 
        temp_number = temp_number/10;
    }

    // Check if there is digit 7 in the number.
    if(std::find(digits.begin(), digits.end(), 7) != digits.end())
    {
        return true;
    }

    // Check if the sum of the digits is 7.
    int sum = 0;
    for (auto& digit : digits)
    {
        sum += digit;
    }

    if(sum == 7)
    {
        return true;
    }

    return false;
}

/*
* Function bool IsCurrentNumberChangeDirectionNumber()
*
* Checks if game direction changes.
* If the current number has more than 1 digits, and all of the digits are the same (such as 11, 33, or 444)
* the game direction changes.
*/
bool LiftoffDrinkingGame::IsCurrentNumberChangeDirectionNumber()
{
    // Check first if there is only one digit. then we do not change direction
    if(m_current_number < 10)
    {
        return false;
    }

    // We change direction if all the digits in the number are the same i.e 111, 222, 33 etc.
    // Loop through digits in the number (starting from smallest).
    // All digits must be the same as the first one.
    long int temp_number = m_current_number;
    unsigned int digit_index = 1;
    unsigned int first_digit;
    unsigned int current_digit;
    bool digits_are_same = true;
    while(temp_number != 0)
    {
        current_digit = temp_number%10;
        if(digit_index == 1)
        {
            first_digit = current_digit;
        }
        else
        {
            if(current_digit != first_digit)
            {
                digits_are_same = false;
                break;
            }

        }
        digit_index++;
        temp_number = temp_number/10;
    }
    
    return digits_are_same;

}

/*
* Function void SetDirection()
*
* Sets the new game direction if the current number changes the direction
*/
void LiftoffDrinkingGame::SetDirection()
{
    if(IsCurrentNumberChangeDirectionNumber())
    {
        if(m_current_direction == CLOCKWISE)
        {
            m_current_direction = COUNTER_CLOCKWISE;
        }
        else if(m_current_direction == COUNTER_CLOCKWISE)
        {
            m_current_direction = CLOCKWISE;
        }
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
void LiftoffDrinkingGame::SetNextPlayer()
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
        if(m_current_direction == CLOCKWISE)
        {
            if(m_current_player == m_game_configuration_ptr->getNumberOfPlayers())
            {
                m_current_player = 1;
            }
            else
            {
                m_current_player++;
            }

        }
        else if(m_current_direction == COUNTER_CLOCKWISE)
        {
            if(m_current_player == 1)
            {
                m_current_player = m_game_configuration_ptr->getNumberOfPlayers();
            }
            else
            {
                m_current_player--;
            }
        }
    }
}