#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <random>
#include <numeric>

#include "simple_replacement.h"

using namespace std;

extern "C" vector<unsigned char> generateKeyFromPassword(const string& pass) {
    // Простое хеширование пароля в seed
    uint64_t seed = 0;

    for (char c : pass) {
        seed = seed * 31 + static_cast<unsigned char>(c);
    }

    // Генератор
    mt19937_64 rng(seed);

    // Базовый алфавит байтов
    vector<unsigned char> key(256);
    iota(key.begin(), key.end(), 0);

    // Перемешивание = генерация ключа
    shuffle(key.begin(), key.end(), rng);

    return key;
}

extern "C" vector<unsigned char> makeReverseKey(const vector<unsigned char>& key) {
    vector<unsigned char> reverseKey(256);

    for (int i = 0; i < 256; ++i) {
        reverseKey[key[i]] = static_cast<unsigned char>(i);
    }

    return reverseKey;
}

// Шифрование / дешифрование
extern "C" void simple_replacement(const string& inFile, const string& outFile, 
    const string& keyFile, int encrypt) {

    // Генерируем ключ из пароля
    vector<unsigned char> key = generateKeyFromPassword(keyFile);

    // Для дешифрования нужен обратный ключ
    vector<unsigned char> reverseKey = makeReverseKey(key);

    ifstream in(inFile, ios::binary);
    ofstream out(outFile, ios::binary);
    
    ofstream outNumbers(outFile + "_numbers.txt");
    ofstream outkeyrev("keys.txt"); 
    ofstream outkey("revKey.txt"); 
    
    ///-------------------------------------------
    for (size_t i = 0; i < key.size(); ++i) {
        outkey << static_cast<int>(key[i]);

        if (i != key.size() - 1)
            outkey << " ";
    } 
    for (size_t i = 0; i < reverseKey.size(); ++i) {
        outkeyrev << static_cast<int>(reverseKey[i]);

        if (i != reverseKey.size() - 1)
            outkeyrev << " ";
    }
    ///-------------------------------------------
    
    cout << endl << endl; 
    if (!in || !out)
        throw runtime_error("Ошибка открытия файла");

    char byte;
    bool first = true;

    while (in.get(byte)) {
        unsigned char b = static_cast<unsigned char>(byte);

        unsigned char r;

        if (encrypt == 1)
            r = key[b];
        else
            r = reverseKey[b];

        out.put(static_cast<char>(r));
        
        if (!first)
            outNumbers << " ";

        outNumbers << static_cast<int>(r);
        first = false;
    }
}



// Преобразование ключа в вектор байт
/*
extern "C" vector<unsigned char> loadKeyFromFile(const string& keyFile) {
    ifstream in(keyFile, ios::binary);
    if (!in) throw runtime_error("Не удалось открыть файл ключа: " + keyFile);

    vector<unsigned char> key((istreambuf_iterator<char>(in)), {});
    if (key.empty()) throw runtime_error("Файл ключа пустой: " + keyFile);

    return key;
}

// Шифрование / дешифрование
extern "C" void simple_replacement(const string& inFile, const string& outFile, 
    const string& keyFile, int encrypt) {
    
    vector<unsigned char> key = loadKeyFromFile(keyFile);
    ifstream in(inFile, ios::binary);
    if (!in) throw runtime_error("Ошибка открытия файла");

    ofstream out(outFile, ios::binary);
    if (!out) throw runtime_error("Ошибка открытия файла");

    char byte;
    size_t idx = 0;
    while (in.get(byte)) {
        unsigned char b = static_cast<unsigned char>(byte);
        unsigned char k = key[idx % key.size()];
        //unsigned char r = b + k; // простая замена: прибавляем байт ключа
        unsigned char r =
            (encrypt == 1) ? ((b + k) % 256) :
            (encrypt == 2) ? ((b - k + 256) % 256) :
            
        out.put(static_cast<char>(r));
        idx++;
    }*/
