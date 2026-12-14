#include "Stack.h"

// Функция добавления числа в стек
void pushNumber(NumberNode*& top, double value) {
    NumberNode* node = new NumberNode{ value, top }; // создаем новый узел
    top = node; // новый узел становится вершиной
}

// Функция снятия числа с вершины стека
bool popNumber(NumberNode*& top, double& value) {
    if (top == nullptr) { // если стек пуст
        return false;
    }
    NumberNode* toDelete = top; // запоминаем вершину
    value = toDelete->value;
    top = top->next; // сдвигаем указатель на следующий узел
    delete toDelete; // освобождаем память удаленного узла
    return true;
}

// Функция освобождения памяти стека чисел
void freeNumberStack(NumberNode*& top) {
    while (top != nullptr) { // пока стек не пуст
        NumberNode* toDelete = top; // запоминаем текущий узел
        top = top->next; // сдвигаем указатель на следующий узел
        delete toDelete; // освобождаем память текущего узла
    }
}

// Функция добавления знака операции или скобки в стек
void pushOperator(OperatorNode*& top, char symbol, int position) {
    OperatorNode* node = new OperatorNode{ symbol, position, top }; // создаем новый узел
    top = node; // новый узел становится вершиной
}

// Функция снятия знака операции или скобки с вершины стека
bool popOperator(OperatorNode*& top, char& symbol, int& position) {
    if (top == nullptr) { // если стек пуст
        return false;
    }
    OperatorNode* toDelete = top; // запоминаем вершину
    symbol = toDelete->symbol;
    position = toDelete->position; // позиция символа в выражении
    top = top->next; // сдвигаем указатель на следующий узел
    delete toDelete; // освобождаем память удаленного узла
    return true;
}

// Функция освобождения памяти стека операций
void freeOperatorStack(OperatorNode*& top) {
    while (top != nullptr) { // пока стек не пуст
        OperatorNode* toDelete = top; // запоминаем текущий узел
        top = top->next; // сдвигаем указатель на следующий узел
        delete toDelete; // освобождаем память текущего узла
    }
}
