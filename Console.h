#pragma once
#include <string>

const int KeyESC = 27; // код клавиши Esc

void setRussianLocale();
bool cinLine(std::string& line, bool isFileName);
int getChoice(int fromDigit, int toDigit);
