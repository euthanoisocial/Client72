#pragma once
// SuperProtectedString.h
#pragma once
#include <vector>
#include <functional>

class SuperProtectedString {
    std::vector<std::function<char()>> builders;

    // Chỉ khai báo trong class
    static const char encryptionKeysArray[29];
    static const std::vector<char> encryptionKeys;

public:
    SuperProtectedString();
    std::string decrypt() const;
};