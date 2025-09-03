
#include "stdafx.h"
#include "SuperProtectedString.h"

//SuperProtectedString::SuperProtectedString(StringType type) : currentType(type) {
//    // Khởi tạo chuỗi URL_MAIN
//    strings[URL_MAIN].keys = encryptionKeys[URL_MAIN];
//    strings[URL_MAIN].length = 29;
//    strings[URL_MAIN].builders.push_back([]() { return 'h' ^ encryptionKeys[URL_MAIN][0]; });
//    strings[URL_MAIN].builders.push_back([]() { return 't' ^ encryptionKeys[URL_MAIN][1]; });
//    strings[URL_MAIN].builders.push_back([]() { return 't' ^ encryptionKeys[URL_MAIN][2]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'p' ^ encryptionKeys[URL_MAIN][3]; });
//    strings[URL_MAIN].builders.push_back([]() { return 's' ^ encryptionKeys[URL_MAIN][4]; });
//    strings[URL_MAIN].builders.push_back([]() { return ':' ^ encryptionKeys[URL_MAIN][5]; });
//    strings[URL_MAIN].builders.push_back([]() { return '/' ^ encryptionKeys[URL_MAIN][6]; });
//    strings[URL_MAIN].builders.push_back([]() { return '/' ^ encryptionKeys[URL_MAIN][7]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'm' ^ encryptionKeys[URL_MAIN][8]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'u' ^ encryptionKeys[URL_MAIN][9]; });
//    strings[URL_MAIN].builders.push_back([]() { return '-' ^ encryptionKeys[URL_MAIN][10]; });
//    strings[URL_MAIN].builders.push_back([]() { return 't' ^ encryptionKeys[URL_MAIN][11]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'u' ^ encryptionKeys[URL_MAIN][12]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'e' ^ encryptionKeys[URL_MAIN][13]; });
//    strings[URL_MAIN].builders.push_back([]() { return '.' ^ encryptionKeys[URL_MAIN][14]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'c' ^ encryptionKeys[URL_MAIN][15]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'o' ^ encryptionKeys[URL_MAIN][16]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'm' ^ encryptionKeys[URL_MAIN][17]; });
//    strings[URL_MAIN].builders.push_back([]() { return '/' ^ encryptionKeys[URL_MAIN][18]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'm' ^ encryptionKeys[URL_MAIN][19]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'u' ^ encryptionKeys[URL_MAIN][20]; });
//    strings[URL_MAIN].builders.push_back([]() { return '-' ^ encryptionKeys[URL_MAIN][21]; });
//    strings[URL_MAIN].builders.push_back([]() { return 't' ^ encryptionKeys[URL_MAIN][22]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'u' ^ encryptionKeys[URL_MAIN][23]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'e' ^ encryptionKeys[URL_MAIN][24]; });
//    strings[URL_MAIN].builders.push_back([]() { return '.' ^ encryptionKeys[URL_MAIN][25]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'o' ^ encryptionKeys[URL_MAIN][26]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'z' ^ encryptionKeys[URL_MAIN][27]; });
//    strings[URL_MAIN].builders.push_back([]() { return 't' ^ encryptionKeys[URL_MAIN][28]; });
//    
//    // ... (thêm tất cả các ký tự của URL_MAIN)
//
//    // Khởi tạo chuỗi URL_BACKUP
//    strings[URL_BACKUP].keys = encryptionKeys[URL_BACKUP];
//    strings[URL_BACKUP].length = 29; // Độ dài của URL_BACKUP
//    strings[URL_MAIN].builders.push_back([]() { return 'h' ^ encryptionKeys[URL_MAIN][0]; });
//    strings[URL_MAIN].builders.push_back([]() { return 't' ^ encryptionKeys[URL_MAIN][1]; });
//    strings[URL_MAIN].builders.push_back([]() { return 't' ^ encryptionKeys[URL_MAIN][2]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'p' ^ encryptionKeys[URL_MAIN][3]; });
//    strings[URL_MAIN].builders.push_back([]() { return 's' ^ encryptionKeys[URL_MAIN][4]; });
//    strings[URL_MAIN].builders.push_back([]() { return ':' ^ encryptionKeys[URL_MAIN][5]; });
//    strings[URL_MAIN].builders.push_back([]() { return '/' ^ encryptionKeys[URL_MAIN][6]; });
//    strings[URL_MAIN].builders.push_back([]() { return '/' ^ encryptionKeys[URL_MAIN][7]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'm' ^ encryptionKeys[URL_MAIN][8]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'u' ^ encryptionKeys[URL_MAIN][9]; });
//    strings[URL_MAIN].builders.push_back([]() { return '-' ^ encryptionKeys[URL_MAIN][10]; });
//    strings[URL_MAIN].builders.push_back([]() { return 't' ^ encryptionKeys[URL_MAIN][11]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'u' ^ encryptionKeys[URL_MAIN][12]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'e' ^ encryptionKeys[URL_MAIN][13]; });
//    strings[URL_MAIN].builders.push_back([]() { return '.' ^ encryptionKeys[URL_MAIN][14]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'c' ^ encryptionKeys[URL_MAIN][15]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'o' ^ encryptionKeys[URL_MAIN][16]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'm' ^ encryptionKeys[URL_MAIN][17]; });
//    strings[URL_MAIN].builders.push_back([]() { return '/' ^ encryptionKeys[URL_MAIN][18]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'q' ^ encryptionKeys[URL_MAIN][19]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'r' ^ encryptionKeys[URL_MAIN][20]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'c' ^ encryptionKeys[URL_MAIN][21]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'o' ^ encryptionKeys[URL_MAIN][22]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'd' ^ encryptionKeys[URL_MAIN][23]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'e' ^ encryptionKeys[URL_MAIN][24]; });
//    strings[URL_MAIN].builders.push_back([]() { return '.' ^ encryptionKeys[URL_MAIN][25]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'o' ^ encryptionKeys[URL_MAIN][26]; });
//    strings[URL_MAIN].builders.push_back([]() { return 'z' ^ encryptionKeys[URL_MAIN][27]; });
//    strings[URL_MAIN].builders.push_back([]() { return 't' ^ encryptionKeys[URL_MAIN][28]; });
//    // ... (thêm tất cả các ký tự của URL_BACKUP)
//
//    // Khởi tạo chuỗi LICENSE_KEY
//    strings[LICENSE_KEY].keys = encryptionKeys[LICENSE_KEY];
//    strings[LICENSE_KEY].length = 2; // Độ dài của LICENSE_KEY
//    strings[LICENSE_KEY].builders.push_back([]() { return 'M' ^ encryptionKeys[LICENSE_KEY][0]; });
//    strings[LICENSE_KEY].builders.push_back([]() { return 'U' ^ encryptionKeys[LICENSE_KEY][1]; });
//    // ... (thêm tất cả các ký tự của LICENSE_KEY)
//}
//
//void SuperProtectedString::setStringType(StringType type) {
//    currentType = type;
//}
//
//std::string SuperProtectedString::decrypt() const {
//    std::string result;
//    const StringData& current = strings[currentType];
//
//    for (size_t i = 0; i < current.length; ++i) {
//        result += current.builders[i]() ^ current.keys[i];
//    }
//    return result;
//}

//// Khóa mã hóa
//const char SuperProtectedString::encryptionKeys[3][29] = {
//    // URL_MAIN
//    {
//        0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0,
//        0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
//        0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x10,
//        0x20, 0x30, 0x40, 0x50, 0x60
//    },
//    // URL_BACKUP
//    {
//        0x21, 0x43, 0x65, 0x87, 0xA9, 0xCB, 0xED, 0x0F,
//        0x12, 0x23, 0x34, 0x45, 0x56, 0x67, 0x78, 0x89,
//        0x9A, 0xAB, 0xBC, 0xCD, 0xDE, 0xEF, 0xF1, 0x01,
//        0x02, 0x03, 0x04, 0x05, 0x06
//    },
//    // LICENSE_KEY
//    {
//        0xA1, 0xB2, 0xC3, 0xD4, 0xE5, 0xF6, 0x07, 0x18,
//        0x29, 0x3A, 0x4B, 0x5C, 0x6D, 0x7E, 0x8F, 0x90,
//        0xA1, 0xB2, 0xC3, 0xD4, 0xE5, 0xF6, 0x07, 0x18,
//        0x29, 0x3A, 0x4B, 0x5C, 0x6D
//    }
//};
//
//// Chuỗi gốc
//const char* SuperProtectedString::originalStrings[3] = {
//    "https://mu-tue.com/mu-tue.ozt",
//    "https://mu-tue.com/qrcode.ozt",
//    "MU-TUE-LICENSE-2025"
//};
//
//// Độ dài chuỗi
//const size_t SuperProtectedString::stringLengths[3] = {
//    29,  // URL_MAIN
//    29,  // URL_BACKUP
//    18   // LICENSE_KEY
//};
//
//SuperProtectedString::SuperProtectedString() : currentType(URL_MAIN) {}
//
//void SuperProtectedString::setStringType(StringType type) {
//    currentType = type;
//}
//
//std::string SuperProtectedString::decrypt() const {
//    std::string result;
//    size_t len = stringLengths[currentType];
//
//    for (size_t i = 0; i < len; ++i) {
//        char encryptedChar = originalStrings[currentType][i] ^ encryptionKeys[currentType][i];
//        result += encryptedChar;
//    }
//
//    return result;
//}

#include "SuperProtectedString.h"

// Khóa mã hóa
const char SuperProtectedString::encryptionKeys[3][29] = {
    // URL_MAIN
    {
        0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0,
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
        0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x10,
        0x20, 0x30, 0x40, 0x50, 0x60
    },
    // URL_BACKUP
    {
        0x21, 0x43, 0x65, 0x87, 0xA9, 0xCB, 0xED, 0x0F,
        0x12, 0x23, 0x34, 0x45, 0x56, 0x67, 0x78, 0x89,
        0x9A, 0xAB, 0xBC, 0xCD, 0xDE, 0xEF, 0xF1, 0x01,
        0x02, 0x03, 0x04, 0x05, 0x06
    },
    // LICENSE_KEY
    {
        0xA1, 0xB2, 0xC3, 0xD4, 0xE5, 0xF6, 0x07, 0x18,
        0x29, 0x3A, 0x4B, 0x5C, 0x6D, 0x7E, 0x8F, 0x90,
        0xA1, 0xB2, 0xC3, 0xD4, 0xE5, 0xF6, 0x07, 0x18,
        0x29, 0x3A, 0x4B, 0x5C, 0x6D
    }
};

// Chuỗi ĐÃ MÃ HÓA (tính toán trước)
const char SuperProtectedString::encryptedStrings[3][29] = {
    // URL_MAIN đã mã hóa (https://mu-tue.com/mu-tue.ozt)
    {
        'h' ^ 0x12, 't' ^ 0x34, 't' ^ 0x56, 'p' ^ 0x78, 's' ^ 0x9A, ':' ^ 0xBC, '/' ^ 0xDE, '/' ^ 0xF0,
        'm' ^ 0x11, 'u' ^ 0x22, '-' ^ 0x33, 't' ^ 0x44, 'u' ^ 0x55, 'e' ^ 0x66, '.' ^ 0x77, 'c' ^ 0x88,
        'o' ^ 0x99, 'm' ^ 0xAA, '/' ^ 0xBB, 'm' ^ 0xCC, 'u' ^ 0xDD, '-' ^ 0xEE, 't' ^ 0xFF, 'u' ^ 0x10,
        'e' ^ 0x20, '.' ^ 0x30, 'o' ^ 0x40, 'z' ^ 0x50, 't' ^ 0x60
    },
    // URL_BACKUP đã mã hóa (https://mu-tue.com/qrcode.ozt)
    {
        'h' ^ 0x21, 't' ^ 0x43, 't' ^ 0x65, 'p' ^ 0x87, 's' ^ 0xA9, ':' ^ 0xCB, '/' ^ 0xED, '/' ^ 0x0F,
        'm' ^ 0x12, 'u' ^ 0x23, '-' ^ 0x34, 't' ^ 0x45, 'u' ^ 0x56, 'e' ^ 0x67, '.' ^ 0x78, 'c' ^ 0x89,
        'o' ^ 0x9A, 'm' ^ 0xAB, '/' ^ 0xBC, 'q' ^ 0xCD, 'r' ^ 0xDE, 'c' ^ 0xEF, 'o' ^ 0xF1, 'd' ^ 0x01,
        'e' ^ 0x02, '.' ^ 0x03, 'o' ^ 0x04, 'z' ^ 0x05, 't' ^ 0x06
    },
    // LICENSE_KEY đã mã hóa (MU-TUE-LICENSE-2025)
    {
        'M' ^ 0xA1, 'U' ^ 0xB2, '-' ^ 0xC3, 'T' ^ 0xD4, 'U' ^ 0xE5, 'E' ^ 0xF6, '-' ^ 0x07, 'L' ^ 0x18,
        'I' ^ 0x29, 'C' ^ 0x3A, 'E' ^ 0x4B, 'N' ^ 0x5C, 'S' ^ 0x6D, 'E' ^ 0x7E, '-' ^ 0x8F, '2' ^ 0x90,
        '0' ^ 0xA1, '2' ^ 0xB2, '5' ^ 0xC3, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0
    }
};

// Độ dài chuỗi
const size_t SuperProtectedString::stringLengths[3] = {
    29,  // URL_MAIN
    29,  // URL_BACKUP
    18   // LICENSE_KEY
};

std::string SuperProtectedString::decrypt() const {
    std::string result;
    size_t len = stringLengths[currentType];

    for (size_t i = 0; i < len; ++i) {
        // Giải mã bằng cách XOR lại với cùng khóa
        result += encryptedStrings[currentType][i] ^ encryptionKeys[currentType][i];
    }

    return result;
}