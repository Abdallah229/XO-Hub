/**
 * @file    games/UltimateTicTacToe.h
 * @brief   Ultimate Tic-Tac-Toe — a 3×3 grid of 3×3 Tic-Tac-Toe boards.
 *
 * Board: 9×9 grid representing 9 sub-boards.
 * Win condition: win three sub-boards in a row.
 *
 * Session-state fix: `moveCheck` promoted from file-scope static vector
 * to a Board member.
 *
 * Refactored from: ultimate_XO.h
 */

#ifndef GAMES_ULTIMATE_TICTACTOE_H
#define GAMES_ULTIMATE_TICTACTOE_H

#include "../core/BoardGame.h"
#include <map>
#include <vector>
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

// ──────────────────────────────────────────────────────────────────────────────
// UltimateBoard<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class UltimateBoard : public Board<T>
{
public:
    std::map<int, char> mapBoard;
    std::vector<bool>   moveCheck; ///< Replaces the static vector

    UltimateBoard();
    ~UltimateBoard();

    bool update_board(int x, int y, T symbol) override;
    void display_board()                       override;
    void singleWin(int x, int y);
    void countSections(int x, int y, int section);
    bool is_win()                              override;
    bool is_draw()                             override;
    bool game_is_over()                        override;
};

// ──────────────────────────────────────────────────────────────────────────────
// UltimateHumanPlayer<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class UltimateHumanPlayer : public Player<T>
{
    const UltimateBoard<T> *boardRef;
public:
    UltimateHumanPlayer(std::string name, T symbol, const UltimateBoard<T> *b);
    void getmove(int &x, int &y) override;
};

// ──────────────────────────────────────────────────────────────────────────────
// UltimateRandomPlayer<T>
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class UltimateRandomPlayer : public RandomPlayer<T>
{
    const UltimateBoard<T> *boardRef;
public:
    UltimateRandomPlayer(T symbol, const UltimateBoard<T> *b);
    void getmove(int &x, int &y) override;
};

// ──────────────────────────────────────────────────────────────────────────────
// Launcher declaration
// ──────────────────────────────────────────────────────────────────────────────

void launchUltimateTicTacToe();

// ──────────────────────────────────────────────────────────────────────────────
// Template implementations
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
UltimateBoard<T>::UltimateBoard()
{
    this->rows = this->columns = 9;
    this->n_moves = 0;
    this->board = new T *[this->rows];
    for (int i = 0; i < this->rows; ++i)
    {
        this->board[i] = new T[this->columns];
        for (int j = 0; j < this->columns; ++j)
            this->board[i][j] = 0;
    }

    moveCheck.assign(9, false);
    for (int i = 0; i < 9; ++i) mapBoard[i] = '0';
}

template <typename T>
UltimateBoard<T>::~UltimateBoard()
{
    for (int i = 0; i < this->rows; ++i) delete[] this->board[i];
    delete[] this->board;
}

template <typename T>
bool UltimateBoard<T>::update_board(int x, int y, T symbol)
{
    if (x == -1 && y == -1) return true;
    if (x >= 0 && x < this->rows && y >= 0 && y < this->columns && this->board[x][y] == 0)
    {
        if (symbol == 0) { --this->n_moves; this->board[x][y] = 0; }
        else             { ++this->n_moves; this->board[x][y] = symbol; }
        singleWin(x, y);
        return true;
    }
    return false;
}

template <typename T>
void UltimateBoard<T>::display_board()
{
    std::cout << "\n";
    int pad = (80 - (this->columns * 6 + 1 + (this->columns / 3) * 2)) / 2;
    for (int i = 0; i < this->rows; ++i)
    {
        if (i % 3 == 0 && i != 0)
        {
            std::cout << std::string(pad, ' ');
            for (int k = 0; k < this->columns; ++k)
            {
                std::cout << "------";
                if ((k + 1) % 3 == 0 && k + 1 != this->columns) std::cout << "--";
            }
            std::cout << "=\n";
        }
        std::cout << std::string(pad, ' ') << "|";
        for (int j = 0; j < this->columns; ++j)
        {
            if (this->board[i][j] == 0) std::cout << "     |";
            else                        std::cout << "  " << this->board[i][j] << "  |";
            if ((j + 1) % 3 == 0 && j + 1 != this->columns) std::cout << "|";
        }
        std::cout << "\n" << std::string(pad, ' ');
        for (int k = 0; k < this->columns; ++k)
        {
            std::cout << "------";
            if ((k + 1) % 3 == 0 && k + 1 != this->columns) std::cout << "--";
        }
        std::cout << "-\n";
    }
    std::cout << "\n~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.~.\n";
}

template <typename T>
void UltimateBoard<T>::countSections(int x, int y, int section)
{
    if (mapBoard[section] != '0') return;
    for (int i = y; i < y + 3; ++i)
        for (int j = x; j < x + 3; ++j)
        {
            if (i > y && j > x) continue;
            // Horizontal
            if (this->board[i][x] == this->board[i][x+1] && this->board[i][x] == this->board[i][x+2] && this->board[i][x] != '\0')
            { mapBoard[section] = this->board[i][x]; moveCheck[section] = true; return; }
            // Vertical
            if (this->board[y][j] == this->board[y+1][j] && this->board[y][j] == this->board[y+2][j] && this->board[y][j] != '\0')
            { mapBoard[section] = this->board[y][j]; moveCheck[section] = true; return; }
            // Diagonals
            if (this->board[y][x] == this->board[y+1][x+1] && this->board[y][x] == this->board[y+2][x+2] && this->board[y][x] != '\0')
            { mapBoard[section] = this->board[y][x]; moveCheck[section] = true; return; }
            if (this->board[y+2][x] == this->board[y+1][x+1] && this->board[y+2][x] == this->board[y][x+2] && this->board[y+2][x] != '\0')
            { mapBoard[section] = this->board[y+2][x]; moveCheck[section] = true; return; }
        }
}

template <typename T>
void UltimateBoard<T>::singleWin(int x, int y)
{
    if (y < 3 && x < 3) countSections(0, 0, 0);
    if (y >= 3 && y < 6 && x < 3) countSections(0, 3, 1); // Note the inverted x/y logic from original
    if (y >= 6 && x < 3) countSections(0, 6, 2);
    if (y < 3 && x >= 3 && x < 6) countSections(3, 0, 3);
    if (y >= 3 && y < 6 && x >= 3 && x < 6) countSections(3, 3, 4);
    if (y >= 6 && x >= 3 && x < 6) countSections(3, 6, 5);
    if (y < 3 && x >= 6) countSections(6, 0, 6);
    if (y >= 3 && y < 6 && x >= 6) countSections(6, 3, 7);
    if (y >= 6 && x >= 6) countSections(6, 6, 8);
}

template <typename T>
bool UltimateBoard<T>::is_win()
{
    for (int i = 0; i < 9; i += 3)
        if (mapBoard[i] == mapBoard[i+1] && mapBoard[i] == mapBoard[i+2] && mapBoard[i] != '0') return true;
    for (int i = 0; i < 3; ++i)
        if (mapBoard[i] == mapBoard[i+3] && mapBoard[i] == mapBoard[i+6] && mapBoard[i] != '0') return true;
    if (mapBoard[0] == mapBoard[4] && mapBoard[0] == mapBoard[8] && mapBoard[0] != '0') return true;
    if (mapBoard[6] == mapBoard[4] && mapBoard[6] == mapBoard[2] && mapBoard[6] != '0') return true;
    return false;
}

template <typename T>
bool UltimateBoard<T>::is_draw() { return (this->n_moves == 81 && !is_win()); }

template <typename T>
bool UltimateBoard<T>::game_is_over() { return is_win() || is_draw(); }

template <typename T>
UltimateHumanPlayer<T>::UltimateHumanPlayer(std::string name, T symbol, const UltimateBoard<T> *b)
    : Player<T>(std::move(name), symbol), boardRef(b) {}

template <typename T>
void UltimateHumanPlayer<T>::getmove(int &x, int &y)
{
    while (true)
    {
        std::cout << "\nEnter x and y (0 to 8): ";
        std::cin >> x >> y;
        if (x >= 0 && x < 9 && y >= 0 && y < 9)
        {
            int section = (x / 3) * 3 + (y / 3);
            if (boardRef->moveCheck[section])
                std::cout << "Cannot play here — this section is already won.\n";
            else
                break;
        }
    }
}

template <typename T>
UltimateRandomPlayer<T>::UltimateRandomPlayer(T symbol, const UltimateBoard<T> *b)
    : RandomPlayer<T>(symbol), boardRef(b)
{
    this->dimension = 9;
    this->name = "Random Computer";
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

template <typename T>
void UltimateRandomPlayer<T>::getmove(int &x, int &y)
{
    while (true)
    {
        x = std::rand() % this->dimension;
        y = std::rand() % this->dimension;
        int section = (x / 3) * 3 + (y / 3);
        if (!boardRef->moveCheck[section]) break;
    }
}

#endif // GAMES_ULTIMATE_TICTACTOE_H
