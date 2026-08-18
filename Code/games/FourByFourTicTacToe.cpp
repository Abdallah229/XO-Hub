/**
 * @file    games/FourByFourTicTacToe.cpp
 * @brief   Launcher for 4×4 Sliding Tic-Tac-Toe.
 *
 * Refactored from: 4_x_4_XO.cpp
 */

#include "FourByFourTicTacToe.h"
#include "../core/InputUtils.h"
#include "../core/GameManager.h"
#include <iostream>

static void showFourByFourInfo()
{
    std::cout << "\n===== 4×4 Sliding Tic-Tac-Toe =====\n"
              << "Board: 4×4 grid. Each player has 4 tokens pre-placed.\n\n"
              << "Rules: On your turn, select one of your tokens, then move it to an adjacent empty cell.\n"
              << "Winning: Align three tokens in a row (horizontal, vertical, or diagonal).\n"
              << "===================================\n\n";
    std::cin.ignore();
    std::cin.clear();
}

void launchFourByFourTicTacToe()
{
    showFourByFourInfo();

    auto *board = new FourByFourBoard<char>();
    Player<char> *players[2] = {nullptr, nullptr};

    std::string name1 = getPlayerName(1);
    int choice1 = getPlayerType();
    players[0] = (choice1 == 1)
        ? static_cast<Player<char> *>(new FourByFourHumanPlayer<char>(name1, 'X', board))
        : static_cast<Player<char> *>(new FourByFourRandomPlayer<char>(name1, 'X'));
    if (choice1 == 2) board->setRandom(true);

    std::cin.ignore();
    std::string name2 = getPlayerName(2);
    int choice2 = getPlayerType();
    players[1] = (choice2 == 1)
        ? static_cast<Player<char> *>(new FourByFourHumanPlayer<char>(name2, 'O', board))
        : static_cast<Player<char> *>(new FourByFourRandomPlayer<char>(name2, 'O'));
    if (choice2 == 2) board->setRandom(true);

    GameManager<char> gm(board, players);
    gm.run();

    delete players[0];
    delete players[1];
    delete board;
}
