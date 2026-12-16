#include "Results.h"
#include <cerrno>
#include <cstdio>
#include <fstream>
#include <sstream>
using namespace std;

const string Utf8Bom = "\xEF\xBB\xBF"; // метка в начале файла UTF-8

// Функция подсчета выражений с ошибками
size_t countErrors(const Results& results, size_t first) {
    size_t errors = 0; // счетчик ошибок
    for (size_t i = first; i < results.size(); i++) { // начинаем с указанного индекса
        if (results[i].isError) {
            errors++;
        }
    }
    return errors;
}

// Функция вывода результатов в файл или на экран
void printResults(ostream& out, const Results& results, size_t first) {
    for (size_t i = first; i < results.size(); i++) {
        const ResultRecord& record = results[i];
        out << i - first + 1 << ". " << record.expression // нумеруем выводимые выражения с 1
            << (record.isError ? "  ->  ОШИБКА: " : " = ") << record.text << '\n';
    }
}

// Функция загрузки выражений из текстового файла
bool loadFromFile(const string& filename, Results& results) {
    ifstream file(filename);
    if (!file) { // если файл не удалось открыть
        return false;
    }
    string line; // текущая строка
    bool firstLine = true; // флаг первой строки файла
    while (getline(file, line)) {
        if (firstLine and line.starts_with(Utf8Bom)) {
            line.erase(0, Utf8Bom.size()); // удаляем метку UTF-8
        }
        firstLine = false;
        if (!line.empty() and line.back() == '\r') {
            line.pop_back(); // убираем символ возврата каретки
        }
        if (line.find_first_not_of(" \t") != string::npos) { // пропускаем пустые строки и строки из пробелов и табуляций
            results.push_back(processExpression(line)); // добавляем результат обработки строки
        }
    }
    return true;
}

// Функция сохранения результатов в текстовый файл
bool saveToFile(const string& name, const Results& results, string& filename) {
    ostringstream report;
    size_t errors = countErrors(results); // количество выражений с ошибками
    report << "Результаты вычисления арифметических выражений" << endl
        << "Всего выражений: " << results.size()
        << "; вычислено: " << results.size() - errors
        << "; с ошибками: " << errors << endl << endl;
    printResults(report, results);

    FILE* file = nullptr;
    filename = name + ".txt";
    int number = 1; // номер, добавляемый к имени файла
    while (fopen_s(&file, filename.c_str(), "wx") == EEXIST) { // создаем только новый файл
        filename = name + " (" + to_string(number++) + ").txt"; // имя вида "имя (1).txt"
    }
    if (!file) { // если файл не удалось создать
        return false;
    }
    auto text = report.view();
    bool saved = fwrite(text.data(), 1, text.size(), file) == text.size();
    return fclose(file) == 0 and saved;
}
