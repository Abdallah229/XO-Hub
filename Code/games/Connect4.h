/**
 * @file    games/Connect4.h
 * @brief   Connect 4 board and player types.
 *
 * Board: 6 rows × 7 columns. Tokens fall to the lowest row in a column.
 * Win condition: four-in-a-row (horizontal, vertical, or either diagonal).
 *
 * Session-state fix: `isRandom` flag moved from file-scope static
 * to a Board member, preventing stale state between game sessions.
 *
 * Refactored from: connect4.h
 */

#ifndef GAMES_CONNECT4_H
#define GAMES_CONNECT4_H

#include "../core/BoardGame.h"
#include <iomanip>
#include <iostream>
#include <cstdlib>
#include <ctime>

// ──────────────────────────────────────────────────────────────────────────────
// Connect4Board<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class Connect4Board : public Board<T>
{
    bool isRandom = false; ///< Suppresses error messages during random play.

    bool dropToken(int column, T token);

public:
    Connect4Board();
    ~Connect4Board();

    bool update_board(int x, int y, T symbol) override;
    void display_board()                       override;
    bool is_win()                              override;
    bool is_draw()                             override;
    bool game_is_over()                        override;

    void setRandom(bool flag) { isRandom = flag; }
};

// ──────────────────────────────────────────────────────────────────────────────
// Connect4HumanPlayer<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class Connect4HumanPlayer : public Player<T>
{
public:
    Connect4HumanPlayer(std::string name, T symbol);
    void getmove(int &x, int &y) override;
};

// ──────────────────────────────────────────────────────────────────────────────
// Connect4RandomPlayer<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class Connect4RandomPlayer : public RandomPlayer<T>
{
public:
    Connect4RandomPlayer(std::string name, T symbol);
    void getmove(int &x, int &y) override;
};

// ──────────────────────────────────────────────────────────────────────────────
// Launcher declaration
// ──────────────────────────────────────────────────────────────────────────────

void launchConnect4();

// ──────────────────────────────────────────────────────────────────────────────
// Template implementations
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
Connect4Board<T>::Connect4Board()
{
    this->rows    = 6;
    this->columns = 7;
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
Connect4Board<T>::~Connect4Board()
{
    for (int i = 0; i < this->rows; ++i)
        delete[] this->board[i];
    delete[] this->board;
}

template <typename T>
bool Connect4Board<T>::dropToken(int column, T token)
{
    if (this->board[0][column] != T())
    {
        if (!isRandom)
            std::cout << "Invalid Move — column is full.\n";
        return false;
    }
    for (int i = this->rows - 1; i >= 0; --i)
    {
        if (this->board[i][column] == T())
        {
            this->board[i][column] = token;
            this->n_moves++;
            return true;
        }
    }
    return false;
}

template <typename T>
bool Connect4Board<T>::update_board(int x, int y, T symbol)
{
    (void)x;           // Connect 4 ignores the row — gravity determines it.
    isRandom = false;
    return dropToken(y - 1, symbol); // Convert 1-based column to 0-based.
}

template <typename T>
void Connect4Board<T>::display_board()
{
    std::cout << "\n==================== Connect 4 Board ====================\n";
    for (int i = 0; i < this->rows; ++i)
    {
        std::cout << "   +------+------+------+------+------+------+------+\n";
        std::cout << std::setw(2) << i + 1 << " |";
        for (int j = 0; j < this->columns; ++j)
        {
            if (this->board[i][j] != T())
                std::cout << std::setw(4) << this->board[i][j] << std::setw(3) << "|";
            else
                std::cout << std::setw(7) << "|";
        }
        std::cout << "\n";
    }
    std::cout << "   +------+------+------+------+------+------+------+\n";
    std::cout << "      1      2      3      4      5      6      7\n"
              << "=========================================================\n\n";
}

template <typename T>
bool Connect4Board<T>::is_win()
{
    // Horizontal
    for (int i = 0; i < this->rows; ++i)
        for (int j = 0; j <= this->columns - 4; ++j)
            if (this->board[i][j] != T() &&
                this->board[i][j] == this->board[i][j+1] &&
                this->board[i][j+1] == this->board[i][j+2] &&
                this->board[i][j+2] == this->board[i][j+3])
                return true;

    // Vertical
    for (int i = 0; i <= this->rows - 4; ++i)
        for (int j = 0; j < this->columns; ++j)
            if (this->board[i][j] != T() &&
                this->board[i][j] == this->board[i+1][j] &&
                this->board[i+1][j] == this->board[i+2][j] &&
                this->board[i+2][j] == this->board[i+3][j])
                return true;

    // Diagonal (↘)
    for (int i = 0; i <= this->rows - 4; ++i)
        for (int j = 0; j <= this->columns - 4; ++j)
            if (this->board[i][j] != T() &&
                this->board[i][j] == this->board[i+1][j+1] &&
                this->board[i+1][j+1] == this->board[i+2][j+2] &&
                this->board[i+2][j+2] == this->board[i+3][j+3])
                return true;

    // Anti-diagonal (↙)
    for (int i = 0; i <= this->rows - 4; ++i)
        for (int j = 3; j < this->columns; ++j)
            if (this->board[i][j] != T() &&
                this->board[i][j] == this->board[i+1][j-1] &&
                this->board[i+1][j-1] == this->board[i+2][j-2] &&
                this->board[i+2][j-2] == this->board[i+3][j-3])
                return true;

    return false;
}

template <typename T>
bool Connect4Board<T>::is_draw()
{
    return (this->n_moves == 42 && !is_win());
}

template <typename T>
bool Connect4Board<T>::game_is_over()
{
    return is_win() || is_draw();
}

template <typename T>
Connect4HumanPlayer<T>::Connect4HumanPlayer(std::string name, T symbol)
    : Player<T>(std::move(name), symbol) {}

template <typename T>
void Connect4HumanPlayer<T>::getmove(int &x, int &y)
{
    // Import InputUtils locally to avoid header-level dependency.
    extern int getValidIndex(const std::string &, int, int);
    y = getValidIndex("Column (1-7): ", 1, 7);
    x = 0; // Row is determined by gravity inside dropToken.
}

template <typename T>
Connect4RandomPlayer<T>::Connect4RandomPlayer(std::string name, T symbol)
    : RandomPlayer<T>(symbol)
{
    this->dimension = 7;
    this->name      = std::move(name);
    this->symbol    = symbol;
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

template <typename T>
void Connect4RandomPlayer<T>::getmove(int &x, int &y)
{
    y = std::rand() % this->dimension + 1;
    x = 0;
}

#endif // GAMES_CONNECT4_H
