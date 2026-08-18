/**
 * @file    core/BoardGame.h
 * @brief   Abstract base templates for the XO-Hub board game framework.
 *
 * Defines the three foundational templates that every game must implement:
 *   - Board<T>        : the game grid (pure abstract)
 *   - Player<T>       : a participant who can produce moves (pure abstract)
 *   - RandomPlayer<T> : a Player that generates random moves (partially abstract)
 *
 * All template implementations live here (required by C++ ODR for templates).
 * Non-template free-function implementations are in BoardGame.cpp.
 *
 * Refactored from: BoardGame_Classes.h
 * Key changes:
 *   - Removed inline GameManager implementation (moved to GameManager.h)
 *   - Removed duplicate `using namespace std;` declarations
 *   - Kept all template member implementations in-header (C++ rule)
 */

#ifndef CORE_BOARDGAME_H
#define CORE_BOARDGAME_H

#include <string>
#include <iostream>

// ──────────────────────────────────────────────────────────────────────────────
// Board<T> — Abstract game grid
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class Board
{
protected:
    int rows, columns;
    T **board;
    int n_moves = 0;

public:
    /// Place symbol at (x, y). Returns true if the move is valid.
    virtual bool update_board(int x, int y, T symbol) = 0;

    /// Render the board to stdout.
    virtual void display_board() = 0;

    /// Returns true if the most-recent move produced a winner.
    virtual bool is_win() = 0;

    /// Returns true if the game is a draw (no winner, no moves left).
    virtual bool is_draw() = 0;

    /// Returns true when the game has ended (win or draw).
    virtual bool game_is_over() = 0;

    virtual ~Board() = default;
};

// ──────────────────────────────────────────────────────────────────────────────
// Player<T> — Abstract participant
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class Player
{
protected:
    std::string name;
    T symbol;
    Board<T> *boardPtr = nullptr;

public:
    /// Named human player.
    Player(std::string n, T symbol);

    /// Anonymous computer player — name defaults to "Computer".
    explicit Player(T symbol);

    virtual ~Player() = default;

    /// Populate x and y with the next desired move coordinates.
    virtual void getmove(int &x, int &y) = 0;

    T getsymbol();
    std::string getname();
    void setBoard(Board<T> *b);
};

// ──────────────────────────────────────────────────────────────────────────────
// RandomPlayer<T> — Partially-abstract random-move generator
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
class RandomPlayer : public Player<T>
{
protected:
    int dimension; ///< Board dimension used to bound random coordinates.

public:
    explicit RandomPlayer(T symbol);

    virtual void getmove(int &x, int &y) = 0;
};

// ──────────────────────────────────────────────────────────────────────────────
// Template implementations (must live in the header)
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
Player<T>::Player(std::string n, T sym) : name(std::move(n)), symbol(sym) {}

template <typename T>
Player<T>::Player(T sym) : name("Computer"), symbol(sym) {}

template <typename T>
std::string Player<T>::getname() { return name; }

template <typename T>
T Player<T>::getsymbol() { return symbol; }

template <typename T>
void Player<T>::setBoard(Board<T> *b) { boardPtr = b; }

template <typename T>
RandomPlayer<T>::RandomPlayer(T sym) : Player<T>(sym) {}

#endif // CORE_BOARDGAME_H
