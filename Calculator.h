#pragma once
#include <string>

// Результат обработки одного выражения
struct ResultRecord {
    std::string expression;      // исходное выражение
    bool isError;            // флаг ошибки в выражении
    std::string text;        // результат вычисления или сообщение об ошибке
};

ResultRecord processExpression(const std::string& expression);
