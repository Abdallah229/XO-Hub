/**
 * @file    games/NumericalTicTacToe.cpp
 * @brief   Launcher for the Numerical Tic-Tac-Toe game.
 *
 * Refactored from: numberd_TicTacToe.cpp
 * Key change: pools are sourced from the board object (not global statics)
 *             and passed to each player at construction time.
 */

#include "NumericalTicTacToe.h"
#include "../core/InputUtils.h"
#include "../core/GameManager.h"
#include <iostream>

static void showNumericalInfo()
{
    std::cout << "\n===== Numerical Tic-Tac-Toe =====\n"
              << "Board: 3×3 grid.\n"
              << "Player 1 (odd):  1 3 5 7 9\n"
              << "Player 2 (even): 2 4 6 8\n\n"
              << "Winning: any row/col/diagonal that sums to 15 with all 3 cells filled.\n"
              << "==================================\n\n";
    std::cin.ignore();
    std::cin.clear();
}

void launchNumericalTicTacToe()
{
    showNumericalInfo();

    auto *board = new NumericalBoard<int>();
    Player<int> *players[2] = {nullptr, nullptr};

    // Player 1 uses odd numbers.
    std::string name1 = getPlayerName(1);
    int choice1 = getPlayerType();
    players[0] = (choice1 == 1)
        ? static_cast<Player<int> *>(new NumericalHumanPlayer<int>(name1, 1, &board->oddPool))
        : static_cast<Player<int> *>(new NumericalRandomPlayer<int>(name1, 1, &board->oddPool));

    // Player 2 uses even numbers.
    std::cin.ignore();
    std::string name2 = getPlayerName(2);
    int choice2 = getPlayerType();
    players[1] = (choice2 == 1)
        ? static_cast<Player<int> *>(new NumericalHumanPlayer<int>(name2, 0, &board->evenPool))
        : static_cast<Player<int> *>(new NumericalRandomPlayer<int>(name2, 0, &board->evenPool));

    GameManager<int> gm(board, players);
    gm.run();

    delete players[0];
    delete players[1];
    delete board;
}
