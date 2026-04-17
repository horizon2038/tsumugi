#ifndef TSUMUGI_TOKENIZER_TOKENIZER_HPP
#define TSUMUGI_TOKENIZER_TOKENIZER_HPP

#include <error.hpp>
#include <expected>
#include <string_view>
#include <tokenizer/token.hpp>
#include <vector>

namespace tsumugi::tokenizer
{
    class tokenizer
    {
      public:
        enum class error
        {
            INVALID_FORMAT,
            UNEXPECTED_CHARACTER,
            FAILED_TO_READ_FILE,
        };
        template<typename T>
        using result = std::expected<T, error>;

        static auto make(std::string_view source) -> result<tokenizer>;

      private:
        tokenizer(std::string_view source);

      public:
        auto tokenize(void) -> result<token>;
        auto tokenize_all(void) -> result<std::vector<token>>;

      private:
        std::string_view source_internal;
        uintmax_t        position { 0 };

        auto skip_whitespace(void) -> void;
        auto skip_comments(void) -> void;
    };

}

namespace tsumugi
{
    template<>
    inline constexpr auto error_to_string(tokenizer::tokenizer::error error)
        -> std::string
    {
        switch (error)
        {
            case tokenizer::tokenizer::error::INVALID_FORMAT :
                return "Invalid format";
            case tokenizer::tokenizer::error::UNEXPECTED_CHARACTER :
                return "Unexpected character";
            case tokenizer::tokenizer::error::FAILED_TO_READ_FILE :
                return "Failed to read file";
            default :
                return "Unknown error";
        }
    }
}

#endif
