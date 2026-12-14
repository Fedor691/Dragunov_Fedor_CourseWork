#include "Console.h"
#include <iostream>
#include <conio.h>
#include <Windows.h>
using namespace std;

// Константы кодов клавиш
const unsigned char KeyENTER = 13;
const unsigned char KeyBACKSPACE = 8;

// Константы флагов двухбайтовых служебных клавиш
const unsigned char ExtendedKeyFlagFirst = 0;
const unsigned char ExtendedKeyFlagSecond = 224;

// Константы кодов русских букв в кодировке Windows-1251
const unsigned char RusAlphabetStart = 192;       // буква 'А'
const unsigned char RusAlphabetEnd = 255;         // буква 'я'
const unsigned char RusYoLower = 184;             // буква 'ё'
const unsigned char RusYoUpper = 168;             // буква 'Ё'

const unsigned char FirstPrintableCode = 32;      // код пробела (первый печатный символ)
const unsigned char KeyDELETE = 127;              // код служебного символа DEL (не печатается)

const int MaxExpressionLength = 60;               // максимум символов выражения при вводе с клавиатуры

// Функция для отображения русских букв в консоли
void setRussianLocale() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
}

// Функция проверки допустимости символа в имени файла
bool isValidFileNameSymbol(char symbol) {
    unsigned char charCode = static_cast<unsigned char>(symbol);
    return (symbol >= '0' and symbol <= '9') or // проверка на цифры
        (symbol >= 'a' and symbol <= 'z') or // проверка на английские строчные буквы
        (symbol >= 'A' and symbol <= 'Z') or // проверка на английские заглавные буквы
        (symbol == '_' or symbol == '-') or // проверка на подчеркивание и дефис
        (charCode >= RusAlphabetStart and charCode <= RusAlphabetEnd) or // проверка на русские буквы
        (charCode == RusYoUpper or charCode == RusYoLower); // проверка на буквы Ё и ё
}

// Функция посимвольного ввода имени файла или выражения
bool cinLine(string& line, bool isFileName) {
    line.clear();
    while (true) {
        int code = _getch(); // код нажатой клавиши
        if ((code == ExtendedKeyFlagFirst or code == ExtendedKeyFlagSecond) and _kbhit()) { // проверка на служебную клавишу
            _getch();
            continue;
        }
        if (code == KeyESC) { // если нажат Esc
            return false;
        }
        if (code == KeyENTER and !line.empty()) { // если нажат Enter и строка не пуста
            return true;
        }
        if (code == KeyBACKSPACE and !line.empty()) { // если нажат Backspace и есть что удалить
            line.pop_back();
            cout << "\b \b";
            continue;
        }
        char symbol = static_cast<char>(code);
        bool printable = code >= FirstPrintableCode and code != KeyDELETE; // проверка на печатный символ
        if (isFileName ? isValidFileNameSymbol(symbol) : printable and line.size() < MaxExpressionLength) {
            line += symbol;
            cout << symbol;
        }
    }
}

// Функция чтения ввода пункта меню в заданном диапазоне цифр
int getChoice(int fromDigit, int toDigit) {
    while (true) {
        int ch = _getch();
        if (ch >= fromDigit + '0' and ch <= toDigit + '0') { // проверка, что введена цифра в диапазоне
            return ch - '0';
        }
        if (ch == KeyESC) {
            return KeyESC;
        }
    }
}
