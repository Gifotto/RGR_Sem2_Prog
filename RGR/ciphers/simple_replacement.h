#pragma once
#include <string>
#include <iostream>

//using namespace std;

#ifdef __cplusplus
extern "C" {
#endif

    std::vector<unsigned char> generateKeyFromPassword(const std::string& pass);
    std::vector<unsigned char> makeReverseKey(const std::vector<unsigned char>& key);
    void simple_replacement(const std::string& inFile, const std::string& outFile, 
    const std::string& keyFile, int encrypt);
    /*
    // Преобразование ключа в вектор байт
    std::vector<unsigned char> loadKeyFromFile(const std::string& keyFile);

    // Шифрование / дешифрование
    void simple_replacement(const std::string& inFile, const std::string& outFile,
        const std::string& keyFile, int encrypt);
*/
#ifdef __cplusplus
}
#endif