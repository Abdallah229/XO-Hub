/**
 * @file    games/NumericalTicTacToe.h
 * @brief   Numerical Tic-Tac-Toe board and player types.
 *
 * Board: standard 3×3 grid.
 * Player 1 places odd numbers {1,3,5,7,9}; Player 2 places even numbers {2,4,6,8}.
 * Win condition: any row, column, or diagonal sums to 15 with all 3 cells filled.
 *
 * Session-state fix: `isRandom`, `Even`, `Odd`, and `CurrentSet` moved from
 * file-scope statics to Board / Player members — no stale state between sessions.
 *
 * Refactored from: numberd_TicTacToe.h (typo "numberd" fixed in filename).
 */

#ifndef GAMES_NUMERICAL_TICTACTOE_H
#define GAMES_NUMERICAL_TICTACTOE_H

#include "../core/BoardGame.h"
#include <vector>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

// ──────────────────────────────────────────────────────────────────────────────
// NumericalBoard<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class NumericalBoard : public Board<T>
{
    bool isRandom = false;

public:
    // Shared mutable number pools — owned by the board so they reset per game.
    std::vector<int> evenPool = {2, 4, 6, 8};
    std::vector<int> oddPool  = {1, 3, 5, 7, 9};

    NumericalBoard();
    ~NumericalBoard();

    bool update_board(int x, int y, T symbol) override;
    void display_board()                       override;
    bool is_win()                              override;
    bool is_draw()                             override;
    bool game_is_over()                        override;

    void setRandom(bool flag) { isRandom = flag; }
};

// ──────────────────────────────────────────────────────────────────────────────
// NumericalHumanPlayer<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class NumericalHumanPlayer : public Player<T>
{
    std::vector<int> *pool; ///< Points to the board's even or odd pool.
public:
    NumericalHumanPlayer(std::string name, T symbol, std::vector<int> *pool);
    void getmove(int &x, int &y) override;
};

// ──────────────────────────────────────────────────────────────────────────────
// NumericalRandomPlayer<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class NumericalRandomPlayer : public RandomPlayer<T>
{
    std::vector<int> *pool;
public:
    NumericalRandomPlayer(std::string name, T symbol, std::vector<int> *pool);
    void getmove(int &x, int &y) override;
};

// ──────────────────────────────────────────────────────────────────────────────
// Launcher declaration
// ──────────────────────────────────────────────────────────────────────────────

void launchNumericalTicTacToe();

// ──────────────────────────────────────────────────────────────────────────────
// Helper: prompt the human for a number from their available pool
// ──────────────────────────────────────────────────────────────────────────────

inline int pickFromPool(std::vector<int> &pool)
{
    std::cout << "Available numbers: ";
    for (int n : pool) std::cout << n << " ";
    std::cout << "\nYour number: ";
    int num;
    std::cin >> num;
    while (std::find(pool.begin(), pool.end(), num) == pool.end())
    {
        std::cout << "Invalid — choose from your pool: ";
        std::cin >> num;
    }
    pool.erase(std::find(pool.begin(), pool.end(), num));
    return num;
}

// ──────────────────────────────────────────────────────────────────────────────
// Template implementations
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
NumericalBoard<T>::NumericalBoard()
{
    this->rows    = 3;
    this->columns = 3;
    this->n_moves = 0;
    this->board   = new T *[this->rows];
    for (int i = 0; i < this->rows; ++i)
    {
        this->board[i] = new T[this->columns];
        for (int j = 0; j < this->columns; ++j)
            this->board[i][j] = T();
    }
}

template <typename T>
NumericalBoard<T>::~NumericalBoard()
{
    for (int i = 0; i < this->rows; ++i)
        delete[] this->board[i];
    delete[] this->board;
}

template <typename T>
bool NumericalBoard<T>::update_board(int x, int y, T symbol)
{
    if (this->board[x][y] != T())
    {
        if (!isRandom)
            std::cout << "Invalid move — cell is occupied.\n";
        return false;
    }
    // Remove the played number from the appropriate pool.
    auto &pool = (symbol % 2 == 0) ? evenPool : oddPool;
    auto it = std::find(pool.begin(), pool.end(), symbol);
    if (it != pool.end()) pool.erase(it);

    this->board[x][y] = symbol;
    this->n_moves++;
    isRandom = false;
    return true;
}

template <typename T>
void NumericalBoard<T>::display_board()
{
    std::cout << "\n===== Numerical Tic-Tac-Toe =====\n";
    for (int i = 0; i < this->rows; ++i)
    {
        std::cout << "   +---------+---------+---------+\n   |";
        for (int j = 0; j < this->columns; ++j)
        {
            if (this->board[i][j] != T())
                std::cout << std::setw(5) << this->board[i][j] << std::setw(5) << "|";
            else
                std::cout << "  (" << i << "," << j << ")  |";
        }
        std::cout << "\n";
    }
    std::cout << "   +---------+---------+---------+\n"
              << "==================================\n\n";
}

template <typename T>
bool NumericalBoard<T>::is_win()
{
    int diagSum = 0, antiSum = 0;
    for (int i = 0; i < this->rows; ++i)
    {
        int rowSum = 0, colSum = 0, rowFilled = 0, colFilled = 0;
        for (int j = 0; j < this->columns; ++j)
        {
            if (this->board[i][j] != T()) { rowSum += this->board[i][j]; ++rowFilled; }
            if (this->board[j][i] != T()) { colSum += this->board[j][i]; ++colFilled; }
        }
        if ((rowSum == 15 && rowFilled == 3) || (colSum == 15 && colFilled == 3))
            return true;

        if (this->board[i][i] != T())               diagSum += this->board[i][i];
        if (this->board[i][2 - i] != T())           antiSum += this->board[i][2 - i];
    }
    return (diagSum == 15 || antiSum == 15);
}

template <typename T>
bool NumericalBoard<T>::is_draw()
{
    return (this->n_moves == 9 && !is_win());
}

template <typename T>
bool NumericalBoard<T>::game_is_over()
{
    return is_win() || is_draw();
}

// ── NumericalHumanPlayer ──────────────────────────────────────────────────────

template <typename T>
NumericalHumanPlayer<T>::NumericalHumanPlayer(std::string name, T sym, std::vector<int> *p)
    : Player<T>(std::move(name), sym), pool(p) {}

template <typename T>
void NumericalHumanPlayer<T>::getmove(int &x, int &y)
{
    extern int getValidIndex(const std::string &, int, int);
    std::cout << "\n(" << this->name << ") Choose a cell:\n";
    x = getValidIndex("Row (0-2): ", 0, 2);
    y = getValidIndex("Col (0-2): ", 0, 2);
    this->symbol = static_cast<T>(pickFromPool(*pool));
}

// ── NumericalRandomPlayer ─────────────────────────────────────────────────────

template <typename T>
NumericalRandomPlayer<T>::NumericalRandomPlayer(std::string name, T sym, std::vector<int> *p)
    : RandomPlayer<T>(sym), pool(p)
{
    this->dimension = 3;
    this->name      = std::move(name);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

template <typename T>
void NumericalRandomPlayer<T>::getmove(int &x, int &y)
{
    x = std::rand() % this->dimension;
    y = std::rand() % this->dimension;
    if (!pool->empty())
        this->symbol = (*pool)[std::rand() % pool->size()];
}

#endif // GAMES_NUMERICAL_TICTACTOE_H
