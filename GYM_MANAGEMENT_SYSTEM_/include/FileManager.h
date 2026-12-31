#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <vector>

class FileManager {
   public:
    static bool appendRecord(const std::string& filePath, const std::string& record);
    static std::vector<std::string> readRecords(const std::string& filePath);
    static bool fileExists(const std::string& filePath);
};

#endif
