#include "gronsfeld.h"
#include <cctype>
#include <stdexcept>
#include <random>
#include <string>

using namespace std;

// Генерация случайного ключа из цифр
string Gronsfeld::generateRandomKey() {
    string key;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 9);

    int length = 10;
    for (int i = 0; i < length; ++i) {
        key += '0' + dis(gen);
    }
    return key;
}

// Автоматическое шифрование с генерацией ключа
string Gronsfeld::encryptAuto(const string& text, string& password) {
    password = generateRandomKey();
    return encrypt(text, password);
}

// Автоматическое дешифрование
string Gronsfeld::decryptAuto(const string& text, const string& password) {
    return decrypt(text, password);
}

// Шифрование текста с использованием ключа
string Gronsfeld::encrypt(const string& text, const string& key) {
    if (key.empty()) {
        throw invalid_argument("Key cannot be empty");
    }

    // Проверка что ключ состоит только из цифр
    for (char k : key) {
        if (!isdigit(k)) {
            throw invalid_argument("Key must contain only digits");
        }
    }

    string result;
    result.reserve(text.length());

    // Шифрование: сдвиг каждого символа на значение из ключа
    for (size_t i = 0; i < text.length(); ++i) {
        char c = text[i];
        int shift = key[i % key.length()] - '0'; // Циклическое использование ключа
        result += c + shift; // Сдвиг символа
    }
    return result;
}

// Дешифрование текста с использованием ключа
string Gronsfeld::decrypt(const string& text, const string& key) {
    if (key.empty()) {
        throw invalid_argument("Key cannot be empty");
    }

    for (char k : key) {
        if (!isdigit(k)) {
            throw invalid_argument("Key must contain only digits");
        }
    }

    string result;
    result.reserve(text.length());

    // Дешифрование: обратный сдвиг каждого символа
    for (size_t i = 0; i < text.length(); ++i) {
        char c = text[i];
        int shift = key[i % key.length()] - '0';
        result += c - shift; // Обратный сдвиг
    }
    return result;
}