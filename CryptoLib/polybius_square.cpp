#include "polybius_square.h"
#include <stdexcept>
#include <string>

using namespace std;

// Автоматическое шифрование с фиксированным паролем
string PolybiusSquare::encryptAuto(const string& text, string& password) {
    password = "polybius"; // Фиксированный пароль для этого метода
    return encrypt(text);
}

// Автоматическое дешифрование с проверкой пароля
string PolybiusSquare::decryptAuto(const string& text, const string& password) {
    if (password != "polybius") {
        throw invalid_argument("Invalid password for Polybius Square");
    }
    return decrypt(text);
}

// Шифрование преобразованием каждого байта в два hex-символа
string PolybiusSquare::encrypt(const string& text) {
    string result;
    result.reserve(text.length() * 2);

    // Каждый байт преобразуется в два шестнадцатеричных символа
    for (unsigned char c : text) {
        char hex_chars[] = "0123456789ABCDEF";
        result += hex_chars[(c >> 4) & 0x0F]; // Старшая тетрада
        result += hex_chars[c & 0x0F];        // Младшая тетрада
    }

    return result;
}

// Дешифрование из hex-формата обратно в бинарные данные
string PolybiusSquare::decrypt(const string& text) {
    if (text.length() % 2 != 0) {
        throw invalid_argument("Encrypted text length must be even");
    }

    string result;
    result.reserve(text.length() / 2);

    // Обработка пар hex-символов
    for (size_t i = 0; i < text.length(); i += 2) {
        char high_char = text[i];
        char low_char = text[i + 1];

        int high_val, low_val;

        // Преобразование hex-символов в числовые значения
        if (high_char >= '0' && high_char <= '9') high_val = high_char - '0';
        else if (high_char >= 'A' && high_char <= 'F') high_val = high_char - 'A' + 10;
        else throw invalid_argument("Invalid hex character");

        if (low_char >= '0' && low_char <= '9') low_val = low_char - '0';
        else if (low_char >= 'A' && low_char <= 'F') low_val = low_char - 'A' + 10;
        else throw invalid_argument("Invalid hex character");

        // Восстановление исходного байта
        unsigned char original = (high_val << 4) | low_val;
        result += original;
    }

    return result;
}