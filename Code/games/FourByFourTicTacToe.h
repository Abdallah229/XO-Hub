/**
 * @file    games/FourByFourTicTacToe.h
 * @brief   4×4 Sliding Tic-Tac-Toe — tokens are moved to adjacent empty cells.
 *
 * Board: 4×4 grid. Each player starts with 4 tokens pre-placed:
 *   O at (0,0), (0,2), (3,1), (3,3)
 *   X at (0,1), (0,3), (3,0), (3,2)
 * On each turn a player selects one of their tokens, then an adjacent empty cell.
 * Win condition: three-in-a-row (horizontal, vertical, or diagonal).
 *
 * Session-state fix: `selected`, `FX`, `FY`, and `FourByFour_IsRandom`
 * promoted from file-scope statics to Board members.
 *
 * Refactored from: 4_x_4_XO.h
 */

#ifndef GAMES_FOUR_BY_FOUR_TICTACTOE_H
#define GAMES_FOUR_BY_FOUR_TICTACTOE_H

#include "../core/BoardGame.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cmath>

template <typename T>
class FourByFourBoard : public Board<T>
{
    int  selectPhase = 0; ///< 0 = "choose a token to move", 1 = "choose destination".
    int  fromX = 0, fromY = 0;
    bool isRandom = false;

    bool hasAdjacentEmpty(int x, int y) const;

public:
    FourByFourBoard();
    ~FourByFourBoard();

    bool update_board(int x, int y, T symbol) override;
    void display_board()                       override;
    bool is_win()                              override;
    bool is_draw()                             override;
    bool game_is_over()                        override;

    int  getSelectPhase() const { return selectPhase; }
    void setRandom(bool flag)   { isRandom = flag; }
};

template <typename T>
class FourByFourHumanPlayer : public Player<T>
{
    const FourByFourBoard<T> *boardRef;
public:
    FourByFourHumanPlayer(std::string name, T symbol, const FourByFourBoard<T> *b);
    void getmove(int &x, int &y) override;
};

template <typename T>
class FourByFourRandomPlayer : public RandomPlayer<T>
{
public:
    FourByFourRandomPlayer(std::string name, T symbol);
    void getmove(int &x, int &y) override;
};

void launchFourByFourTicTacToe();

// ──────────────────────────────────────────────────────────────────────────────
// Template implementations
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
FourByFourBoard<T>::FourByFourBoard()
{
    this->rows = this->columns = 4;
    this->n_moves = 0;
    this->board = new T *[this->rows];
    for (int i = 0; i < this->rows; ++i)
    {
        this->board[i] = new T[this->columns];
        for (int j = 0; j < this->columns; ++j)
            this->board[i][j] = T();
    }
    // Pre-place tokens: alternating O,X,O,X in row 0 and row 3 (shifted).
    for (int j = 0; j < 4; ++j)
    {
        if (j % 2 == 0) { this->board[0][j] = 'O'; this->board[3][j + 1] = 'O'; }
        else            { this->board[0][j] = 'X'; this->board[3][j - 1] = 'X'; }
    }
}

template <typename T>
FourByFourBoard<T>::~FourByFourBoard()
{
    for (int i = 0; i < this->rows; ++i) delete[] this->board[i];
    delete[] this->board;
}

template <typename T>
bool FourByFourBoard<T>::hasAdjacentEmpty(int x, int y) const
{
    return (x > 0 && this->board[x-1][y] == T()) ||
           (x < 3 && this->board[x+1][y] == T()) ||
           (y > 0 && this->board[x][y-1] == T()) ||
           (y < 3 && this->board[x][y+1] == T());
}

template <typename T>
bool FourByFourBoard<T>::update_board(int x, int y, T symbol)
{
    // Phase 0: select a token to move.
    if (selectPhase == 0 && this->board[x][y] == symbol)
    {
        fromX = x; fromY = y;
        if (hasAdjacentEmpty(x, y))
        {
            selectPhase = 1;
            std::cout << "Token selected at (" << fromX << "," << fromY
                      << "). Choose an adjacent empty cell.\n";
        }
        else if (!isRandom)
            std::cout << "Token at (" << x << "," << y << ") has no adjacent empty cell.\n";
        return false;
    }

    // Phase 1: move the selected token.
    if (selectPhase == 1 && this->board[x][y] == T())
    {
        if (std::abs(fromX - x) + std::abs(fromY - y) == 1)
        {
            this->board[x][y]       = this->board[fromX][fromY];
            this->board[fromX][fromY] = T();
            selectPhase = 0;
            ++this->n_moves;
            std::cout << "Moved to (" << x << "," << y << ").\n";
            isRandom = false;
            return true;
        }
        if (!isRandom) std::cout << "Invalid move — choose an adjacent cell.\n";
        return false;
    }

    if (!isRandom) std::cout << "Invalid selection — choose your token (" << symbol << ").\n";
    return false;
}

template <typename T>
void FourByFourBoard<T>::display_board()
{
    std::cout << "\n========== 4×4 Tic-Tac-Toe ==========\n";
    for (int i = 0; i < this->rows; ++i)
    {
        std::cout << "   +------------+------------+------------+------------+\n   |";
        for (int j = 0; j < this->columns; ++j)
        {
            if (this->board[i][j] == T())
                std::cout << std::setw(4) << " (" << i << "," << j << ") " << std::setw(3) << "|";
            else
                std::cout << std::setw(7) << this->board[i][j] << std::setw(6) << "|";
        }
        std::cout << "\n";
    }
    std::cout << "   +------------+------------+------------+------------+\n"
              << "=======================================\n\n";
}

template <typename T>
bool FourByFourBoard<T>::is_win()
{
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 2; ++j)
        {
            if (this->board[j][i] != T() && this->board[j][i] == this->board[j+1][i] && this->board[j][i] == this->board[j+2][i]) return true;
            if (this->board[i][j] != T() && this->board[i][j] == this->board[i][j+1] && this->board[i][j] == this->board[i][j+2]) return true;
        }
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
        {
            if (this->board[i][j] != T() && this->board[i][j] == this->board[i+1][j+1] && this->board[i][j] == this->board[i+2][j+2]) return true;
            if (this->board[i][j+2] != T() && this->board[i][j+2] == this->board[i+1][j+1] && this->board[i][j+2] == this->board[i+2][j]) return true;
        }
    return false;
}

template <typename T>
bool FourByFourBoard<T>::is_draw()
{
    for (int x = 0; x < 4; ++x)
        for (int y = 0; y < 4; ++y)
            if ((this->board[x][y] == 'X' || this->board[x][y] == 'O') && hasAdjacentEmpty(x, y))
                return false;
    return true;
}

template <typename T>
bool FourByFourBoard<T>::game_is_over()
{
    return is_win() || is_draw();
}

template <typename T>
FourByFourHumanPlayer<T>::FourByFourHumanPlayer(std::string n, T sym, const FourByFourBoard<T> *b)
    : Player<T>(std::move(n), sym), boardRef(b) {}

template <typename T>
void FourByFourHumanPlayer<T>::getmove(int &x, int &y)
{
    extern int getValidIndex(const std::string &, int, int);
    std::string msg = (boardRef->getSelectPhase() == 0)
        ? ") Select token to move from — row: "
        : ") Select adjacent empty cell — row: ";
    std::cout << "(" << this->name << msg;
    x = getValidIndex("Row (0-3): ", 0, 3);
    y = getValidIndex("Col (0-3): ", 0, 3);
}

template <typename T>
FourByFourRandomPlayer<T>::FourByFourRandomPlayer(std::string name, T symbol)
    : RandomPlayer<T>(symbol)
{
    this->dimension = 4;
    this->name = std::move(name);
    this->symbol = symbol;
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

template <typename T>
void FourByFourRandomPlayer<T>::getmove(int &x, int &y)
{
    x = std::rand() % this->dimension;
    y = std::rand() % this->dimension;
}

#endif // GAMES_FOUR_BY_FOUR_TICTACTOE_H
