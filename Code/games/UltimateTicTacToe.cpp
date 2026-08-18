/**
 * @file    games/UltimateTicTacToe.cpp
 * @brief   Launcher for Ultimate Tic-Tac-Toe.
 *
 * Refactored from: ultimate_XO.cpp
 */

#include "UltimateTicTacToe.h"
#include "../core/InputUtils.h"
#include "../core/GameManager.h"
#include <iostream>

static void showUltimateInfo()
{
    std::cout << "\n===== Ultimate Tic-Tac-Toe =====\n"
              << "Board: 9×9 grid of smaller Tic-Tac-Toe boards.\n\n"
              << "Rules: Play Tic-Tac-Toe on the smaller boards. Winning a small board claims that sector on the main board.\n"
              << "Winning: Win three smaller boards in a row (horizontal, vertical, or diagonal).\n"
              << "================================\n\n";
    std::cin.ignore();
    std::cin.clear();
}

void launchUltimateTicTacToe()
{
    showUltimateInfo();

    auto *board = new UltimateBoard<char>();
    Player<char> *players[2] = {nullptr, nullptr};

    std::string name1 = getPlayerName(1);
    int choice1 = getPlayerType();
    players[0] = (choice1 == 1)
        ? static_cast<Player<char> *>(new UltimateHumanPlayer<char>(name1, 'X', board))
        : static_cast<Player<char> *>(new UltimateRandomPlayer<char>('X', board));

    std::cin.ignore();
    std::string name2 = getPlayerName(2);
    int choice2 = getPlayerType();
    players[1] = (choice2 == 1)
        ? static_cast<Player<char> *>(new UltimateHumanPlayer<char>(name2, 'O', board))
        : static_cast<Player<char> *>(new UltimateRandomPlayer<char>('O', board));

    GameManager<char> gm(board, players);
    gm.run();

    delete players[0];
    delete players[1];
    delete board;
}
