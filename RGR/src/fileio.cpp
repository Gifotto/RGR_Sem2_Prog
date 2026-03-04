#include "fileio.h"
#include <fstream>
#include <iostream>
#include <random>

using namespace std;

vector<unsigned char> readBinaryFile(const string& filename) {
	ifstream in(filename, ios::binary);
	if (!in) 
        throw runtime_error("Ошибка открытия файла " + filename);
	return vector<unsigned char>((istreambuf_iterator<char>(in)), {});
}

void writeBinaryFile(const string& filename, const vector<unsigned char>& data) {
	ofstream out(filename, ios::binary);
	if (!out) 
        throw runtime_error("Ошибка записи файла " + filename);
	out.write((char*)data.data(), data.size());
}

void generateKeyFile(const string& filename) {
    // Используем random_device для получения случайного seed
    random_device rd;
    uint64_t seed = rd();

    // Инициализация генератора с seed
    mt19937_64 rng(seed);
    uniform_int_distribution<int> dist(0, 255);

    ofstream out(filename, ios::binary);
    if (!out) {
        throw runtime_error("Ошибка открытия файла " + filename);
    }

    for (int i = 0; i < 256; ++i) {
        unsigned char b = static_cast<unsigned char>(dist(rng));
        out.put(b);
    }

    cout << "Ключ создан в файле: " << filename << endl;
}