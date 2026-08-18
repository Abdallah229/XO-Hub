/**
 * @file    core/GameManager.h
 * @brief   Game-loop orchestrator for the XO-Hub board game framework.
 *
 * GameManager<T> owns a Board<T> pointer and two Player<T> pointers.
 * Its run() method drives the alternating-turn game loop:
 *   1. Asks the current player for a move.
 *   2. Validates and applies the move via Board::update_board().
 *   3. Displays the board.
 *   4. Checks for win / draw and announces the result.
 *
 * Being a template class, the full implementation must reside in this header.
 *
 * Refactored from: BoardGame_Classes.h (extracted into dedicated file)
 */

#ifndef CORE_GAMEMANAGER_H
#define CORE_GAMEMANAGER_H

#include "BoardGame.h"
#include <iostream>

template <typename T>
class GameManager
{
private:
    Board<T>  *boardPtr;
    Player<T> *players[2];

public:
    GameManager(Board<T> *board, Player<T> *playerPtrs[2]);

    /// Execute the full game loop until the game is over.
    void run();
};

// ──────────────────────────────────────────────────────────────────────────────
// Template implementations
// ──────────────────────────────────────────────────────────────────────────────

template <typename T>
GameManager<T>::GameManager(Board<T> *board, Player<T> *playerPtrs[2])
    : boardPtr(board)
{
    players[0] = playerPtrs[0];
    players[1] = playerPtrs[1];
}

template <typename T>
void GameManager<T>::run()
{
    int x, y;
    boardPtr->display_board();

    while (!boardPtr->game_is_over())
    {
        for (int i : {0, 1})
        {
            // Obtain a valid move from the current player.
            players[i]->getmove(x, y);
            while (!boardPtr->update_board(x, y, players[i]->getsymbol()))
            {
                players[i]->getmove(x, y);
            }

            boardPtr->display_board();

            if (boardPtr->is_win())
            {
                std::cout << players[i]->getname() << " wins\n";
                return;
            }
            if (boardPtr->is_draw())
            {
                std::cout << "Draw!\n";
                return;
            }
        }
    }
}

#endif // CORE_GAMEMANAGER_H
