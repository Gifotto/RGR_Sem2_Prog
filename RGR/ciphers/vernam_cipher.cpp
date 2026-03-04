#include <fstream>
#include <vector>

#include "vernam_cipher.h"

using namespace std;

// Функция для шифрования/дешифровки файла с помощью XOR
extern "C" void vernam_shifr(const string& input, const string& output, const string& key, int encrypt) {
    ifstream in(input, ios::binary);   // Открываем входной файл в бинарном режиме
    ofstream out(output, ios::binary);  // Открываем выходной файл в бинарном режиме
    ifstream kf(key, ios::binary);      // Открываем файл с ключом

    if (!in || !out || !kf)             // Проверка успешного открытия файлов
        throw runtime_error("Ошибка открытия файла");

    // Загружаем ключ полностью в вектор байтов
    vector<unsigned char> keyData((istreambuf_iterator<char>(kf)), {});

    if (keyData.empty())                 // Проверка на пустой ключ
        throw runtime_error("Файл ключа пустой");

    unsigned char c;
    size_t i = 0;
    while (in.read((char*)&c, 1)) {      // Читаем входной файл по одному байту
        c = c ^ keyData[i % keyData.size()]; // XOR текущего байта с ключом (циклически)
        out.put(c);                      // Записываем зашифрованный/расшифрованный байт
        i++;                              // Переходим к следующему байту ключа
    }
}
