/**
 * @file    games/PyramidTicTacToe.cpp
 * @brief   Launcher for the Pyramid Tic-Tac-Toe game.
 *
 * Contains only non-template code: the info banner and the game setup function.
 * Template implementations live in PyramidTicTacToe.h.
 *
 * Refactored from: pyramic_TicTacToe.cpp
 * Key change: `makeIndex()` renamed to `pyramidCellToIndex()` (inline in .h),
 *             launcher refactored to pass board pointer to players for
 *             random-flag control without global state.
 */

#include "PyramidTicTacToe.h"
#include "../core/InputUtils.h"
#include "../core/GameManager.h"
#include <iostream>

static void showPyramidInfo()
{
    std::cout << "\n===== Pyramid Tic-Tac-Toe =====\n"
              << "Board: pyramid shape (base 5, middle 3, top 1).\n\n"
              << "Rules:\n"
              << "  - Players alternate marking Xs and Os.\n\n"
              << "Winning:\n"
              << "  - First to get three-in-a-row (vertical, horizontal, or diagonal) wins.\n"
              << "================================\n\n";
    std::cin.ignore();
    std::cin.clear();
}

static Player<char> *createPyramidPlayer(int choice,
                                          const std::string &name,
                                          char symbol,
                                          PyramidBoard<char> *board)
{
    if (choice == 1)
        return new PyramidHumanPlayer<char>(name, symbol);

    // Random player — inform the board so it suppresses error messages.
    auto *rp = new PyramidRandomPlayer<char>(name, symbol);
    board->setRandom(true);
    return rp;
}

void launchPyramidTicTacToe()
{
    showPyramidInfo();

    auto *board = new PyramidBoard<char>();
    Player<char> *players[2] = {nullptr, nullptr};

    // Player 1
    std::string name1 = getPlayerName(1);
    players[0] = createPyramidPlayer(getPlayerType(), name1, 'X', board);

    // Player 2
    std::cin.ignore();
    std::string name2 = getPlayerName(2);
    players[1] = createPyramidPlayer(getPlayerType(), name2, 'O', board);

    GameManager<char> gm(board, players);
    gm.run();

    delete players[0];
    delete players[1];
    delete board;
}
