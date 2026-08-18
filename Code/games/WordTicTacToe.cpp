/**
 * @file    games/WordTicTacToe.cpp
 * @brief   Dictionary helpers and launcher for Word Tic-Tac-Toe.
 *
 * Refactored from: word_TicTacToe.cpp
 * Non-template free functions live here exclusively, eliminating ODR issues.
 */

#include "WordTicTacToe.h"
#include "../core/InputUtils.h"
#include "../core/GameManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>

// ── Dictionary helpers ────────────────────────────────────────────────────────

std::vector<std::string> loadDictionary(const std::string &filename)
{
    std::vector<std::string> dic;
    std::ifstream file(filename);
    std::string word;
    while (file >> word) dic.push_back(word);
    return dic;
}

bool isValidWord(const std::string &word, const std::vector<std::string> &dic)
{
    return std::binary_search(dic.begin(), dic.end(), word);
}

// ── Launcher ──────────────────────────────────────────────────────────────────

static void showWordInfo()
{
    std::cout << "\n===== Word Tic-Tac-Toe =====\n"
              << "Board: 3×3 grid.\n\n"
              << "Rules: place letters instead of X/O.\n"
              << "Winning: a row/col/diagonal forms a valid English word.\n"
              << "===========================\n\n";
    std::cin.ignore();
    std::cin.clear();
}

void launchWordTicTacToe()
{
    showWordInfo();

    auto *board = new WordBoard<char>();
    Player<char> *players[2] = {nullptr, nullptr};

    std::string name1 = getPlayerName(1);
    int choice1 = getPlayerType();
    players[0] = (choice1 == 1)
        ? static_cast<Player<char> *>(new WordHumanPlayer<char>(name1, ' '))
        : static_cast<Player<char> *>(new WordRandomPlayer<char>(name1, ' '));

    std::cin.ignore();
    std::string name2 = getPlayerName(2);
    int choice2 = getPlayerType();
    players[1] = (choice2 == 1)
        ? static_cast<Player<char> *>(new WordHumanPlayer<char>(name2, ' '))
        : static_cast<Player<char> *>(new WordRandomPlayer<char>(name2, ' '));

    GameManager<char> gm(board, players);
    gm.run();

    delete players[0];
    delete players[1];
    delete board;
}
