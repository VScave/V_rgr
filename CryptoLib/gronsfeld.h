#pragma once
#include <string>

using namespace std;

// Класс для шифрования методом Гронсфельда (разновидность шифра Виженера)
class Gronsfeld {
public:
    static string encrypt(const string& text, const string& key);
    static string decrypt(const string& text, const string& key);
    static string generateRandomKey(); // Генерация случайного цифрового ключа
    static string encryptAuto(const string& text, string& password); // Автошифрование с генерацией ключа
    static string decryptAuto(const string& text, const string& password); // Автодешифрование
};