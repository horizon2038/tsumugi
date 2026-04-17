#ifndef TSUMUGI_SOURCE_SOURCE_HPP
#define TSUMUGI_SOURCE_SOURCE_HPP

#include <error.hpp>
#include <expected>
#include <filesystem>

namespace tsumugi::source
{
    class source_reader
    {
      public:
        enum class error
        {
            FILE_NOT_FOUND,
            READ_ERROR,
            INVALID_FORMAT
        };

        template<typename T>
        using result = std::expected<T, error>;

        static auto make(std::filesystem::path idl_file_path)
            -> result<source_reader>;

      private:
        source_reader(std::filesystem::path idl_file_absolute_path);

      public:
        auto read(void) -> result<std::string>;

      private:
        std::filesystem::path idl_file_absolute_path;
    };
}

namespace tsumugi
{
    template<typename T>
    inline constexpr auto error_to_string(source::source_reader::error error)
        -> std::string
    {
        switch (error)
        {
            case source::source_reader::error::FILE_NOT_FOUND :
                return "File not found";
            case source::source_reader::error::READ_ERROR :
                return "Error reading file";
            case source::source_reader::error::INVALID_FORMAT :
                return "Invalid file format";
            default :
                return "Unknown error";
        }
    }
}

#endif
