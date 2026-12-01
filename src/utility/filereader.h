#ifndef FILEREADER_H
#define FILEREADER_H

#include <expected>
#include <filesystem>
#include <vector>
#include <string>

#include "errorhandling.h"

namespace utility
{
class FileReader
{
    public:

        FileReader() = default;

        std::expected<std::vector<std::string>, FileError> ReadFile(const std::filesystem::path);
};
}// namespace utility
#endif
