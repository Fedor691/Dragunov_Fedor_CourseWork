#include "Calculator.h"
#include "Stack.h"
#include <charconv>
#include <cmath>
#include <iomanip>
#include <sstream>
using namespace std;

const int ResultPrecision = 10; // максимум знаков после запятой
const double DivisionEpsilon = 1e-12; // делитель, меньший по модулю, считаем нулем

// Коды ошибок при вычислении выражения
enum ExpressionError {
    ErrorNone,              // выражение вычислено без ошибок
    ErrorEmpty,             // выражение пусто
    ErrorInvalidChar,       // недопустимый символ
    ErrorBadNumber,     // некорректная запись числа
    ErrorNumberTooBig,  // число или результат вне диапазона double
    ErrorSequence,      // нарушен порядок чисел, знаков операций и скобок
    ErrorUnexpectedEnd, // выражение не закончено
    ErrorUnmatchedClose,    // закрывающая скобка без открывающей
    ErrorUnmatchedOpen,     // открывающая скобка без закрывающей
    ErrorDivisionByZero     // деление на ноль
};

// Функция проверки символа на цифру
bool isDigit(char symbol) {
    return symbol >= '0' and symbol <= '9';
}

// Функция проверки символа на точку или запятую
bool isDecimalSeparator(char symbol) {
    return symbol == '.' or symbol == ',';
}

// Функция определения приоритета операции
int getPriority(char symbol) {
    if (symbol == '*' or symbol == '/') {
        return 2;
    }
    if (symbol == '+' or symbol == '-') {
        return 1;
    }
    return 0;
}

// Функция чтения числа из строки
ExpressionError parseNumber(const string& expression, size_t& index, double& value) {
    string number;
    while (index < expression.size() and isDigit(expression[index])) { // целая часть
        number += expression[index++];
    }
    if (index < expression.size() and isDecimalSeparator(expression[index])) { // дробная часть
        if (index + 1 == expression.size() or !isDigit(expression[index + 1])) {
            return ErrorBadNumber; // после разделителя нет цифры
        }
        number += '.'; // заменяем запятую на точку
        index++;
        while (index < expression.size() and isDigit(expression[index])) {
            number += expression[index++];
        }
    }
    auto result = from_chars(number.data(), number.data() + number.size(), value, chars_format::fixed);
    if (result.ec == errc::result_out_of_range) {
        if (number.find_first_not_of('0') == number.find('.')) { // дробь меньше минимального значения double
            value = 0;
            return ErrorNone;
        }
        return ErrorNumberTooBig;
    }
    return result.ec == errc() ? ErrorNone : ErrorBadNumber;
}

// Функция выполнения одной операции над двумя числами
ExpressionError applyOperator(NumberNode*& numbers, OperatorNode*& operators, int& position) {
    char symbol; // знак операции
    double right; // правый операнд снимаем со стека первым
    if (!popOperator(operators, symbol, position) or !popNumber(numbers, right) or !numbers) {
        return ErrorSequence;
    }
    double& left = numbers->value; // на место левого операнда записываем результат
    switch (symbol) {
    case '+': left += right; break;
    case '-': left -= right; break;
    case '*': left *= right; break;
    case '/':
        if (fabs(right) < DivisionEpsilon) { // проверка на деление на ноль
            return ErrorDivisionByZero;
        }
        left /= right;
        break;
    }
    return isfinite(left) ? ErrorNone : ErrorNumberTooBig;
}

// Функция выполнения операций с приоритетом не ниже заданного
ExpressionError calculateUntil(NumberNode*& numbers, OperatorNode*& operators,
    int priority, int& position) {
    while (operators and operators->symbol != '(' and
        getPriority(operators->symbol) >= priority) { // пока не дошли до скобки или операции с меньшим приоритетом
        ExpressionError error = applyOperator(numbers, operators, position);
        if (error != ErrorNone) {
            return error;
        }
    }
    return ErrorNone;
}

// Функция вычисления выражения с помощью двух стеков
ExpressionError calculateExpression(const string& expression, double& result, int& position) {
    NumberNode* numbers = nullptr; // указатель на вершину стека чисел
    OperatorNode* operators = nullptr; // указатель на вершину стека операций
    ExpressionError error = ErrorNone;
    bool expectOperand = true; // флаг ожидания числа или открывающей скобки
    size_t index = 0; // индекс текущего символа

    while (index < expression.size() and error == ErrorNone) {
        position = static_cast<int>(index) + 1; // нумерация позиций начинается с 1
        char symbol = expression[index];
        if (symbol == ' ' or symbol == '\t') { // пропускаем пробелы и табуляцию
            index++;
            continue;
        }
        if (isDecimalSeparator(symbol)) { // разделитель без целой части или второй разделитель
            error = ErrorBadNumber;
        }
        else if (isDigit(symbol) or symbol == '(') {
            if (!expectOperand) { // если перед числом или скобкой нет знака операции
                error = ErrorSequence;
            }
            else if (symbol == '(') {
                pushOperator(operators, symbol, position); // добавляем открывающую скобку в стек
                index++;
            }
            else {
                double value;
                error = parseNumber(expression, index, value);
                if (error == ErrorBadNumber) {
                    position = static_cast<int>(index) + 1; // позиция разделителя
                }
                else if (error == ErrorNone) {
                    pushNumber(numbers, value); // добавляем число в стек
                    expectOperand = false;
                }
            }
        }
        else if (symbol == ')' or getPriority(symbol) > 0) {
            if (expectOperand) { // если пропущено число
                error = ErrorSequence;
                break;
            }
            int current = position; // запоминаем позицию знака операции или скобки
            error = calculateUntil(numbers, operators, getPriority(symbol), position);
            if (error != ErrorNone) {
                break;
            }
            if (symbol != ')') {
                pushOperator(operators, symbol, current); // добавляем знак операции в стек
                expectOperand = true;
            }
            else if (operators) {
                popOperator(operators, symbol, current); // удаляем парную открывающую скобку
            }
            else {
                error = ErrorUnmatchedClose; // не нашли открывающую скобку
                position = current;
            }
            index++;
        }
        else {
            error = ErrorInvalidChar;
        }
    }

    if (error == ErrorNone and expectOperand) { // если в конце строки ожидалось число
        error = numbers or operators ? ErrorUnexpectedEnd : ErrorEmpty;
        position = error == ErrorEmpty ? 0 : static_cast<int>(index) + 1;
    }
    if (error == ErrorNone) {
        error = calculateUntil(numbers, operators, 0, position); // выполняем оставшиеся операции
        if (error == ErrorNone and operators) { // если в стеке осталась открывающая скобка
            error = ErrorUnmatchedOpen;
            position = operators->position;
        }
    }
    if (error == ErrorNone) {
        result = numbers->value; // на вершине стека остался результат
    }
    freeNumberStack(numbers); // освобождаем память стека чисел
    freeOperatorStack(operators); // освобождаем память стека операций
    return error;
}

// Функция получения сообщения по коду ошибки
string getErrorText(ExpressionError error) {
    switch (error) {
    case ErrorEmpty: return "выражение пусто";
    case ErrorInvalidChar: return "недопустимый символ";
    case ErrorBadNumber: return "некорректная запись числа";
    case ErrorNumberTooBig: return "число или результат слишком велики";
    case ErrorSequence: return "нарушена последовательность элементов выражения";
    case ErrorUnexpectedEnd: return "выражение неожиданно закончилось";
    case ErrorUnmatchedClose: return "закрывающая скобка без открывающей";
    case ErrorUnmatchedOpen: return "открывающая скобка не закрыта";
    case ErrorDivisionByZero: return "деление на ноль";
    default: return "";
    }
}

// Функция преобразования результата вычисления в строку
string formatNumber(double value) {
    ostringstream stream;
    stream << fixed << setprecision(ResultPrecision) << value;
    string text = stream.str();
    text.erase(text.find_last_not_of('0') + 1); // убираем незначащие нули справа
    if (text.back() == '.') {
        text.pop_back(); // убираем точку после целого числа
    }
    return text == "-0" ? "0" : text;
}

// Функция обработки одного выражения
ResultRecord processExpression(const string& expression) {
    double value = 0;
    int position = 0; // позиция ошибки в выражении
    ExpressionError error = calculateExpression(expression, value, position);
    if (error == ErrorNone) {
        return { expression, false, formatNumber(value) };
    }
    string message = getErrorText(error);
    if (position > 0) { // если известна позиция ошибки
        message += " (позиция " + to_string(position) + ")";
    }
    return { expression, true, message };
}
