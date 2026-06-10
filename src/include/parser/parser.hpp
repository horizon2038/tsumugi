#ifndef TSUMUGI_PARSER_HPP
#define TSUMUGI_PARSER_HPP

#include <parser/ast.hpp>
#include <tokenizer/tokenizer.hpp>

#include <cstddef>
#include <cstdint>
#include <expected>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace tsumugi::parser
{
    enum class error : std::uint8_t
    {
        INVALID_FORMAT,
        UNEXPECTED_TOKEN,
        UNEXPECTED_EOF,
        INVALID_NUMBER,
    };

    template<typename T>
    using result = std::expected<T, error>;

    class parser
    {
      public:
        static auto make(tokenizer::tokenizer tokenizer) -> result<parser>;

        auto parse_document(void) -> result<ast::document>;

      private:
        explicit parser(tokenizer::tokenizer tokenizer);

        auto advance(void) -> result<void>;

        auto parse_declaration(void) -> result<ast::declaration>;
        auto parse_module(void) -> result<ast::module>;
        auto parse_operation(void) -> result<ast::operation>;
        auto parse_notification(void) -> result<ast::notification>;

        auto parse_namespace_path(void) -> result<std::vector<std::string>>;
        auto parse_optional_operation_tag(void)
            -> result<std::optional<std::uint64_t>>;

        auto parse_parameter_list(void) -> result<std::vector<ast::parameter>>;
        auto parse_parameter(void) -> result<ast::parameter>;
        auto parse_type(void) -> result<ast::type>;

        auto is_eof(void) const -> bool;
        auto is_identifier(std::string_view expected_value) const -> bool;
        auto is_close_brace(void) const -> bool;
        auto is_close_paren(void) const -> bool;
        auto is_open_bracket(void) const -> bool;
        auto is_equal(void) const -> bool;
        auto is_comma(void) const -> bool;
        auto is_scope_resolution(void) const -> bool;

        auto expect_identifier(void) -> result<std::string>;
        auto expect_identifier(std::string_view expected_value) -> result<void>;

        auto expect_open_brace(void) -> result<void>;
        auto expect_close_brace(void) -> result<void>;

        auto expect_open_paren(void) -> result<void>;
        auto expect_close_paren(void) -> result<void>;

        auto expect_open_bracket(void) -> result<void>;
        auto expect_close_bracket(void) -> result<void>;

        auto expect_colon(void) -> result<void>;
        auto expect_double_colon(void) -> result<void>;
        auto expect_equal(void) -> result<void>;
        auto expect_arrow(void) -> result<void>;
        auto expect_semicolon(void) -> result<void>;
        auto expect_scope_resolution(void) -> result<void>;

        auto consume_comma_if_exists(void) -> result<bool>;

        auto expect_number_u64(void) -> result<std::uint64_t>;
        auto expect_number_size(void) -> result<std::size_t>;

      private:
        tokenizer::tokenizer tokenizer_internal;
        tokenizer::token     current_token {};
    };
}

namespace tsumugi
{
    template<>
    inline auto error_to_string<parser::error>(parser::error error) -> std::string
    {
        using enum parser::error;

        switch (error)
        {
            case INVALID_FORMAT :
                return "Parser error: invalid format";

            case UNEXPECTED_TOKEN :
                return "Parser error: unexpected token";

            case UNEXPECTED_EOF :
                return "Parser error: unexpected end of file";

            case INVALID_NUMBER :
                return "Parser error: invalid number";
        }

        return "Parser error: unknown error";
    }
}

#endif
