#pragma once
#include <string>
#include <iostream>

//using namespace std;

#ifdef __cplusplus
extern "C" {
#endif

    //std::vector<unsigned char> makeTableFromKey(const std::vector<unsigned char>& key);
    void table_cipher(const std::string& input, const std::string& output,
        const std::string& keyFile, int encrypt);

#ifdef __cplusplus
}
#endif