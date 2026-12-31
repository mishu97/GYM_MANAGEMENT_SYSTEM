#ifndef ID_GENERATOR_H
#define ID_GENERATOR_H

#include <string>

class IDGenerator {
   public:
    static std::string generateID(const std::string& prefix);
};

#endif
