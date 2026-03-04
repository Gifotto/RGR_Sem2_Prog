#include <fstream>
#include <vector>
#include <iostream>
#include <algorithm>
#include <random>

#include "table_cipher.h"

using namespace std;

extern "C" void table_cipher(const string& inputFile,
                 const string& outputFile,
                 const string& keyWord,
                 int encryptFlag)
{
    
    ifstream in(inputFile, ios::binary);
    ofstream out(outputFile, ios::binary);

    if (!in) {
        throw runtime_error("Ошибка открытия файла");
    }
    if (!out) {
        throw runtime_error("Ошибка открытия файла");
    }

    // Формируем порядок столбцов
    vector<pair<char,int>> pairs;
    pairs.reserve(keyWord.size());

    for (size_t i = 0; i < keyWord.size(); ++i) {
        char lower = static_cast<char>(
            tolower(static_cast<unsigned char>(keyWord[i]))
        );
        pairs.push_back({lower, static_cast<int>(i)});
    }

    stable_sort(pairs.begin(), pairs.end(),
        [](const auto& a, const auto& b){
            return a.first < b.first;
        });

    vector<int> order;
    order.reserve(keyWord.size());
    for (const auto& p : pairs) {
        order.push_back(p.second);
    }

    int cols = static_cast<int>(keyWord.size());

    // -------- ЧТЕНИЕ ВСЕГО ФАЙЛА --------
    string text((istreambuf_iterator<char>(in)), {});

    // -------- ШИФРОВАНИЕ --------
    if (encryptFlag == 1) {
        int rows = static_cast<int>((text.size() + cols - 1) / cols);

        vector<string> table(rows, string(cols, 'X'));

        for (size_t i = 0; i < text.size(); ++i) {
            int r = static_cast<int>(i) / cols;
            int c = static_cast<int>(i) % cols;
            table[r][c] = text[i];
        }

        string result;
        result.reserve(rows * cols);

        for (int colIndex : order) {
            for (int r = 0; r < rows; ++r) {
                result.push_back(table[r][colIndex]);
            }
        }

        out.write(result.data(), result.size());
        return;
    }

    // -------- ДЕШИФРОВАНИЕ --------
    if (cols == 0 || text.empty() || text.size() % cols != 0) {
        throw invalid_argument(
            "Длина зашифрованного текста должна делиться на длину ключа"
        );
    }

    int rows = static_cast<int>(text.size()) / cols;

    vector<string> table(rows, string(cols, 'X'));

    size_t pos = 0;
    for (int colIndex : order) {
        for (int r = 0; r < rows; ++r) {
            table[r][colIndex] = text[pos++];
        }
    }

    string result;
    result.reserve(text.size());

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            result.push_back(table[r][c]);
        }
    }

    while (!result.empty() && result.back() == 'X') {
        result.pop_back();
    }

    out.write(result.data(), result.size());
}