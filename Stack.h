#pragma once

// Узел стека чисел
struct NumberNode {
    double value;           // хранимое число
    NumberNode* next;   // указатель на следующий узел стека
};

// Узел стека операций
struct OperatorNode {
    char symbol;        // знак операции или открывающая скобка
    int position;       // позиция символа в выражении
    OperatorNode* next; // указатель на следующий узел стека
};

// Функции работы со стеком чисел
void pushNumber(NumberNode*& top, double value);
bool popNumber(NumberNode*& top, double& value);
void freeNumberStack(NumberNode*& top);
// Функции работы со стеком операций
void pushOperator(OperatorNode*& top, char symbol, int position);
bool popOperator(OperatorNode*& top, char& symbol, int& position);
void freeOperatorStack(OperatorNode*& top);
