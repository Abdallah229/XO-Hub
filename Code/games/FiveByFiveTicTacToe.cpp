/**
 * @file    games/FiveByFiveTicTacToe.cpp
 * @brief   Launcher for the 5×5 Tic-Tac-Toe game.
 *
 * Refactored from: 5_x_5_XO.cpp
 */

#include "FiveByFiveTicTacToe.h"
#include "../core/InputUtils.h"
#include "../core/GameManager.h"
#include <iostream>

static void showFiveByFiveInfo()
{
    std::cout << "\n===== 5×5 Tic-Tac-Toe =====\n"
              << "Board: 5×5 (24 turns total).\n\n"
              << "Winning: most three-in-a-row sequences at game end wins.\n"
              << "============================\n\n";
    std::cin.ignore();
    std::cin.clear();
}

void launchFiveByFiveTicTacToe()
{
    showFiveByFiveInfo();

    auto *board = new FiveByFiveBoard<char>();
    Player<char> *players[2] = {nullptr, nullptr};

    std::string name1 = getPlayerName(1);
    int choice1 = getPlayerType();
    players[0] = (choice1 == 1)
        ? static_cast<Player<char> *>(new FiveByFiveHumanPlayer<char>(name1, 'X', board))
        : static_cast<Player<char> *>(new FiveByFiveRandomPlayer<char>('X'));

    std::cin.ignore();
    std::string name2 = getPlayerName(2);
    int choice2 = getPlayerType();
    players[1] = (choice2 == 1)
        ? static_cast<Player<char> *>(new FiveByFiveHumanPlayer<char>(name2, 'O', board))
        : static_cast<Player<char> *>(new FiveByFiveRandomPlayer<char>('O'));

    GameManager<char> gm(board, players);
    gm.run();

    delete players[0];
    delete players[1];
    delete board;
}
