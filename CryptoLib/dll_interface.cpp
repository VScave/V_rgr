#include "dll_interface.h"
#include "gronsfeld.h"
#include "simple_transposition.h"
#include "polybius_square.h"

#include <string>
#include <exception>
#include <new>
#include <cstring>

using namespace std;

// Хранение последней ошибки для каждого потока
static thread_local string tls_last_error;

static void set_last_error(const string& s) {
    tls_last_error = s;
}

// Создание копии строки в динамической памяти (для возврата в C-код)
static char* strdup_new(const string& s) {
    char* out = new char[s.size() + 1];
    memcpy(out, s.data(), s.size());
    out[s.size()] = '\0';
    return out;
}

extern "C" {

// Реализации C-интерфейсов для всех методов шифрования
// Каждая функция оборачивает соответствующий C++ метод и обрабатывает исключения

char* Gronsfeld_Encrypt(const char* text, const char* key) {
    try {
        string res = Gronsfeld::encrypt(string(text ? text : ""), string(key ? key : ""));
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in Gronsfeld_Encrypt");
        return nullptr;
    }
}

char* Gronsfeld_Decrypt(const char* text, const char* key) {
    try {
        string res = Gronsfeld::decrypt(string(text ? text : ""), string(key ? key : ""));
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in Gronsfeld_Decrypt");
        return nullptr;
    }
}

char* Gronsfeld_GenerateKey() {
    try {
        string k = Gronsfeld::generateRandomKey();
        return strdup_new(k);
    } catch (const exception& e) {
        set_last_error(e.what());
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in Gronsfeld_GenerateKey");
        return nullptr;
    }
}

char* Gronsfeld_EncryptAuto(const char* text, char** out_password) {
    try {
        string pwd;
        string res = Gronsfeld::encryptAuto(string(text ? text : ""), pwd);
        if (out_password) *out_password = strdup_new(pwd);
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        if (out_password) *out_password = nullptr;
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in Gronsfeld_EncryptAuto");
        if (out_password) *out_password = nullptr;
        return nullptr;
    }
}

char* Gronsfeld_DecryptAuto(const char* text, const char* password) {
    try {
        string res = Gronsfeld::decryptAuto(string(text ? text : ""), string(password ? password : ""));
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in Gronsfeld_DecryptAuto");
        return nullptr;
    }
}

char* SimpleTransposition_Encrypt(const char* text, int rows, int cols) {
    try {
        string res = SimpleTransposition::encrypt(string(text ? text : ""), rows, cols);
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in SimpleTransposition_Encrypt");
        return nullptr;
    }
}

char* SimpleTransposition_Decrypt(const char* text, int rows, int cols) {
    try {
        string res = SimpleTransposition::decrypt(string(text ? text : ""), rows, cols);
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in SimpleTransposition_Decrypt");
        return nullptr;
    }
}

char* SimpleTransposition_EncryptAuto(const char* text, char** out_password) {
    try {
        string pwd;
        string res = SimpleTransposition::encryptAuto(string(text ? text : ""), pwd);
        if (out_password) *out_password = strdup_new(pwd);
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        if (out_password) *out_password = nullptr;
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in SimpleTransposition_EncryptAuto");
        if (out_password) *out_password = nullptr;
        return nullptr;
    }
}

char* SimpleTransposition_DecryptAuto(const char* text, const char* password) {
    try {
        string res = SimpleTransposition::decryptAuto(string(text ? text : ""), string(password ? password : ""));
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in SimpleTransposition_DecryptAuto");
        return nullptr;
    }
}

char* Polybius_Encrypt(const char* text) {
    try {
        string res = PolybiusSquare::encrypt(string(text ? text : ""));
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in Polybius_Encrypt");
        return nullptr;
    }
}

char* Polybius_Decrypt(const char* text) {
    try {
        string res = PolybiusSquare::decrypt(string(text ? text : ""));
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in Polybius_Decrypt");
        return nullptr;
    }
}

char* Polybius_EncryptAuto(const char* text, char** out_password) {
    try {
        string pwd;
        string res = PolybiusSquare::encryptAuto(string(text ? text : ""), pwd);
        if (out_password) *out_password = strdup_new(pwd);
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        if (out_password) *out_password = nullptr;
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in Polybius_EncryptAuto");
        if (out_password) *out_password = nullptr;
        return nullptr;
    }
}

char* Polybius_DecryptAuto(const char* text, const char* password) {
    try {
        string res = PolybiusSquare::decryptAuto(string(text ? text : ""), string(password ? password : ""));
        return strdup_new(res);
    } catch (const exception& e) {
        set_last_error(e.what());
        return nullptr;
    } catch (...) {
        set_last_error("Unknown error in Polybius_DecryptAuto");
        return nullptr;
    }
}

// Освобождение памяти, выделенной для строк
void Crypto_FreeString(char* s) {
    if (s) delete[] s;
}

// Получение текста последней ошибки
char* Crypto_GetLastError() {
    if (tls_last_error.empty()) return nullptr;
    return strdup_new(tls_last_error);
}

}