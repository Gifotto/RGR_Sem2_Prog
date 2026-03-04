#pragma once
#include <string>
#include <vector>

std::vector<unsigned char> readBinaryFile(const std::string& filename);
void writeBinaryFile(const std::string& filename, const std::vector<unsigned char>& data);
void generateKeyFile(const std::string& filename);
