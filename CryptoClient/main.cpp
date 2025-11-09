#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <algorithm>

// Подключение интерфейса библиотеки шифрования
#include "../CryptoLib/dll_interface.h"

using namespace std;

// Функция для ввода целого числа с проверкой диапазона
int inputInt(const string& prompt, int min_val = 1, int max_val = 1000) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < min_val || value > max_val) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите целое число от " << min_val << " до " << max_val << endl;
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// Функция для ввода строки с проверкой на пустоту
string inputString(const string& prompt, bool allow_empty = false) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        if (!allow_empty && value.empty()) {
            cout << "Ошибка: ввод не может быть пустым" << endl;
        }
        else {
            return value;
        }
    }
}

// Получение размера файла в байтах
size_t getFileSize(const string& filename) {
    ifstream file(filename, ios::binary | ios::ate);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл: " + filename);
    }
    size_t size = file.tellg();
    file.close();
    return size;
}

// Чтение бинарного файла в вектор байтов
vector<unsigned char> readBinaryFile(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл: " + filename);
    }

    file.seekg(0, ios::end);
    size_t fileSize = file.tellg();
    file.seekg(0, ios::beg);

    vector<unsigned char> buffer(fileSize);
    if (fileSize > 0) {
        file.read(reinterpret_cast<char*>(buffer.data()), fileSize);
    }
    file.close();

    return buffer;
}

// Запись вектора байтов в бинарный файл
void writeBinaryFile(const string& filename, const vector<unsigned char>& data) {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Не удалось создать файл: " + filename);
    }
    if (!data.empty()) {
        file.write(reinterpret_cast<const char*>(data.data()), data.size());
    }
    file.close();
}

// Кодирование бинарных данных в текстовый hex-формат
string simpleEncode(const vector<unsigned char>& data) {
    string result;
    result.reserve(data.size() * 2);

    for (unsigned char byte : data) {
        char high = (byte >> 4) & 0x0F;
        char low = byte & 0x0F;

        result += (high < 10) ? ('0' + high) : ('A' + high - 10);
        result += (low < 10) ? ('0' + low) : ('A' + low - 10);
    }

    return result;
}

// Декодирование из hex-формата обратно в бинарные данные
vector<unsigned char> simpleDecode(const string& encoded) {
    vector<unsigned char> result;
    if (encoded.length() % 2 != 0) {
        throw runtime_error("Некорректная длина закодированной строки");
    }

    result.reserve(encoded.length() / 2);

    for (size_t i = 0; i < encoded.length(); i += 2) {
        char high_char = encoded[i];
        char low_char = encoded[i + 1];

        int high_val, low_val;

        // Преобразование hex-символов в числовые значения
        if (high_char >= '0' && high_char <= '9') high_val = high_char - '0';
        else if (high_char >= 'A' && high_char <= 'F') high_val = high_char - 'A' + 10;
        else if (high_char >= 'a' && high_char <= 'f') high_val = high_char - 'a' + 10;
        else throw runtime_error("Некорректный символ в закодированной строке");

        if (low_char >= '0' && low_char <= '9') low_val = low_char - '0';
        else if (low_char >= 'A' && low_char <= 'F') low_val = low_char - 'A' + 10;
        else if (low_char >= 'a' && low_char <= 'f') low_val = low_char - 'a' + 10;
        else throw runtime_error("Некорректный символ в закодированной строке");

        // Восстановление исходного байта
        unsigned char byte = (high_val << 4) | low_val;
        result.push_back(byte);
    }

    return result;
}

// Функция шифрования файла
void encryptFile() {
    string inputFile = inputString("Введите имя исходного файла: ", false);
    string outputFile = inputString("Введите имя зашифрованного файла: ", false);

    try {
        // Чтение исходного файла
        vector<unsigned char> fileData = readBinaryFile(inputFile);
        if (fileData.empty()) {
            cerr << "Ошибка: файл пуст" << endl;
            return;
        }

        cout << "Размер файла: " << fileData.size() << " байт" << endl;

        // Кодирование бинарных данных в текстовый формат для шифрования
        string encoded_data = simpleEncode(fileData);
        cout << "Размер после кодирования: " << encoded_data.size() << " байт" << endl;

        // Выбор метода шифрования
        cout << "\nВыберите метод шифрования:" << endl;
        cout << "1. Простая табличная перестановка" << endl;
        cout << "2. Шифр Гронсфельда" << endl;
        cout << "3. Квадрат Полибия" << endl;

        int method = inputInt("Ваш выбор (1-3): ", 1, 3);

        char* password_c = nullptr;
        char* result_c = nullptr;
        string password;

        cout << "Шифрование..." << endl;

        // Вызов соответствующего метода шифрования
        switch (method) {
        case 1: {
            cout << "Метод: Простая табличная перестановка" << endl;
            result_c = SimpleTransposition_EncryptAuto(encoded_data.c_str(), &password_c);
            break;
        }
        case 2: {
            cout << "Метод: Шифр Гронсфельда" << endl;
            result_c = Gronsfeld_EncryptAuto(encoded_data.c_str(), &password_c);
            break;
        }
        case 3: {
            cout << "Метод: Квадрат Полибия" << endl;
            result_c = Polybius_EncryptAuto(encoded_data.c_str(), &password_c);
            break;
        }
        }

        if (result_c) {
            password = password_c ? password_c : "";

            // Формирование зашифрованного файла с метаданными
            string encryptedContent;
            encryptedContent += "METHOD:" + to_string(method) + "\n";
            encryptedContent += "PASSWORD:" + password + "\n";
            encryptedContent += "ORIGINAL_SIZE:" + to_string(fileData.size()) + "\n";
            encryptedContent += "DATA:" + string(result_c);

            // Запись результата
            ofstream out(outputFile, ios::binary);
            if (out.is_open()) {
                out.write(encryptedContent.c_str(), encryptedContent.size());
                out.close();
            }

            cout << "Файл успешно зашифрован!" << endl;
            cout << "Сгенерированный пароль: " << password << endl;
            cout << "Исходный размер: " << fileData.size() << " байт" << endl;
            cout << "Зашифрованный размер: " << encryptedContent.size() << " байт" << endl;

            // Освобождение памяти
            Crypto_FreeString(result_c);
            if (password_c) Crypto_FreeString(password_c);
        }
        else {
            // Обработка ошибки шифрования
            char* error = Crypto_GetLastError();
            cerr << "Ошибка шифрования: " << (error ? error : "Unknown error") << endl;
            if (error) Crypto_FreeString(error);
        }
    }
    catch (const exception& e) {
        cerr << "Ошибка при шифровании: " << e.what() << endl;
    }
}

// Функция дешифрования файла
void decryptFile() {
    string inputFile = inputString("Введите имя зашифрованного файла: ", false);
    string outputFile = inputString("Введите имя расшифрованного файла: ", false);

    try {
        // Чтение зашифрованного файла
        vector<unsigned char> encryptedFileData = readBinaryFile(inputFile);
        if (encryptedFileData.empty()) {
            cerr << "Ошибка: файл пуст" << endl;
            return;
        }

        // Преобразование в строку для парсинга
        string content(reinterpret_cast<char*>(encryptedFileData.data()), encryptedFileData.size());

        // Парсинг метаданных из зашифрованного файла
        size_t method_pos = content.find("METHOD:");
        size_t password_pos = content.find("PASSWORD:");
        size_t size_pos = content.find("ORIGINAL_SIZE:");
        size_t data_pos = content.find("DATA:");

        if (method_pos == string::npos || password_pos == string::npos ||
            size_pos == string::npos || data_pos == string::npos) {
            cerr << "Ошибка: неверный формат зашифрованного файла" << endl;
            return;
        }

        // Извлечение метода шифрования
        size_t method_end = content.find('\n', method_pos);
        string method_str = content.substr(method_pos + 7, method_end - method_pos - 7);
        int method = stoi(method_str);

        // Извлечение пароля
        size_t password_end = content.find('\n', password_pos);
        string password = content.substr(password_pos + 9, password_end - password_pos - 9);

        // Извлечение исходного размера
        size_t size_end = content.find('\n', size_pos);
        size_t original_size = stoull(content.substr(size_pos + 14, size_end - size_pos - 14));

        // Извлечение зашифрованных данных
        string encrypted_data = content.substr(data_pos + 5);

        cout << "Метод дешифрования: " << method << endl;
        cout << "Размер зашифрованных данных: " << encrypted_data.size() << " байт" << endl;
        cout << "Ожидаемый исходный размер: " << original_size << " байт" << endl;
        cout << "Дешифрование..." << endl;

        char* result_c = nullptr;

        // Вызов соответствующего метода дешифрования
        switch (method) {
        case 1: {
            cout << "Метод: Простая табличная перестановка" << endl;
            result_c = SimpleTransposition_DecryptAuto(encrypted_data.c_str(), password.c_str());
            break;
        }
        case 2: {
            cout << "Метод: Шифр Гронсфельда" << endl;
            result_c = Gronsfeld_DecryptAuto(encrypted_data.c_str(), password.c_str());
            break;
        }
        case 3: {
            cout << "Метод: Квадрат Полибия" << endl;
            result_c = Polybius_DecryptAuto(encrypted_data.c_str(), password.c_str());
            break;
        }
        }

        if (result_c) {
            // Декодирование из текстового формата обратно в бинарные данные
            vector<unsigned char> decoded_data = simpleDecode(string(result_c));

            // Обрезка до исходного размера (удаление padding)
            if (decoded_data.size() > original_size) {
                decoded_data.resize(original_size);
            }

            // Запись расшифрованного файла
            writeBinaryFile(outputFile, decoded_data);

            cout << "Файл успешно расшифрован!" << endl;
            cout << "Зашифрованный размер: " << encrypted_data.size() << " байт" << endl;
            cout << "Расшифрованный размер: " << decoded_data.size() << " байт" << endl;

            Crypto_FreeString(result_c);
        }
        else {
            // Обработка ошибки дешифрования
            char* error = Crypto_GetLastError();
            cerr << "Ошибка дешифрования: " << (error ? error : "Unknown error") << endl;
            if (error) Crypto_FreeString(error);
        }
    }
    catch (const exception& e) {
        cerr << "Ошибка при дешифровании: " << e.what() << endl;
    }
}

// Функция для ввода текста и сохранения в файл
void inputTextToFile() {
    string filename = inputString("Введите имя файла для сохранения: ", false);

    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка создания файла: " << filename << endl;
        return;
    }

    cout << "Введите текст (для завершения введите пустую строку):" << endl;
    string line;
    while (true) {
        getline(cin, line);
        if (line.empty()) {
            break;
        }
        file << line << endl;
    }

    file.close();
    cout << "Текст успешно сохранен в файл: " << filename << endl;
}

// Главная функция программы
int main() {
    setlocale(LC_ALL, "Russian");

    cout << "=== Программа шифрования ===" << endl;

    while (true) {
        cout << "\nВыберите действие:" << endl;
        cout << "1. Ввод текста и сохранение в файл" << endl;
        cout << "2. Шифрование файла" << endl;
        cout << "3. Дешифрование файла" << endl;
        cout << "4. Выход" << endl;

        int choice;
        cout << "> ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите число от 1 до 4" << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice < 1 || choice > 4) {
            cout << "Ошибка: введите число от 1 до 4" << endl;
            continue;
        }

        switch (choice) {
        case 1:
            inputTextToFile();
            break;
        case 2:
            encryptFile();
            break;
        case 3:
            decryptFile();
            break;
        case 4:
            cout << "Выход из программы." << endl;
            return 0;
        default:
            cout << "Неверный выбор! Попробуйте снова." << endl;
        }
    }

    return 0;
}