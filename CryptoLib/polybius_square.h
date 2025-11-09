#pragma once
#include <string>

using namespace std;

// Класс для шифрования методом квадрата Полибия (шестнадцатеричное кодирование)
class PolybiusSquare {
public:
    static string encrypt(const string& text); // Шифрование в hex-формат
    static string decrypt(const string& text); // Дешифрование из hex-формата
    static string encryptAuto(const string& text, string& password); // Автошифрование с фиксированным паролем
    static string decryptAuto(const string& text, const string& password); // Автодешифрование
};