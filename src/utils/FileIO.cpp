// ============================================================================
// FileIO
//
// Utility methods for FileIO
// ============================================================================

#include "FileIO.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

std::string FileIO::ReadTextFile(const std::string& path)
{
    std::fstream file(path);

    if (!file)
    {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::ostringstream text;
    text << file.rdbuf();

    if (file.bad())
    {
        throw std::runtime_error("Error reading file: " + path);
    }

    return text.str();
}