/**
 * @file    games/PyramidTicTacToe.h
 * @brief   Pyramid-shaped Tic-Tac-Toe board and player types.
 *
 * Board layout — a 3-row × 5-column grid with only 9 valid cells:
 *   Row 0: cell 2     (1 cell  — top)
 *   Row 1: cells 1,2,3 (3 cells — middle)
 *   Row 2: cells 0..4  (5 cells — base)
 *
 * Win condition: three-in-a-row (vertical, horizontal, or diagonal).
 *
 * Session-state fix: `isRandom` flag moved from file-scope static to
 * a Board member variable, preventing stale state between game sessions.
 *
 * Refactored from: pyramic_TicTacToe.h (typo fixed in filename and classes).
 */

#ifndef GAMES_PYRAMID_TICTACTOE_H
#define GAMES_PYRAMID_TICTACTOE_H

#include "../core/BoardGame.h"
#include <map>
#include <utility>
#include <cstdlib>
#include <ctime>
#include <iostream>

// ──────────────────────────────────────────────────────────────────────────────
// PyramidBoard<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class PyramidBoard : public Board<T>
{
    bool isRandom = false; ///< Suppresses error messages for random players.
public:
    PyramidBoard();
    ~PyramidBoard();

    bool update_board(int x, int y, T symbol) override;
    void display_board()                       override;
    bool is_win()                              override;
    bool is_draw()                             override;
    bool game_is_over()                        override;

    void setRandom(bool flag) { isRandom = flag; }
};

// ──────────────────────────────────────────────────────────────────────────────
// PyramidHumanPlayer<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class PyramidHumanPlayer : public Player<T>
{
public:
    PyramidHumanPlayer(std::string name, T symbol);
    void getmove(int &x, int &y) override;
};

// ──────────────────────────────────────────────────────────────────────────────
// PyramidRandomPlayer<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class PyramidRandomPlayer : public RandomPlayer<T>
{
public:
    PyramidRandomPlayer(std::string name, T symbol);
    void getmove(int &x, int &y) override;
};

// ──────────────────────────────────────────────────────────────────────────────
// Non-template launcher declarations (implementations in .cpp)
// ──────────────────────────────────────────────────────────────────────────────

void launchPyramidTicTacToe();

// ──────────────────────────────────────────────────────────────────────────────
// Helper: map cell number (1-9) → (row, col) on the 3×5 grid
// ──────────────────────────────────────────────────────────────────────────────

inline std::pair<int, int> pyramidCellToIndex(int n)
{
    std::map<int, std::pair<int, int>> index;
    int cell = 1;
    index[cell++] = {0, 2};
    for (int i = 1; i <= 3; ++i) index[cell++] = {1, i};
    for (int i = 0; i <= 4; ++i) index[cell++] = {2, i};
    return index[n];
}

// ──────────────────────────────────────────────────────────────────────────────
// Template implementations
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
PyramidBoard<T>::PyramidBoard()
{
    this->rows    = 3;
    this->columns = 5;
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
PyramidBoard<T>::~PyramidBoard()
{
    for (int i = 0; i < this->rows; ++i)
        delete[] this->board[i];
    delete[] this->board;
}

template <typename T>
bool PyramidBoard<T>::update_board(int x, int y, T symbol)
{
    bool outOfBounds = (x < 0 || x >= this->rows || y < 0 || y >= this->columns);
    bool invalidCell = (x == 0 && (y != 2)) ||
                       (x == 1 && (y == 0 || y == 4));
    bool occupied    = !outOfBounds && !invalidCell && (this->board[x][y] != T());

    if (outOfBounds || invalidCell || occupied)
    {
        if (!isRandom)
            std::cout << "Invalid input — enter a numbered cell.\n";
        return false;
    }

    this->board[x][y] = symbol;
    this->n_moves++;
    return true;
}

template <typename T>
void PyramidBoard<T>::display_board()
{
    int cell = 1;
    int l = 2, r = 2;
    std::cout << "\n\n";
    for (int i = 0; i < this->rows; ++i)
    {
        if (i == 0) std::cout << "         ";
        if (i == 1) std::cout << "     ";
        for (int j = l; j <= r; ++j)
        {
            if (this->board[i][j] == T())
                std::cout << "  " << cell << "  ";
            else
                std::cout << "  " << this->board[i][j] << "  ";
            ++cell;
        }
        --l; ++r;
        std::cout << "\n\n";
    }
}

template <typename T>
bool PyramidBoard<T>::is_win()
{
    // Vertical centre column
    if (this->board[0][2] != T() &&
        this->board[0][2] == this->board[1][2] &&
        this->board[1][2] == this->board[2][2])
        return true;

    // Diagonals from top
    if (this->board[0][2] != T() &&
        ((this->board[0][2] == this->board[1][1] && this->board[1][1] == this->board[2][0]) ||
         (this->board[0][2] == this->board[1][3] && this->board[1][3] == this->board[2][4])))
        return true;

    // Horizontal three-in-a-row on rows 1 and 2
    for (int i = 1; i < 3; ++i)
    {
        for (int j = 0; j < this->columns - 2; ++j)
        {
            if (this->board[i][j] != T() &&
                this->board[i][j] == this->board[i][j + 1] &&
                this->board[i][j + 1] == this->board[i][j + 2])
                return true;
        }
    }
    return false;
}

template <typename T>
bool PyramidBoard<T>::is_draw()
{
    return (this->n_moves == 9 && !is_win());
}

template <typename T>
bool PyramidBoard<T>::game_is_over()
{
    return is_win() || is_draw();
}

template <typename T>
PyramidHumanPlayer<T>::PyramidHumanPlayer(std::string name, T symbol)
    : Player<T>(std::move(name), symbol) {}

template <typename T>
void PyramidHumanPlayer<T>::getmove(int &x, int &y)
{
    int n;
    std::cout << "\n" << this->name << " — enter cell number (1-9): ";
    std::cin >> n;
    auto [row, col] = pyramidCellToIndex(n);
    x = row; y = col;
}

template <typename T>
PyramidRandomPlayer<T>::PyramidRandomPlayer(std::string name, T symbol)
    : RandomPlayer<T>(symbol)
{
    this->dimension = 9;
    this->name      = std::move(name);
    this->symbol    = symbol;
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

template <typename T>
void PyramidRandomPlayer<T>::getmove(int &x, int &y)
{
    int n = (std::rand() % this->dimension) + 1;
    auto [row, col] = pyramidCellToIndex(n);
    x = row; y = col;
}

#endif // GAMES_PYRAMID_TICTACTOE_H
