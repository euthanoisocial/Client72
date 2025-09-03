#pragma once
#include <vector>
#include <string>

//class SuperProtectedString {
//public:
//    enum StringType {
//        URL_MAIN = 0,
//        URL_BACKUP = 1,
//        LICENSE_KEY = 2
//    };
//
//    SuperProtectedString();
//    void setStringType(StringType type);
//    std::string decrypt() const;
//
//private:
//    StringType currentType;
//    static const char encryptionKeys[3][29];
//    static const char* originalStrings[3];
//    static const size_t stringLengths[3];
//};
#pragma once
#include <vector>
#include <string>

class SuperProtectedString {
public:
    enum StringType { URL_MAIN, URL_BACKUP, LICENSE_KEY };

private:
    StringType currentType;

    // Khóa mã hóa (private)
    static const char encryptionKeys[3][29];

    // Chuỗi đã mã hóa (không phải chuỗi gốc)
    static const char encryptedStrings[3][29];

    // Độ dài chuỗi
    static const size_t stringLengths[3];

public:
    SuperProtectedString() : currentType(URL_MAIN) {}

    void setStringType(StringType type) { currentType = type; }

    std::string decrypt() const;
};