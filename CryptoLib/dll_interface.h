#pragma once
#include <cstddef>

#ifdef __cplusplus
extern "C" {
#endif

// Интерфейс C-style функций для работы с библиотекой шифрования
// Все функции возвращают строки, которые должны быть освобождены с помощью Crypto_FreeString

// Функции шифра Гронсфельда
char* Gronsfeld_Encrypt(const char* text, const char* key);
char* Gronsfeld_Decrypt(const char* text, const char* key);
char* Gronsfeld_GenerateKey();
char* Gronsfeld_EncryptAuto(const char* text, char** out_password);
char* Gronsfeld_DecryptAuto(const char* text, const char* password);

// Функции табличной перестановки
char* SimpleTransposition_Encrypt(const char* text, int rows, int cols);
char* SimpleTransposition_Decrypt(const char* text, int rows, int cols);
char* SimpleTransposition_EncryptAuto(const char* text, char** out_password);
char* SimpleTransposition_DecryptAuto(const char* text, const char* password);

// Функции квадрата Полибия
char* Polybius_Encrypt(const char* text);
char* Polybius_Decrypt(const char* text);
char* Polybius_EncryptAuto(const char* text, char** out_password);
char* Polybius_DecryptAuto(const char* text, const char* password);

// Вспомогательные функции
void Crypto_FreeString(char* s); // Освобождение памяти строк
char* Crypto_GetLastError();     // Получение последней ошибки

#ifdef __cplusplus
}
#endif