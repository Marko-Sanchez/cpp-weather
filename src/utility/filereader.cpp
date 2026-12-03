#include "filereader.h"

#include <expected>
#include <fstream>

namespace utility
{
std::expected<std::vector<std::string>, FileError> FileReader::ReadFile(const std::filesystem::path name)
{
    if (!std::filesystem::exists(name))
    {
        return std::unexpected(FileError("FileError", std::format("File ({}) does not exist", name.string())));
    }

    std::ifstream in (name);
    if (!in)
    {
        return std::unexpected(FileError("FileError", std::format("File ({}) failed to open", name.string())));
    }

    std::vector<std::string> container;

    std::string line, multiline;
    while (std::getline(in, line))
    {
        multiline += line;
        if (line.empty())
        {
            container.emplace_back(std::move(multiline));
        }
    }

    if (!multiline.empty())
    {
        container.emplace_back(std::move(multiline));
    }

    if (in.bad())
    {
        return std::unexpected(FileError("FileError", std::format("File ({}) read error", name.string())));
    }

    return container;
}
}// namespace utility
