#ifndef PRESENT_CIPHER_HPP
#define PRESENT_CIPHER_HPP

#include"../MY_STDS.hpp"
/*
// GCC Equivalent
typedef struct __attribute__((__packed__)) NibblePair {
    uint8_t nibble1 : 4;
    uint8_t nibble2 : 4;
} NibblePair;
*/
#pragma pack(1)
typedef struct NibblePair {
    uint8_t nibble1: 4;
    uint8_t nibble2: 4;
} NibblePair;
#pragma pack()
uint8_t substitutionBox[] = {0xC, 0x5, 0x6, 0xB, 0x9, 0x0, 0xA, 0xD, 0x3, 0xE, 0xF, 0x8, 0x4, 0x7, 0x1, 0x2};
uint8_t inverseSubstitutionBox[] = {0x5, 0xE, 0xF, 0x8, 0xC, 0x1, 0x2, 0xD, 0xB, 0x4, 0x6, 0x3, 0x0, 0x7, 0x9, 0xA};
uint8_t permutationBox[] = {
    0, 16, 32, 48, 1, 17, 33, 49, 2, 18, 34, 50, 3, 19, 35, 51, 4, 20, 36, 52, 5, 21, 37, 53, 6, 22, 38, 54, 7, 23, 39,
    55, 8, 24, 40, 56, 9, 25, 41, 57, 10, 26, 42, 58, 11, 27, 43, 59, 12, 28, 44, 60, 13, 29, 45, 61, 14, 30, 46, 62,
    15, 31, 47, 63
};

inline NibblePair *hexStringToNibblePairs(const char *hexString) {
    const auto nibblePairs = static_cast<NibblePair *>(malloc(8 * sizeof(NibblePair)));
    for (int i = 0; i < 8; i++) {
        nibblePairs[i].nibble1 = hexString[2 * i] >= '0' && hexString[2 * i] <= '9'
                                     ? hexString[2 * i] - '0'
                                     : hexString[2 * i] - 'a' + 10;
        nibblePairs[i].nibble2 = hexString[2 * i + 1] >= '0' && hexString[2 * i + 1] <= '9'
                                     ? hexString[2 * i + 1] - '0'
                                     : hexString[2 * i + 1] - 'a' + 10;
    }
    return nibblePairs;
}


inline uint64_t nibblePairsToLong(const NibblePair *nibblePairs) {
    if (nibblePairs == nullptr) {
        return 0;
    }
    uint64_t result = 0;
    for (int i = 0; i < 8; i++) {
        result = result << 4 | (nibblePairs[i].nibble1 & 0xFUL);
        result = result << 4 | nibblePairs[i].nibble2 & 0xFUL;
    }
    return result;
}

inline uint64_t hexStringToLong(const char *hexString) {
    uint64_t result = 0;
    for (int i = 0; i < 16; i++)
        result = result << 4 | (hexString[i] >= '0' && hexString[i] <= '9'
                                    ? hexString[i] - '0'
                                    : hexString[i] - 'a' + 10);
    return result;
}

inline NibblePair *longToNibblePairs(const uint64_t block) {
    const auto nibblePairs = static_cast<NibblePair *>(malloc(8 * sizeof(NibblePair)));
    for (int i = 7; i >= 0; i--) {
        nibblePairs[i].nibble2 = (block >> 2 * (7 - i) * 4) & 0xFLL;
        nibblePairs[i].nibble1 = (block >> (2 * (7 - i) + 1) * 4) & 0xFLL;
    }
    return nibblePairs;
}

inline char *longToHexString(uint64_t block) {
    auto hexString = static_cast<char *>(malloc(17 * sizeof(char)));
    if (!hexString) return nullptr;

    sprintf_s(hexString, 17, "%016I64x", block);

    return hexString;
}

inline uint8_t applySubstitutionBox(uint8_t input) {
    return substitutionBox[input];
}

inline uint8_t applyInverseSubstitutionBox(uint8_t input) {
    return inverseSubstitutionBox[input];
}

inline uint64_t permute(const uint64_t source) {
    uint64_t permutation = 0;
    for (int i = 0; i < 64; i++) {
        const int distance = 63 - i;
        permutation = permutation | (source >> distance & 0x1) << (63 - permutationBox[i]);
    }
    return permutation;
}

inline uint64_t inversePermute(uint64_t source) {
    uint64_t permutation = 0;
    for (int i = 0; i < 64; i++) {
        int distance = 63 - permutationBox[i];
        permutation = (permutation << 1) | ((source >> distance) & 0x1);
    }
    return permutation;
}

inline uint16_t getKeyLow(const char *key) {
    uint16_t keyLow = 0;
    for (int i = 16; i < 20; i++)
        keyLow = keyLow << 4 | (key[i] >= '0' && key[i] <= '9' ? key[i] - '0' : key[i] - 'a' + 10) & 0xF;
    return keyLow;
}

inline uint64_t *generateSubkeys(const char *key) {
    uint64_t keyHigh = hexStringToLong(key);
    uint16_t keyLow = getKeyLow(key);
    const auto subKeys = static_cast<uint64_t *>(malloc(32 * sizeof(uint64_t)));
    subKeys[0] = keyHigh;
    for (int i = 1; i < 32; i++) {
        const uint64_t temp1 = keyHigh;
        const uint64_t temp2 = keyLow;
        keyHigh = keyHigh << 61 | temp2 << 45 | temp1 >> 19;
        keyLow = temp1 >> 3 & 0xFFFF;
        const uint8_t temp = applySubstitutionBox(keyHigh >> 60);
        keyHigh = keyHigh & 0x0FFFFFFFFFFFFFFFLL;
        keyHigh = keyHigh | static_cast<uint64_t>(temp) << 60;
        keyLow = keyLow ^ (i & 0x01) << 15;
        keyHigh = keyHigh ^ i >> 1;
        subKeys[i] = keyHigh;
    }
    return subKeys;
}

inline char *encrypt(const char *plaintext, const char *key) {
    uint64_t *subkeys = generateSubkeys(key);
    uint64_t state = hexStringToLong(plaintext);
    for (int i = 0; i < 31; i++) {
        state = state ^ subkeys[i];
        NibblePair *stateNibbles = longToNibblePairs(state);
        for (int j = 0; j < 8; j++) {
            stateNibbles[j].nibble1 = applySubstitutionBox(stateNibbles[j].nibble1);
            stateNibbles[j].nibble2 = applySubstitutionBox(stateNibbles[j].nibble2);
        }
        state = permute(nibblePairsToLong(stateNibbles));
        free(stateNibbles);
    }
    state = state ^ subkeys[31];
    free(subkeys);
    return longToHexString(state);
}

inline char *decrypt(const char *ciphertext, const char *key) {
    uint64_t *subkeys = generateSubkeys(key);
    uint64_t state = hexStringToLong(ciphertext);
    for (int i = 0; i < 31; i++) {
        state = state ^ subkeys[31 - i];
        state = inversePermute(state);
        NibblePair *stateNibbles = longToNibblePairs(state);
        for (int j = 0; j < 8; j++) {
            stateNibbles[j].nibble1 = applyInverseSubstitutionBox(stateNibbles[j].nibble1);
            stateNibbles[j].nibble2 = applyInverseSubstitutionBox(stateNibbles[j].nibble2);
        }
        state = nibblePairsToLong(stateNibbles);
        free(stateNibbles);
    }
    state = state ^ subkeys[0];
    free(subkeys);
    return longToHexString(state);
}

inline void convertToLowercase(char *str) {
    if (!str) return;
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(static_cast<unsigned char>(str[i]));
    }
}

inline char *asciiToHex(const char *ascii) {
    if (!ascii) return nullptr;

    int len = 0;
    while (ascii[len] != '\0') {
        len++;
    }

    auto hex = static_cast<char *>(malloc((2 * len + 1) * sizeof(char)));
    if (!hex) return nullptr;

    for (int i = 0; i < len; i++) {
        sprintf_s(&hex[i * 2], 3, "%02X", static_cast<unsigned char>(ascii[i]));
    }
    hex[2 * len] = '\0';

    convertToLowercase(hex);

    return hex;
}


inline char *hexToAscii(const char *hexString) {
    const size_t len = strlen(hexString);
    if (len % 2 != 0) {
        fprintf(stderr, "Error: Hexadecimal string must have an even number of characters.\n");
        return nullptr;
    }
    const auto asciiString = static_cast<char *>(malloc((len / 2 + 1) * sizeof(char)));
    for (size_t i = 0, j = 0; i < len; i += 2, j++) {
        const char hexPair[3] = {hexString[i], hexString[i + 1], '\0'};
        int decimalValue;
        sscanf_s(hexPair, "%x", &decimalValue);
        asciiString[j] = static_cast<char>(decimalValue);
    }
    asciiString[len / 2] = '\0';
    return asciiString;
}

inline char *padWithSpaces(const char *input) {
    const size_t len = strlen(input);
    if (len >= 8) {
        return _strdup(input);
    }

    auto paddedInput = static_cast<char *>(malloc(9 * sizeof(char)));
    if (paddedInput == nullptr) {
        fprintf(stderr, "Memory allocation error.\n");
        exit(EXIT_FAILURE);
    }

    strcpy_s(paddedInput, 9, input);

    for (size_t i = len; i < 8; i++) {
        paddedInput[i] = ' ';
    }
    paddedInput[8] = '\0';

    return paddedInput;
}

inline void truncateFile(const char *filename) {
    FILE *file = fopen(filename, "r+");

    if (file == nullptr) {
        perror("Error opening file");
        return;
    }

    if (_chsize_s(_fileno(file), 0) == -1) {
        perror("Error truncating file");
        customFClose(file);
        return;
    }

    customFClose(file);
}

inline char *readTextFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == nullptr) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    // Get file size
    fseek(file, 0, SEEK_END);
    const long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for content
    const auto content = static_cast<char *>(malloc((fileSize + 1) * sizeof(char)));
    if (content == nullptr) {
        fprintf(stderr, "Memory allocation error.\n");
        customFClose(file);
        exit(EXIT_FAILURE);
    }

    // Read content from file
    fread(content, sizeof(char), fileSize, file);
    content[fileSize] = '\0';

    // Replace newline characters with space
    for (long i = 0; i < fileSize; i++) {
        if (content[i] == '\n') {
            content[i] = ' ';
        }
    }

    customFClose(file);
    return content;
}

// Function to write text to file (appending)
inline void writeTextToFile(const char *filename, const char *text) {
    FILE *file = fopen(filename, "a"); // 'a' for append mode
    if (file == nullptr) {
        fprintf(stderr, "Error opening file for writing: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    fprintf(file, "%s", text);

    customFClose(file);
}

#endif // !PRESENT_CIPHER_HPP
