#include <source/source.hpp>

#include <fstream>
#include <sstream>

namespace tsumugi::source
{
    auto source_reader::make(std::filesystem::path idl_file_path)
        -> source_reader::result<source_reader>
    {
        if (!std::filesystem::exists(idl_file_path))
        {
            return std::unexpected { error::FILE_NOT_FOUND };
        }

        auto absolute_path = std::filesystem::absolute(idl_file_path);
        return source_reader(absolute_path);
    }

    source_reader::source_reader(std::filesystem::path idl_file_absolute_path)
        : idl_file_absolute_path(idl_file_absolute_path)
    {
    }

    auto source_reader::read(void) -> source_reader::result<std::string>
    {
        std::ifstream idl_file;
        idl_file.open(idl_file_absolute_path);

        if (!idl_file.is_open())
        {
            return std::unexpected { error::FILE_NOT_FOUND };
        }

        std::stringstream buffer;
        buffer << idl_file.rdbuf();

        return buffer.str();
    }
}
