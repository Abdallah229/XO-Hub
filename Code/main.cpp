/**
 * @file    main.cpp
 * @brief   Main entry point and game selection menu for XO-Hub.
 *
 * Refactored from: app.cpp
 */

#include "core/InputUtils.h"
#include "games/PyramidTicTacToe.h"
#include "games/Connect4.h"
#include "games/FiveByFiveTicTacToe.h"
#include "games/WordTicTacToe.h"
#include "games/NumericalTicTacToe.h"
#include "games/MisereTicTacToe.h"
#include "games/FourByFourTicTacToe.h"
#include "games/UltimateTicTacToe.h"
#include <iostream>

static void displayMenuInfo()
{
    std::cout << "\n================== Welcome to FCAI Board Games ==========================\n"
              << "   This application is brought to you as part of the CS213 course.\n"
              << "   Developed by:\n"
              << "\tAbdallah Mohamed Abdallah\n"
              << "\tHossam Mohamed Ahmed\n"
              << "\tLoai Walid Hataba\n\n"
              << "   Under the supervision of Dr. Mohammed El-Ramly\n"
              << "   Explore and enjoy 8 exciting board games designed for fun and strategy!\n\n"
              << "   We hope you enjoy the games. Have fun playing!\n"
              << "===========================================================================\n";
}

static void displayGamesMenu()
{
    std::cout << "\n   Available Games:\n"
              << "   1) Pyramid Tic Tac Toe               2) Connect 4\n"
              << "   3) 5x5 Tic Tac Toe                   4) Word Tic Tac Toe\n"
              << "   5) Numerical Tic Tac Toe             6) Misere Tic Tac Toe\n"
              << "   7) 4x4 Tic Tac Toe                   8) Ultimate Tic Tac Toe\n"
              << "   9) Exit :(\n";
}

int main()
{
    displayMenuInfo();
    
    while (true)
    {
        displayGamesMenu();
        int choice = getValidIndex("Enter Your Choice: ", 1, 9);
        
        switch (choice)
        {
            case 1: launchPyramidTicTacToe();    break;
            case 2: launchConnect4();            break;
            case 3: launchFiveByFiveTicTacToe(); break;
            case 4: launchWordTicTacToe();       break;
            case 5: launchNumericalTicTacToe();  break;
            case 6: launchMisereTicTacToe();     break;
            case 7: launchFourByFourTicTacToe(); break;
            case 8: launchUltimateTicTacToe();   break;
            case 9:
                std::cout << "Terminating The Program.\n";
                return 0;
            default:
                break;
        }
    }
    return 0;
}
