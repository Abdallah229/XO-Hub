/**
 * @file    core/InputUtils.cpp
 * @brief   Implementations for the shared console I/O utilities.
 *
 * Refactored from: methods.cpp
 */

#include "InputUtils.h"
#include <iostream>
#include <string>
#include <cctype>

bool isInteger(const std::string &str)
{
    for (const auto &ch : str)
    {
        if (!std::isdigit(static_cast<unsigned char>(ch)))
            return false;
    }
    return !str.empty();
}

int getValidIndex(const std::string &message, int start, int end)
{
    while (true)
    {
        std::string str;
        std::cout << "\n" << message;
        std::cin >> str;

        if (isInteger(str))
        {
            int index = std::stoi(str);
            if (index >= start && index <= end)
                return index;

            std::cout << "Please enter an integer between "
                      << start << " and " << end << ": ";
        }
        else
        {
            std::cout << "Invalid input. Please enter an integer between "
                      << start << " and " << end << ": ";
        }
    }
}

std::string getPlayerName(int playerNumber)
{
    std::string name;
    std::cout << "\nPlayer " << playerNumber << " name: ";
    std::getline(std::cin, name);
    return name;
}

int getPlayerType()
{
    std::cout << "\nWhat Is the Type Of Player?\n"
              << "1. Human\n"
              << "2. Random Computer\n";
    return getValidIndex("Your choice (1 / 2): ", 1, 2);
}
