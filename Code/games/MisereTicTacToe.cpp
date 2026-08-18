/**
 * @file    games/MisereTicTacToe.cpp
 * @brief   Launcher for Misère Tic-Tac-Toe.
 *
 * Refactored from: misere_3_x_3_XO.cpp
 */

#include "MisereTicTacToe.h"
#include "../core/InputUtils.h"
#include "../core/GameManager.h"
#include <iostream>

static void showMisereInfo()
{
    std::cout << "\n===== Misère Tic-Tac-Toe =====\n"
              << "Board: 3×3 grid.\n\n"
              << "Winning: the player who completes three-in-a-row LOSES.\n"
              << "===============================\n\n";
    std::cin.ignore();
    std::cin.clear();
}

void launchMisereTicTacToe()
{
    showMisereInfo();

    auto *board = new MisereBoard<char>();
    Player<char> *players[2] = {nullptr, nullptr};

    std::string name1 = getPlayerName(1);
    int choice1 = getPlayerType();
    players[0] = (choice1 == 1)
        ? static_cast<Player<char> *>(new MisereHumanPlayer<char>(name1, 'X', board))
        : static_cast<Player<char> *>(new MisereRandomPlayer<char>('X', board));

    std::cin.ignore();
    std::string name2 = getPlayerName(2);
    int choice2 = getPlayerType();
    players[1] = (choice2 == 1)
        ? static_cast<Player<char> *>(new MisereHumanPlayer<char>(name2, 'O', board))
        : static_cast<Player<char> *>(new MisereRandomPlayer<char>('O', board));

    GameManager<char> gm(board, players);
    gm.run();

    delete players[0];
    delete players[1];
    delete board;
}
