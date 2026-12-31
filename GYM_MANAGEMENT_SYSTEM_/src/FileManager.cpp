#include "FileManager.h"

#include <fstream>

bool FileManager::appendRecord(const std::string& filePath, const std::string& record) {
    std::ofstream file(filePath, std::ios::app);
    if (!file.is_open())
        return false;
    file << record << '\n';
    return file.good();
}

std::vector<std::string> FileManager::readRecords(const std::string& filePath) {
    std::vector<std::string> records;
    std::ifstream file(filePath);
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty())
            records.push_back(line);
    }
    return records;
}

bool FileManager::fileExists(const std::string& filePath) {
    std::ifstream file(filePath);
    return file.good();
}
