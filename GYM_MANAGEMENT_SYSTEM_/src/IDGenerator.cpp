#include "IDGenerator.h"

#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>

std::string IDGenerator::generateID(const std::string& prefix) {
    const std::string counterFile = "data/id_counter.txt";
    std::map<std::string, int> counters;

    {
        std::ifstream in(counterFile);
        std::string storedPrefix;
        int value;
        while (in >> storedPrefix >> value) {
            counters[storedPrefix] = value;
        }
    }

    int nextValue = ++counters[prefix];

    const std::string tempFile = "data/id_counter.tmp";
    {
        std::ofstream out(tempFile, std::ios::trunc);
        if (!out)
            return "";
        for (const auto& item : counters) out << item.first << ' ' << item.second << '\n';
        if (!out.good())
            return "";
    }

    // Replace the counter file after the temporary file is written.
    std::remove(counterFile.c_str());
    if (std::rename(tempFile.c_str(), counterFile.c_str()) != 0)
        return "";

    std::ostringstream id;
    id << prefix << std::setw(4) << std::setfill('0') << nextValue;
    return id.str();
}
