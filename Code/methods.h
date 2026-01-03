
#ifndef methods_H
#define methods_H
#include <iostream>
#include <limits>
#include <string>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cctype>
#include <map>
using namespace std;
int getPlayerType();
string getPlayerName(int PlayerNum);
int getValidIndex(const string &message, int start, int end);
bool isInteger(string str);

#endif // methods_H
