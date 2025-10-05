#ifndef _KIRIUTIN_LR5_6_DEF_MEDIACONTENT_H
#define _KIRIUTIN_LR5_6_DEF_MEDIACONTENT_H

#include <iomanip>
#include <string>
#include <iostream>
#include <vector>
#include <functional>
#include <sstream>
#include <cmath>
#include <stdexcept>
#include <memory>
#include <map>
using namespace std;

// Функция проверки корректности ввода целого положительного числа
bool UserInputInt(string input) {
    if (input.empty()) return false;
    try {
        int number = stoi(input);
        if (number < 0) return false;
    }
    catch (...) {
        return false;
    }
    return true;
}

// Функция проверки корректности ввода действительного числа
bool UserInputDbl(string input) {
    if (input.empty()) return false;
    try {
        double number = stod(input);
        if (number < 0) return false;
    }
    catch (...) {
        return false;
    }
    return true;
}

// Функция проверки корректности ввода строки
bool UserInputStr(string input) {
    if (input.empty()) return false;
    return true;
}

// Вспомогательная функция для ввода целых чисел
void EnterNumber(istream& myistream, int& varLink, string label) {
    string raw_input;
    cout << label << " = ";
    getline(myistream, raw_input);
    while (!UserInputInt(raw_input)) {
        cout << label << " = ";
        getline(myistream, raw_input);
    }
    varLink = stoi(raw_input);
}

// Вспомогательная функция для ввода чисел типа double
void EnterDouble(istream& myistream, double& varLink, string label) {
    string raw_input;
    cout << label << " = ";
    getline(myistream, raw_input);
    while (!UserInputDbl(raw_input)) {
        cout << label << " = ";
        getline(myistream, raw_input);
    }
    varLink = stod(raw_input);
}

// Вспомогательная функция для ввода строк
void EnterString(istream& myistream, string& varLink, string label) {
    cout << label << " = ";
    getline(myistream, varLink);
    while (!UserInputStr(varLink)) {
        cout << label << " = ";
        getline(myistream, varLink);
    }
}

#endif // _KIRIUTIN_LR5_6_DEF_MEDIACONTENT_H