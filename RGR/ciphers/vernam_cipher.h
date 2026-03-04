#pragma once
#include <string>
#include <iostream>

//using namespace std;

// Функция для шифрования/дешифровки файла с помощью XOR
#ifdef __cplusplus
extern "C" {
#endif

	void vernam_shifr(const std::string& input, const std::string& output, const std::string& key, int encrypt);

#ifdef __cplusplus
}
#endif
