/**
 * @file    games/MisereTicTacToe.h
 * @brief   Misère Tic-Tac-Toe — the player who completes three-in-a-row LOSES.
 *
 * Board: standard 3×3 grid.
 * Win condition (inverted): the player who forms three-in-a-row loses;
 *   the opponent is declared the winner.
 *
 * Session-state fix: `turn`, `lost`, `won`, `moves`, and `Misere_temp_moves`
 * promoted from file-scope statics to Board members.
 *
 * Refactored from: misere_3_x_3_XO.h
 */

#ifndef GAMES_MISERE_TICTACTOE_H
#define GAMES_MISERE_TICTACTOE_H

#include "../core/BoardGame.h"
#include <iostream>
#include <iomanip>
#include <cctype>
#include <cstdlib>
#include <ctime>

template <typename T>
class MisereBoard : public Board<T>
{
    bool currentTurn   = false; ///< false → X's turn, true → O's turn.
    int  loserIndex    = -1;    ///< -1 = no loser yet; 0 = X lost; 1 = O lost.
    bool gameWon       = false;
    bool movesAllowed  = true;
    int  tempMoves     = 0;

public:
    MisereBoard();

    bool update_board(int x, int y, T symbol) override;
    void display_board()                       override;
    bool is_win()                              override;
    bool is_draw()                             override;
    bool game_is_over()                        override;

    bool isMovesAllowed() const { return movesAllowed; }
    int  getTempMoves()   const { return tempMoves; }
};

template <typename T>
class MisereHumanPlayer : public Player<T>
{
    const MisereBoard<T> *boardRef;
public:
    MisereHumanPlayer(std::string name, T symbol, const MisereBoard<T> *b);
    void getmove(int &x, int &y) override;
};

template <typename T>
class MisereRandomPlayer : public RandomPlayer<T>
{
    const MisereBoard<T> *boardRef;
public:
    MisereRandomPlayer(T symbol, const MisereBoard<T> *b);
    void getmove(int &x, int &y) override;
};

void launchMisereTicTacToe();

// ──────────────────────────────────────────────────────────────────────────────
// Template implementations
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
MisereBoard<T>::MisereBoard()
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
}

template <typename T>
bool MisereBoard<T>::update_board(int x, int y, T mark)
{
    if (x == -1 && y == -1) return true;
    if (x < 0 || x >= this->rows || y < 0 || y >= this->columns) return false;
    if (this->board[x][y] != T() && mark != T()) return false;

    if (mark == T())
    {
        --this->n_moves; --tempMoves;
        this->board[x][y] = T();
    }
    else
    {
        ++this->n_moves; ++tempMoves;
        this->board[x][y] = static_cast<T>(std::toupper(static_cast<int>(mark)));
    }
    return true;
}

template <typename T>
void MisereBoard<T>::display_board()
{
    std::cout << "\n";
    int pad = (80 - (this->columns * 6 + 1)) / 2;
    for (int i = 0; i < this->rows; ++i)
    {
        std::cout << std::string(pad, ' ') << "|";
        for (int j = 0; j < this->columns; ++j)
            std::cout << (this->board[i][j] == T() ? "     |" : "  " + std::string(1, this->board[i][j]) + "  |");
        std::cout << "\n" << std::string(pad, ' ');
        for (int k = 0; k < this->columns; ++k) std::cout << "------";
        std::cout << "-\n";
    }
    std::cout << "~.~.~.~.~.~.~.~.~.~.~.~.~.~.\n";
}

template <typename T>
bool MisereBoard<T>::is_win()
{
    if (loserIndex != -1)
    {
        // A loser was already identified on the previous call.
        if (currentTurn != static_cast<bool>(loserIndex))
        {
            if (loserIndex == 1) std::cout << "X wins\n";
            if (loserIndex == 0) { return true; }  // O wins
            gameWon = true;
            return false;
        }
        return false;
    }

    // Check rows and columns
    for (int i = 0; i < this->rows; ++i)
    {
        if ((this->board[i][0] == this->board[i][1] && this->board[i][1] == this->board[i][2] && this->board[i][0] != T()) ||
            (this->board[0][i] == this->board[1][i] && this->board[1][i] == this->board[2][i] && this->board[0][i] != T()))
        {
            loserIndex = static_cast<int>(currentTurn);
            currentTurn = !currentTurn;
            movesAllowed = false;
            return false;
        }
    }
    // Check diagonals
    if ((this->board[0][0] == this->board[1][1] && this->board[1][1] == this->board[2][2] && this->board[0][0] != T()) ||
        (this->board[0][2] == this->board[1][1] && this->board[1][1] == this->board[2][0] && this->board[0][2] != T()))
    {
        loserIndex = static_cast<int>(currentTurn);
        currentTurn = !currentTurn;
        movesAllowed = false;
        return false;
    }

    currentTurn = !currentTurn;
    return false;
}

template <typename T>
bool MisereBoard<T>::is_draw()
{
    return (this->n_moves == 9 && !is_win());
}

template <typename T>
bool MisereBoard<T>::game_is_over()
{
    return (gameWon || is_draw());
}

template <typename T>
MisereHumanPlayer<T>::MisereHumanPlayer(std::string n, T sym, const MisereBoard<T> *b)
    : Player<T>(std::move(n), sym), boardRef(b) {}

template <typename T>
void MisereHumanPlayer<T>::getmove(int &x, int &y)
{
    if (boardRef->getTempMoves() == 9 || !boardRef->isMovesAllowed()) { x = y = -1; return; }
    std::cout << "\nEnter x y (0 to 2): ";
    std::cin >> x >> y;
}

template <typename T>
MisereRandomPlayer<T>::MisereRandomPlayer(T sym, const MisereBoard<T> *b)
    : RandomPlayer<T>(sym), boardRef(b)
{
    this->dimension = 3;
    this->name = "Random Computer";
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

template <typename T>
void MisereRandomPlayer<T>::getmove(int &x, int &y)
{
    if (boardRef->getTempMoves() == 9 || !boardRef->isMovesAllowed()) { x = y = -1; return; }
    x = std::rand() % this->dimension;
    y = std::rand() % this->dimension;
}

#endif // GAMES_MISERE_TICTACTOE_H
