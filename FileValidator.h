#pragma once
#include <string>
#include <fstream>
#include <iostream>
#include <cstdint>
#include <iterator>

class FileValidator {
public:
    static uint32_t calculateChecksum(const std::string& data) {
        uint32_t crc = 0xFFFFFFFF;
        for (unsigned char c : data) {
            crc ^= c;
            for (int i = 0; i < 8; ++i) {
                if (crc & 1) {
                    crc = (crc >> 1) ^ 0xEDB88320;
                }
                else {
                    crc >>= 1;
                }
            }
        }
        return ~crc;
    }

    static bool validateSignature(std::istream& in) {
        std::string signature;
        if (!std::getline(in, signature)) return false;

        if (!signature.empty() && signature.back() == '\r') signature.pop_back();

        if (signature != "GAME_SAVE_V1") {
            std::cout << "[Валидация] Ошибка: неверная сигнатура файла.\n";
            return false;
        }
        return true;
    }

    static bool validateVersion(std::istream& in) {
        std::string versionStr;
        if (!std::getline(in, versionStr)) return false;
        if (!versionStr.empty() && versionStr.back() == '\r') versionStr.pop_back();

        if (versionStr != "1") {
            std::cout << "[Валидация] Ошибка: неподдерживаемая версия.\n";
            return false;
        }
        return true;
    }

    static bool validateChecksum(std::istream& in) {
        std::string checksumStr;
        if (!std::getline(in, checksumStr)) return false;
        if (!checksumStr.empty() && checksumStr.back() == '\r') checksumStr.pop_back();

        std::string body((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        uint32_t actualSum = calculateChecksum(body);

        try {
            if (static_cast<uint32_t>(std::stoul(checksumStr)) != actualSum) {
                std::cout << "[Валидация] Ошибка: контрольная сумма не совпадает (файл поврежден).\n";
                return false;
            }
        }
        catch (...) {
            return false;
        }
        return true;
    }

    static bool validate(const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            std::cout << "[Валидация] Ошибка: не удалось открыть файл " << filename << "\n";
            return false;
        }

        if (!validateSignature(file)) return false;
        if (!validateVersion(file)) return false;
        if (!validateChecksum(file)) return false;

        return true;
    }
};