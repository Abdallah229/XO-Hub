/**
 * @file    games/Connect4.cpp
 * @brief   Launcher for the Connect 4 game.
 *
 * Refactored from: connect4.cpp
 */

#include "Connect4.h"
#include "../core/InputUtils.h"
#include "../core/GameManager.h"
#include <iostream>

static void showConnect4Info()
{
    std::cout << "\n===== Connect 4 =====\n"
              << "Board: 7 columns × 6 rows. Drop tokens — they fall to the lowest cell.\n\n"
              << "Winning: form four-in-a-row (horizontal, vertical, or diagonal).\n"
              << "=====================\n\n";
    std::cin.ignore();
    std::cin.clear();
}

void launchConnect4()
{
    showConnect4Info();

    auto *board = new Connect4Board<char>();
    Player<char> *players[2] = {nullptr, nullptr};

    // Player 1
    std::string name1 = getPlayerName(1);
    int choice1 = getPlayerType();
    players[0] = (choice1 == 1)
        ? static_cast<Player<char> *>(new Connect4HumanPlayer<char>(name1, 'X'))
        : static_cast<Player<char> *>(new Connect4RandomPlayer<char>(name1, 'X'));

    // Player 2
    std::cin.ignore();
    std::string name2 = getPlayerName(2);
    int choice2 = getPlayerType();
    players[1] = (choice2 == 1)
        ? static_cast<Player<char> *>(new Connect4HumanPlayer<char>(name2, 'O'))
        : static_cast<Player<char> *>(new Connect4RandomPlayer<char>(name2, 'O'));

    GameManager<char> gm(board, players);
    gm.run();

    delete players[0];
    delete players[1];
    delete board;
}
