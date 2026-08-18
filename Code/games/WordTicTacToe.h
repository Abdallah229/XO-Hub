/**
 * @file    games/WordTicTacToe.h
 * @brief   Word Tic-Tac-Toe — players place letters to form valid words.
 *
 * Board: standard 3×3 grid.
 * Win condition: any row, column, or diagonal forms a valid word
 *   from an external dictionary file (`dic.txt`).
 *
 * Session-state fix: `wordIsRandom` promoted from file-scope static
 * to a Board member variable.
 *
 * Refactored from: word_TicTacToe.h
 */

#ifndef GAMES_WORD_TICTACTOE_H
#define GAMES_WORD_TICTACTOE_H

#include "../core/BoardGame.h"
#include <fstream>
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <string>

// ──────────────────────────────────────────────────────────────────────────────
// Dictionary helpers (implementations in .cpp)
// ──────────────────────────────────────────────────────────────────────────────

std::vector<std::string> loadDictionary(const std::string &filename);
bool isValidWord(const std::string &word, const std::vector<std::string> &dic);

// ──────────────────────────────────────────────────────────────────────────────
// WordBoard<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class WordBoard : public Board<T>
{
    bool isRandom = false;
public:
    std::vector<std::string> dictionary;

    WordBoard();
    ~WordBoard();

    bool update_board(int x, int y, T symbol) override;
    void display_board()                       override;
    bool is_win()                              override;
    bool is_draw()                             override;
    bool game_is_over()                        override;

    void setRandom(bool flag) { isRandom = flag; }
};

// ──────────────────────────────────────────────────────────────────────────────
// WordHumanPlayer<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class WordHumanPlayer : public Player<T>
{
public:
    WordHumanPlayer(std::string name, T symbol);
    void getmove(int &x, int &y) override;
};

// ──────────────────────────────────────────────────────────────────────────────
// WordRandomPlayer<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class WordRandomPlayer : public RandomPlayer<T>
{
public:
    WordRandomPlayer(std::string name, T symbol);
    void getmove(int &x, int &y) override;
};

// ──────────────────────────────────────────────────────────────────────────────
// Launcher declaration
// ──────────────────────────────────────────────────────────────────────────────

void launchWordTicTacToe();

// ──────────────────────────────────────────────────────────────────────────────
// Template implementations
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
WordBoard<T>::WordBoard()
{
    this->rows = this->columns = 3;
    this->n_moves = 0;
    this->board = new T *[this->rows];
    for (int i = 0; i < this->rows; ++i)
    {
        this->board[i] = new T[this->columns];
        for (int j = 0; j < this->columns; ++j)
            this->board[i][j] = T();
    }
    dictionary = loadDictionary("dic.txt");
}

template <typename T>
WordBoard<T>::~WordBoard()
{
    for (int i = 0; i < this->rows; ++i) delete[] this->board[i];
    delete[] this->board;
}

template <typename T>
bool WordBoard<T>::update_board(int x, int y, T symbol)
{
    if (x < 0 || x >= this->rows || y < 0 || y >= this->columns || this->board[x][y] != T())
    {
        if (!isRandom) std::cout << "Invalid input — choose an empty cell.\n";
        return false;
    }
    this->board[x][y] = symbol;
    ++this->n_moves;
    return true;
}

template <typename T>
void WordBoard<T>::display_board()
{
    std::cout << "\n   0   1   2\n  +---+---+---+\n";
    for (int i = 0; i < this->rows; ++i)
    {
        std::cout << i << " |";
        for (int j = 0; j < this->columns; ++j)
            std::cout << " " << this->board[i][j] << " |";
        std::cout << "\n  +---+---+---+\n";
    }
}

template <typename T>
bool WordBoard<T>::is_win()
{
    for (int i = 0; i < this->rows; ++i)
    {
        std::string row, col;
        for (int j = 0; j < this->columns; ++j)
        {
            row += this->board[i][j];
            col += this->board[j][i];
        }
        if (isValidWord(row, dictionary) || isValidWord(col, dictionary)) return true;
    }
    std::string d1, d2;
    for (int i = 0; i < this->rows; ++i)
    {
        d1 += this->board[i][i];
        d2 += this->board[i][this->rows - i - 1];
    }
    return isValidWord(d1, dictionary) || isValidWord(d2, dictionary);
}

template <typename T>
bool WordBoard<T>::is_draw()
{
    return (this->n_moves == 9 && !is_win());
}

template <typename T>
bool WordBoard<T>::game_is_over()
{
    return is_win() || is_draw();
}

template <typename T>
WordHumanPlayer<T>::WordHumanPlayer(std::string name, T symbol)
    : Player<T>(std::move(name), symbol) {}

template <typename T>
void WordHumanPlayer<T>::getmove(int &x, int &y)
{
    std::cout << "\nEnter row col (0-2): ";
    std::cin >> x >> y;
    std::cout << "Enter letter: ";
    char letter; std::cin >> letter;
    this->symbol = static_cast<T>(std::toupper(static_cast<int>(letter)));
}

template <typename T>
WordRandomPlayer<T>::WordRandomPlayer(std::string name, T symbol)
    : RandomPlayer<T>(symbol)
{
    this->dimension = 3;
    this->name = std::move(name);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

template <typename T>
void WordRandomPlayer<T>::getmove(int &x, int &y)
{
    x = std::rand() % this->dimension;
    y = std::rand() % this->dimension;
    this->symbol = static_cast<T>('A' + std::rand() % 26);
}

#endif // GAMES_WORD_TICTACTOE_H
