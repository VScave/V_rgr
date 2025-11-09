#pragma once
#include <string>
#include <utility>

using namespace std;

// Класс для шифрования методом табличной перестановки
class SimpleTransposition {
public:
    static string encrypt(const string& text, int rows, int cols); // Шифрование с заданными размерами таблицы
    static string decrypt(const string& text, int rows, int cols); // Дешифрование с заданными размерами таблицы
    static pair<int, int> calculateOptimalSize(size_t text_length); // Расчет оптимального размера таблицы
    static string encryptAuto(const string& text, string& password); // Автошифрование с подбором размера
    static string decryptAuto(const string& text, const string& password); // Автодешифрование
};