
#include "stdafx.h"
#include <vector>
#include <functional>

// SuperProtectedString.cpp
#include "SuperProtectedString.h"

// Định nghĩa các biến static DUY NHẤT trong .cpp
const char SuperProtectedString::encryptionKeysArray[29] = {
    0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0,
    0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
    0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x10,
    0x20, 0x30, 0x40, 0x50, 0x60
};

const std::vector<char> SuperProtectedString::encryptionKeys(
    SuperProtectedString::encryptionKeysArray,
    SuperProtectedString::encryptionKeysArray + 29
);

SuperProtectedString::SuperProtectedString() {
    // Mã hóa từng ký tự
    builders.push_back([]() { return 'h' ^ encryptionKeysArray[0]; });
    builders.push_back([]() { return 't' ^ encryptionKeysArray[1]; });
    builders.push_back([]() { return 't' ^ encryptionKeysArray[2]; });
    builders.push_back([]() { return 'p' ^ encryptionKeysArray[3]; });
    builders.push_back([]() { return 's' ^ encryptionKeysArray[4]; });
    builders.push_back([]() { return ':' ^ encryptionKeysArray[5]; });
    builders.push_back([]() { return '/' ^ encryptionKeysArray[6]; });
    builders.push_back([]() { return '/' ^ encryptionKeysArray[7]; });
    builders.push_back([]() { return 'm' ^ encryptionKeysArray[8]; });
    builders.push_back([]() { return 'u' ^ encryptionKeysArray[9]; });
    builders.push_back([]() { return '-' ^ encryptionKeysArray[10]; });
    builders.push_back([]() { return 't' ^ encryptionKeysArray[11]; });
    builders.push_back([]() { return 'u' ^ encryptionKeysArray[12]; });
    builders.push_back([]() { return 'e' ^ encryptionKeysArray[13]; });
    builders.push_back([]() { return '.' ^ encryptionKeysArray[14]; });
    builders.push_back([]() { return 'c' ^ encryptionKeysArray[15]; });
    builders.push_back([]() { return 'o' ^ encryptionKeysArray[16]; });
    builders.push_back([]() { return 'm' ^ encryptionKeysArray[17]; });
    builders.push_back([]() { return '/' ^ encryptionKeysArray[18]; });
    builders.push_back([]() { return 'm' ^ encryptionKeysArray[19]; });
    builders.push_back([]() { return 'u' ^ encryptionKeysArray[20]; });
    builders.push_back([]() { return '-' ^ encryptionKeysArray[21]; });
    builders.push_back([]() { return 't' ^ encryptionKeysArray[22]; });
    builders.push_back([]() { return 'u' ^ encryptionKeysArray[23]; });
    builders.push_back([]() { return 'e' ^ encryptionKeysArray[24]; });
    builders.push_back([]() { return '.' ^ encryptionKeysArray[25]; });
    builders.push_back([]() { return 'o' ^ encryptionKeysArray[26]; });
    builders.push_back([]() { return 'z' ^ encryptionKeysArray[27]; });
    builders.push_back([]() { return 't' ^ encryptionKeysArray[28]; });
}

std::string SuperProtectedString::decrypt() const {
    std::string result;
    for (size_t i = 0; i < builders.size(); ++i) {
        result += builders[i]() ^ encryptionKeysArray[i];
    }
    return result;
}

//// Khởi tạo mảng khóa (C++03 style)
//const char SuperProtectedString::encryptionKeysArray[29] = {
//    0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0,
//    0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
//    0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x10,
//    0x20, 0x30, 0x40, 0x50, 0x60
//};
//
//// Khởi tạo vector từ mảng (nếu vẫn cần dùng vector)
//const std::vector<char> SuperProtectedString::encryptionKeys(
//    SuperProtectedString::encryptionKeysArray,
//    SuperProtectedString::encryptionKeysArray + 29
//);
                                                                          