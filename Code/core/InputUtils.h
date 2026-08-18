/**
 * @file    core/InputUtils.h
 * @brief   Shared console I/O utilities for the XO-Hub application.
 *
 * Provides validated input helpers used by every game launcher:
 *   - getValidIndex()  : reads an integer within [start, end], retries on bad input
 *   - getPlayerName()  : reads a player's name
 *   - getPlayerType()  : prompts for Human(1) or Random Computer(2)
 *   - isInteger()      : validates that a string contains only digits
 *
 * Refactored from: methods.h / methods.cpp
 * Key change: renamed to InputUtils to express intent more clearly.
 */

#ifndef CORE_INPUTUTILS_H
#define CORE_INPUTUTILS_H

#include <string>

/// Prompt with `message` until the user enters an integer in [start, end].
int getValidIndex(const std::string &message, int start, int end);

/// Prompt "Player N name: " and return the entered name.
std::string getPlayerName(int playerNumber);

/// Prompt "What Is the Type Of Player?" and return 1 (Human) or 2 (Random).
int getPlayerType();

/// Return true if every character of str is a decimal digit.
bool isInteger(const std::string &str);

#endif // CORE_INPUTUTILS_H
