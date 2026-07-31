#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

using namespace std;

namespace Utils {
    string getCurrentDate();
    string getCurrentDateTime();
    string trim(const string &s);
    vector<string> split(const string &s, char delimiter);
    string toUpper(const string &s);
    string toLower(const string &s);
    string simpleHash(const string &input);
    bool isNumeric(const string &s);
    bool isValidBloodGroup(const string &bg);
    int daysBetween(const string &date1, const string &date2);
    void pause();
    void clearScreen();
    void printLine(char c = '-', int len = 66);
    void printHeader(const string &title);
    string readMaskedPassword();
    string generateId(const string &prefix, int number, int width = 4);
}

#endif
