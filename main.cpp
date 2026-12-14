#include "Console.h"
#include "Results.h"
#include <iostream>
using namespace std;

// Функция вывода приветственного сообщения
void printStartMessage() {
    system("cls");
    cout << "================================================" << endl
        << " Здравствуйте! Автор данной программы - студент " << endl
        << " группы М7О-407БВ-23 Драгунов Фёдор Сергеевич." << endl
        << "================================================" << endl << endl
        << " Задача программы: вычисление арифметических выражений" << endl
        << " с помощью двух динамических стеков (стек чисел и стек" << endl
        << " операторов) на основе односвязных узлов." << endl << endl
        << " Допустимы неотрицательные целые и дробные числа" << endl
        << " (разделитель - точка или запятая), операции + - * /" << endl
        << " и круглые скобки. Унарный минус не поддерживается." << endl << endl
        << " Файлы загружаются и сохраняются в рабочей папке программы." << endl << endl;
    system("pause");
    system("cls");
}

// Функция вывода главного меню
void printMenu(const string& filename, const Results& results) {
    cout << "============================================" << endl;
    cout << " Последний входной файл: ";
    if (filename == "")
        cout << "не выбран" << endl;
    else
        cout << filename << ".txt" << endl;
    cout << " Результатов в памяти: " << results.size()
        << " (с ошибками: " << countErrors(results) << ")" << endl;
    cout << " Клавиша Esc - выход из программы" << endl;
    cout << "============================================" << endl << endl << endl;
    cout << "1 - Ввести выражения с клавиатуры" << endl;
    cout << "2 - Обработать выражения из текстового файла" << endl;
    cout << "3 - Вывести результаты на экран" << endl;
    cout << "4 - Сохранить результаты в файл" << endl;
    cout << "5 - Очистить результаты в памяти" << endl;
}

// Функция ввода выражений с клавиатуры
void handleKeyboardInput(Results& results) {
    cout << "Enter - вычислить, Esc - закончить ввод. Для дробей используйте точку или запятую.\n\n";
    size_t first = results.size(); // количество результатов до начала ввода
    string expression;
    cout << "Выражение: ";
    while (cinLine(expression, false)) { // вводим выражения, пока не нажат Esc
        results.push_back(processExpression(expression));
        const ResultRecord& record = results.back(); // результат последнего вычисления
        cout << (record.isError ? "\nОШИБКА: " : "\nРезультат: ") << record.text
            << "\n\nВыражение: ";
    }
    if (results.size() == first) { // если не введено ни одного выражения
        cout << "\nВвод выражений отменён.\n";
    }
    else {
        cout << "\nОбработано выражений: " << results.size() - first << endl;
    }
}

// Функция обработки ввода выражений из файла
void handleFileInput(Results& results, string& filename) {
    cout << "Каждое выражение должно быть на отдельной строке. Esc - отмена.\n"
        << "Введите имя входного файла без .txt: ";
    string name;
    size_t first = results.size(); // индекс первого результата из файла
    if (!cinLine(name, true)) { // если ввод имени файла отменен
        cout << "\nЗагрузка отменена.\n";
    }
    else if (!loadFromFile(name + ".txt", results)) {
        cout << "\nНе удалось открыть файл.\n";
    }
    else if (results.size() == first) { // если в файле нет выражений
        cout << "\nФайл пуст, выражений для обработки нет.\n";
    }
    else {
        filename = name;
        cout << "\nФайл успешно обработан. Выражений: " << results.size() - first
            << ", с ошибками: " << countErrors(results, first) << "\n\n";
        printResults(cout, results, first); // выводим только результаты из этого файла
    }
}

// Функция ввода имени файла и сохранения результатов
void saveResultsDialog(const Results& results) {
    cout << "К занятому имени добавится номер. Esc - отмена.\n"
        << "Введите имя выходного файла без .txt: ";
    string name;
    if (!cinLine(name, true)) {
        cout << "\nСохранение отменено.\n";
        return;
    }
    string filename = getUniqueFilename(name); // подбираем свободное имя файла
    if (saveToFile(filename, results)) {
        cout << "\nРезультаты сохранены в файл " << filename << endl;
    }
    else {
        cout << "\nНе удалось сохранить файл.\n";
    }
}

// Функция очистки результатов в памяти
void handleClearResults(Results& results, string& filename) {
    printResults(cout, results);
    cout << "\nТочно удалить все результаты? (1 - да, 2 или Esc - нет): ";
    if (getChoice(1, 2) == 1) { // если пользователь подтвердил удаление
        results.clear(); // удаляем все результаты
        filename.clear(); // сбрасываем имя последнего входного файла
        cout << "\nРезультаты удалены.\n";
    }
    else {
        cout << "\nОчистка отменена.\n";
    }
}

// Функция обработки выбора пользователя в меню
void switchMenuWork(int choice, Results& results, string& filename) {
    system("cls");
    if (choice >= 3 and results.empty()) { // для пунктов 3 - 5 нужны результаты
        cout << "В памяти нет результатов.\n";
        return;
    }
    switch (choice) {
    case 1: handleKeyboardInput(results); break; // пункт 1 - ввод выражений с клавиатуры
    case 2: handleFileInput(results, filename); break; // пункт 2 - загрузка выражений из файла
    case 3: printResults(cout, results); break; // пункт 3 - вывод результатов на экран
    case 4: saveResultsDialog(results); break; // пункт 4 - сохранение результатов в файл
    case 5: handleClearResults(results, filename); break; // пункт 5 - очистка результатов в памяти
    }
}

// Функция управления главным циклом работы меню
void menuProcessing(Results& results, bool& isRunning, string& filename) {
    system("cls");
    printMenu(filename, results); // вывод меню на экран
    int choice = getChoice(1, 5); // получаем выбор пользователя
    if (choice == KeyESC) { // выход из программы
        isRunning = false;
        return;
    }
    cout << endl;
    switchMenuWork(choice, results, filename); // обработка выбранного режима меню
    system("pause");
}

int main() {
    Results results; // результаты обработки выражений
    bool isRunning = true; // флаг работы программы
    string filename = ""; // имя последнего входного файла
    setRussianLocale();
    printStartMessage();
    while (isRunning) { // пока не нажат ESC
        menuProcessing(results, isRunning, filename);
    }
    system("cls");
    return 0;
}
