#include "simple_transposition.h"
#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Расчет оптимального размера таблицы для текста
pair<int, int> SimpleTransposition::calculateOptimalSize(size_t text_length) {
    if (text_length == 0) {
        return { 1, 1 };
    }
    int rows = 100; // Фиксированное количество строк
    int cols = (static_cast<int>(text_length) + rows - 1) / rows; // Расчет столбцов
    return { rows, cols };
}

// Автоматическое шифрование с подбором размера таблицы
string SimpleTransposition::encryptAuto(const string& text, string& password) {
    if (text.empty()) {
        password = "1x1";
        return "";
    }

    // Расчет размеров таблицы и формирование пароля в формате "rowsxcols"
    pair<int, int> dimensions = calculateOptimalSize(text.length());
    int rows = dimensions.first;
    int cols = dimensions.second;

    password = to_string(rows) + "x" + to_string(cols);
    return encrypt(text, rows, cols);
}

// Автоматическое дешифрование с извлечением размеров из пароля
string SimpleTransposition::decryptAuto(const string& text, const string& password) {
    // Пароль содержит размеры в формате "rowsxcols"
    size_t x_pos = password.find('x');
    if (x_pos == string::npos) {
        throw invalid_argument("Неверный формат пароля для табличной перестановки");
    }

    // Извлечение количества строк и столбцов из пароля
    int rows = stoi(password.substr(0, x_pos));
    int cols = stoi(password.substr(x_pos + 1));

    if (rows <= 0 || cols <= 0) {
        throw invalid_argument("Invalid table dimensions in password");
    }

    return decrypt(text, rows, cols);
}

// Шифрование табличной перестановкой
string SimpleTransposition::encrypt(const string& text, int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw invalid_argument("Rows and columns must be positive");
    }

    if (text.empty()) {
        return "";
    }

    // Создание таблицы заданного размера
    vector<vector<char>> table(rows, vector<char>(cols, '\0'));

    // Заполнение таблицы по строкам
    size_t pos = 0;
    for (int i = 0; i < rows && pos < text.length(); ++i) {
        for (int j = 0; j < cols && pos < text.length(); ++j) {
            table[i][j] = text[pos++];
        }
    }

    // Чтение таблицы по столбцам для получения шифротекста
    string result;
    result.reserve(rows * cols);
    
    for (int j = 0; j < cols; ++j) {
        for (int i = 0; i < rows; ++i) {
            if (table[i][j] != '\0') {
                result += table[i][j];
            }
        }
    }

    return result;
}

// Дешифрование табличной перестановкой
string SimpleTransposition::decrypt(const string& text, int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw invalid_argument("Rows and columns must be positive");
    }

    if (text.empty()) {
        return "";
    }

    // Создание таблицы для дешифрования
    vector<vector<char>> table(rows, vector<char>(cols, '\0'));

    // Заполнение таблицы по столбцам (обратный процесс)
    size_t pos = 0;
    for (int j = 0; j < cols && pos < text.length(); ++j) {
        for (int i = 0; i < rows && pos < text.length(); ++i) {
            table[i][j] = text[pos++];
        }
    }

    // Чтение таблицы по строкам для восстановления исходного текста
    string result;
    result.reserve(text.length());
    
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (table[i][j] != '\0') {
                result += table[i][j];
            }
        }
    }

    return result;
}