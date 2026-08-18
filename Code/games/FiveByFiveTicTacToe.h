/**
 * @file    games/FiveByFiveTicTacToe.h
 * @brief   5×5 Tic-Tac-Toe — score-based win condition.
 *
 * Board: 5×5 grid (24 playable turns — one cell always stays empty).
 * Win condition: after all moves, the player with more three-in-a-row
 *               sequences wins.
 *
 * Session-state fix: `c` (turn counter), `draw`, and `temp_moves` promoted
 * from file-scope statics to Board members.
 *
 * Refactored from: 5_x_5_XO.h
 */

#ifndef GAMES_FIVE_BY_FIVE_TICTACTOE_H
#define GAMES_FIVE_BY_FIVE_TICTACTOE_H

#include "../core/BoardGame.h"
#include <map>
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

template <typename T>
class FiveByFiveBoard : public Board<T>
{
    int  turnCounter = 0;   ///< Tracks whose turn it is for final scoring.
    bool isDraw      = false;
    int  tempMoves   = 0;

    std::map<char, int> winCount;

public:
    FiveByFiveBoard();

    bool update_board(int x, int y, T symbol) override;
    void display_board()                       override;
    int  countSequences();
    bool is_win()                              override;
    bool is_draw()                             override;
    bool game_is_over()                        override;

    int getTempMoves() const { return tempMoves; }
};

template <typename T>
class FiveByFiveHumanPlayer : public Player<T>
{
    const FiveByFiveBoard<T> *boardRef;
public:
    FiveByFiveHumanPlayer(std::string name, T symbol, const FiveByFiveBoard<T> *b);
    void getmove(int &x, int &y) override;
};

template <typename T>
class FiveByFiveRandomPlayer : public RandomPlayer<T>
{
public:
    explicit FiveByFiveRandomPlayer(T symbol);
    void getmove(int &x, int &y) override;
};

void launchFiveByFiveTicTacToe();

// ──────────────────────────────────────────────────────────────────────────────
// Template implementations
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
FiveByFiveBoard<T>::FiveByFiveBoard()
{
    this->n_moves = 0;
    this->rows = this->columns = 5;
    this->board = new T *[this->rows];
    for (int i = 0; i < this->rows; ++i)
    {
        this->board[i] = new T[this->columns];
        for (int j = 0; j < this->columns; ++j)
            this->board[i][j] = T();
    }
}

template <typename T>
bool FiveByFiveBoard<T>::update_board(int x, int y, T symbol)
{
    if (x == -1 && y == -1) return true; // Sentinel: last-move dummy call.
    if (x < 0 || x >= this->rows || y < 0 || y >= this->columns || this->board[x][y] != T())
        return false;

    if (symbol == T())
    {
        --this->n_moves; --tempMoves;
        this->board[x][y] = T();
    }
    else
    {
        ++this->n_moves; ++tempMoves;
        this->board[x][y] = symbol;
    }
    return true;
}

template <typename T>
void FiveByFiveBoard<T>::display_board()
{
    std::cout << "\n";
    int width = 80, boardWidth = this->columns * 6 + 1;
    int pad = (width - boardWidth) / 2;
    for (int i = 0; i < this->rows; ++i)
    {
        std::cout << std::string(pad, ' ') << "|";
        for (int j = 0; j < this->columns; ++j)
            std::cout << (this->board[i][j] == T() ? "     |" : "  " + std::string(1, this->board[i][j]) + "  |");
        std::cout << "\n" << std::string(pad, ' ');
        for (int k = 0; k < this->columns; ++k) std::cout << "------";
        std::cout << "-\n";
    }
    std::cout << "~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.\n";
}

template <typename T>
int FiveByFiveBoard<T>::countSequences()
{
    winCount['X'] = 0; winCount['O'] = 0;
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
        {
            if (j <= 2 && this->board[i][j] != T() &&
                this->board[i][j] == this->board[i][j+1] && this->board[i][j] == this->board[i][j+2])
                winCount[this->board[i][j]]++;
            if (i <= 2 && this->board[i][j] != T() &&
                this->board[i][j] == this->board[i+1][j] && this->board[i][j] == this->board[i+2][j])
                winCount[this->board[i][j]]++;
            if (i <= 2 && j <= 2 && this->board[i][j] != T() &&
                this->board[i][j] == this->board[i+1][j+1] && this->board[i][j] == this->board[i+2][j+2])
                winCount[this->board[i][j]]++;
            if (i <= 2 && j >= 2 && this->board[i][j] != T() &&
                this->board[i][j] == this->board[i+1][j-1] && this->board[i][j] == this->board[i+2][j-2])
                winCount[this->board[i][j]]++;
        }
    return winCount['O'] - winCount['X']; // >0 means O leads; <0 means X leads.
}

template <typename T>
bool FiveByFiveBoard<T>::is_win()
{
    if (this->n_moves == 24)
    {
        int delta = countSequences();
        if (delta == 0) { isDraw = true; return false; }

        // Even turnCounter → it's O's turn; Odd → X's turn.
        if (turnCounter % 2 == 0)   // O's final move
        {
            ++turnCounter;
            return (delta > 0); // O wins if O has more sequences.
        }
        else                        // X's final move
        {
            ++turnCounter;
            if (delta < 0) { std::cout << "X wins\n"; return true; }
            return false;
        }
    }
    ++turnCounter;
    return false;
}

template <typename T>
bool FiveByFiveBoard<T>::is_draw() { return isDraw; }

template <typename T>
bool FiveByFiveBoard<T>::game_is_over() { return is_win() || is_draw(); }

// Players
template <typename T>
FiveByFiveHumanPlayer<T>::FiveByFiveHumanPlayer(std::string n, T sym, const FiveByFiveBoard<T> *b)
    : Player<T>(std::move(n), sym), boardRef(b) {}

template <typename T>
void FiveByFiveHumanPlayer<T>::getmove(int &x, int &y)
{
    if (boardRef->getTempMoves() == 24) { x = y = -1; return; }
    std::cout << "\nEnter x and y (0 to 4): ";
    std::cin >> x >> y;
}

template <typename T>
FiveByFiveRandomPlayer<T>::FiveByFiveRandomPlayer(T sym) : RandomPlayer<T>(sym)
{
    this->dimension = 5;
    this->name = "Random Computer";
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

template <typename T>
void FiveByFiveRandomPlayer<T>::getmove(int &x, int &y)
{
    x = std::rand() % this->dimension;
    y = std::rand() % this->dimension;
}

#endif // GAMES_FIVE_BY_FIVE_TICTACTOE_H
