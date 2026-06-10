#include <parser/parser.hpp>

#include <charconv>
#include <optional>
#include <utility>
#include <variant>

namespace tsumugi::parser
{
    namespace
    {
        template<typename T>
        auto holds(const tokenizer::token &token) -> bool
        {
            return std::holds_alternative<T>(token.kind);
        }

        template<typename T>
        auto get_if(const tokenizer::token &token) -> const T *
        {
            return std::get_if<T>(&token.kind);
        }

        auto parse_u64_decimal(std::string_view value)
            -> std::optional<std::uint64_t>
        {
            std::uint64_t parsed_value {};

            auto [end, error_code] = std::from_chars(
                value.data(),
                value.data() + value.size(),
                parsed_value,
                10
            );

            if (error_code != std::errc {})
            {
                return std::nullopt;
            }

            if (end != value.data() + value.size())
            {
                return std::nullopt;
            }

            return parsed_value;
        }
    }

    auto parser::make(tokenizer::tokenizer tokenizer) -> result<parser>
    {
        auto created_parser = parser { std::move(tokenizer) };

        auto advance_result = created_parser.advance();

        if (!advance_result)
        {
            return std::unexpected { advance_result.error() };
        }

        return created_parser;
    }

    parser::parser(tokenizer::tokenizer tokenizer)
        : tokenizer_internal(std::move(tokenizer))
    {
    }

    auto parser::advance(void) -> result<void>
    {
        auto token_result = tokenizer_internal.tokenize();

        if (!token_result)
        {
            return std::unexpected { error::INVALID_FORMAT };
        }

        current_token = *token_result;

        return {};
    }

    auto parser::parse_document(void) -> result<ast::document>
    {
        ast::document parsed_document {};

        while (!is_eof())
        {
            auto declaration_result = parse_declaration();

            if (!declaration_result)
            {
                return std::unexpected { declaration_result.error() };
            }

            parsed_document.declarations.push_back(std::move(*declaration_result));
        }

        return parsed_document;
    }

    auto parser::parse_declaration(void) -> result<ast::declaration>
    {
        if (is_identifier("module"))
        {
            auto module_result = parse_module();

            if (!module_result)
            {
                return std::unexpected { module_result.error() };
            }

            return ast::declaration::make_module(std::move(*module_result));
        }

        if (is_identifier("operation"))
        {
            auto operation_result = parse_operation();

            if (!operation_result)
            {
                return std::unexpected { operation_result.error() };
            }

            return ast::declaration::make_operation(std::move(*operation_result));
        }

        if (is_identifier("notification"))
        {
            auto notification_result = parse_notification();

            if (!notification_result)
            {
                return std::unexpected { notification_result.error() };
            }

            return ast::declaration::make_notification(
                std::move(*notification_result)
            );
        }

        if (is_eof())
        {
            return std::unexpected { error::UNEXPECTED_EOF };
        }

        return std::unexpected { error::UNEXPECTED_TOKEN };
    }

    auto parser::parse_module(void) -> result<ast::module>
    {
        auto module_keyword_result = expect_identifier("module");

        if (!module_keyword_result)
        {
            return std::unexpected { module_keyword_result.error() };
        }

        auto namespace_path_result = parse_namespace_path();

        if (!namespace_path_result)
        {
            return std::unexpected { namespace_path_result.error() };
        }

        auto open_brace_result = expect_open_brace();

        if (!open_brace_result)
        {
            return std::unexpected { open_brace_result.error() };
        }

        ast::module parsed_module {};
        parsed_module.namespace_path = std::move(*namespace_path_result);

        while (!is_eof() && !is_close_brace())
        {
            auto declaration_result = parse_declaration();

            if (!declaration_result)
            {
                return std::unexpected { declaration_result.error() };
            }

            parsed_module.declarations.push_back(std::move(*declaration_result));
        }

        if (is_eof())
        {
            return std::unexpected { error::UNEXPECTED_EOF };
        }

        auto close_brace_result = expect_close_brace();

        if (!close_brace_result)
        {
            return std::unexpected { close_brace_result.error() };
        }

        return parsed_module;
    }

    auto parser::parse_operation(void) -> result<ast::operation>
    {
        auto operation_keyword_result = expect_identifier("operation");

        if (!operation_keyword_result)
        {
            return std::unexpected { operation_keyword_result.error() };
        }

        auto operation_name_result = expect_identifier();

        if (!operation_name_result)
        {
            return std::unexpected { operation_name_result.error() };
        }

        auto operation_tag_result = parse_optional_operation_tag();

        if (!operation_tag_result)
        {
            return std::unexpected { operation_tag_result.error() };
        }

        auto open_brace_result = expect_open_brace();

        if (!open_brace_result)
        {
            return std::unexpected { open_brace_result.error() };
        }

        auto open_request_result = expect_open_paren();

        if (!open_request_result)
        {
            return std::unexpected { open_request_result.error() };
        }

        auto request_parameters_result = parse_parameter_list();

        if (!request_parameters_result)
        {
            return std::unexpected { request_parameters_result.error() };
        }

        auto close_request_result = expect_close_paren();

        if (!close_request_result)
        {
            return std::unexpected { close_request_result.error() };
        }

        auto arrow_result = expect_arrow();

        if (!arrow_result)
        {
            return std::unexpected { arrow_result.error() };
        }

        auto open_response_result = expect_open_paren();

        if (!open_response_result)
        {
            return std::unexpected { open_response_result.error() };
        }

        auto response_parameters_result = parse_parameter_list();

        if (!response_parameters_result)
        {
            return std::unexpected { response_parameters_result.error() };
        }

        auto close_response_result = expect_close_paren();

        if (!close_response_result)
        {
            return std::unexpected { close_response_result.error() };
        }

        auto semicolon_result = expect_semicolon();

        if (!semicolon_result)
        {
            return std::unexpected { semicolon_result.error() };
        }

        auto close_brace_result = expect_close_brace();

        if (!close_brace_result)
        {
            return std::unexpected { close_brace_result.error() };
        }

        ast::operation parsed_operation {};
        parsed_operation.name = std::move(*operation_name_result);
        parsed_operation.tag  = *operation_tag_result;
        parsed_operation.request_parameters = std::move(*request_parameters_result);
        parsed_operation.response_parameters
            = std::move(*response_parameters_result);

        if (parsed_operation.response_parameters.empty())
        {
            parsed_operation.operation_kind = ast::operation_type::ONE_WAY;
        }
        else
        {
            parsed_operation.operation_kind = ast::operation_type::CALL;
        }

        return parsed_operation;
    }

    auto parser::parse_notification(void) -> result<ast::notification>
    {
        auto notification_keyword_result = expect_identifier("notification");

        if (!notification_keyword_result)
        {
            return std::unexpected { notification_keyword_result.error() };
        }

        auto notification_name_result = expect_identifier();

        if (!notification_name_result)
        {
            return std::unexpected { notification_name_result.error() };
        }

        auto equal_result = expect_equal();

        if (!equal_result)
        {
            return std::unexpected { equal_result.error() };
        }

        auto bit_number_result = expect_number_u64();

        if (!bit_number_result)
        {
            return std::unexpected { bit_number_result.error() };
        }

        auto semicolon_result = expect_semicolon();

        if (!semicolon_result)
        {
            return std::unexpected { semicolon_result.error() };
        }

        ast::notification parsed_notification {};
        parsed_notification.name       = std::move(*notification_name_result);
        parsed_notification.bit_number = *bit_number_result;

        return parsed_notification;
    }

    auto parser::parse_namespace_path(void) -> result<std::vector<std::string>>
    {
        std::vector<std::string> namespace_path {};

        auto first_identifier_result = expect_identifier();

        if (!first_identifier_result)
        {
            return std::unexpected { first_identifier_result.error() };
        }

        namespace_path.push_back(std::move(*first_identifier_result));

        while (is_scope_resolution())
        {
            auto scope_resolution_result = expect_scope_resolution();

            if (!scope_resolution_result)
            {
                return std::unexpected { scope_resolution_result.error() };
            }

            auto identifier_result = expect_identifier();

            if (!identifier_result)
            {
                return std::unexpected { identifier_result.error() };
            }

            namespace_path.push_back(std::move(*identifier_result));
        }

        return namespace_path;
    }

    auto parser::parse_optional_operation_tag(void)
        -> result<std::optional<std::uint64_t>>
    {
        if (!is_equal())
        {
            return std::optional<std::uint64_t> {};
        }

        auto equal_result = expect_equal();

        if (!equal_result)
        {
            return std::unexpected { equal_result.error() };
        }

        auto tag_result = expect_number_u64();

        if (!tag_result)
        {
            return std::unexpected { tag_result.error() };
        }

        return std::optional<std::uint64_t> { *tag_result };
    }

    auto parser::parse_parameter_list(void) -> result<std::vector<ast::parameter>>
    {
        std::vector<ast::parameter> parameters {};

        if (is_close_paren())
        {
            return parameters;
        }

        while (true)
        {
            auto parameter_result = parse_parameter();

            if (!parameter_result)
            {
                return std::unexpected { parameter_result.error() };
            }

            parameters.push_back(std::move(*parameter_result));

            auto comma_result = consume_comma_if_exists();

            if (!comma_result)
            {
                return std::unexpected { comma_result.error() };
            }

            if (!*comma_result)
            {
                break;
            }

            if (is_close_paren())
            {
                return std::unexpected { error::UNEXPECTED_TOKEN };
            }
        }

        return parameters;
    }

    auto parser::parse_parameter(void) -> result<ast::parameter>
    {
        auto parameter_name_result = expect_identifier();

        if (!parameter_name_result)
        {
            return std::unexpected { parameter_name_result.error() };
        }

        auto colon_result = expect_colon();

        if (!colon_result)
        {
            return std::unexpected { colon_result.error() };
        }

        auto type_result = parse_type();

        if (!type_result)
        {
            return std::unexpected { type_result.error() };
        }

        ast::parameter parsed_parameter {};
        parsed_parameter.name           = std::move(*parameter_name_result);
        parsed_parameter.parameter_type = std::move(*type_result);

        return parsed_parameter;
    }

    auto parser::parse_type(void) -> result<ast::type>
    {
        auto type_name_result = expect_identifier();

        if (!type_name_result)
        {
            return std::unexpected { type_name_result.error() };
        }

        ast::type parsed_type {};
        parsed_type.name = std::move(*type_name_result);

        if (!is_open_bracket())
        {
            return parsed_type;
        }

        auto open_bracket_result = expect_open_bracket();

        if (!open_bracket_result)
        {
            return std::unexpected { open_bracket_result.error() };
        }

        auto array_size_result = expect_number_size();

        if (!array_size_result)
        {
            return std::unexpected { array_size_result.error() };
        }

        auto close_bracket_result = expect_close_bracket();

        if (!close_bracket_result)
        {
            return std::unexpected { close_bracket_result.error() };
        }

        parsed_type.array_size = *array_size_result;

        return parsed_type;
    }

    auto parser::is_eof(void) const -> bool
    {
        return holds<tokenizer::token_info::eof>(current_token);
    }

    auto parser::is_identifier(std::string_view expected_value) const -> bool
    {
        auto identifier = get_if<tokenizer::token_info::identifier>(current_token);

        if (identifier == nullptr)
        {
            return false;
        }

        return identifier->name == expected_value;
    }

    auto parser::is_close_brace(void) const -> bool
    {
        auto brace = get_if<tokenizer::token_info::brace>(current_token);

        if (brace == nullptr)
        {
            return false;
        }

        return !brace->is_open;
    }

    auto parser::is_close_paren(void) const -> bool
    {
        auto paren = get_if<tokenizer::token_info::paren>(current_token);

        if (paren == nullptr)
        {
            return false;
        }

        return !paren->is_open;
    }

    auto parser::is_open_bracket(void) const -> bool
    {
        auto bracket = get_if<tokenizer::token_info::bracket>(current_token);

        if (bracket == nullptr)
        {
            return false;
        }

        return bracket->is_open;
    }

    auto parser::is_equal(void) const -> bool
    {
        return holds<tokenizer::token_info::equal>(current_token);
    }

    auto parser::is_comma(void) const -> bool
    {
        return holds<tokenizer::token_info::comma>(current_token);
    }

    auto parser::is_scope_resolution(void) const -> bool
    {
        return holds<tokenizer::token_info::scope_resolution>(current_token);
    }

    auto parser::expect_identifier(void) -> result<std::string>
    {
        auto identifier = get_if<tokenizer::token_info::identifier>(current_token);

        if (identifier == nullptr)
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        std::string value { identifier->name };

        auto advance_result = advance();

        if (!advance_result)
        {
            return std::unexpected { advance_result.error() };
        }

        return value;
    }

    auto parser::expect_identifier(std::string_view expected_value) -> result<void>
    {
        auto identifier = get_if<tokenizer::token_info::identifier>(current_token);

        if (identifier == nullptr)
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        if (identifier->name != expected_value)
        {
            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_open_brace(void) -> result<void>
    {
        auto brace = get_if<tokenizer::token_info::brace>(current_token);

        if (brace == nullptr || !brace->is_open)
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_close_brace(void) -> result<void>
    {
        auto brace = get_if<tokenizer::token_info::brace>(current_token);

        if (brace == nullptr || brace->is_open)
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_open_paren(void) -> result<void>
    {
        auto paren = get_if<tokenizer::token_info::paren>(current_token);

        if (paren == nullptr || !paren->is_open)
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_close_paren(void) -> result<void>
    {
        auto paren = get_if<tokenizer::token_info::paren>(current_token);

        if (paren == nullptr || paren->is_open)
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_open_bracket(void) -> result<void>
    {
        auto bracket = get_if<tokenizer::token_info::bracket>(current_token);

        if (bracket == nullptr || !bracket->is_open)
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_close_bracket(void) -> result<void>
    {
        auto bracket = get_if<tokenizer::token_info::bracket>(current_token);

        if (bracket == nullptr || bracket->is_open)
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_colon(void) -> result<void>
    {
        if (!holds<tokenizer::token_info::colon>(current_token))
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_double_colon(void) -> result<void>
    {
        auto first_colon_result = expect_colon();

        if (!first_colon_result)
        {
            return std::unexpected { first_colon_result.error() };
        }

        auto second_colon_result = expect_colon();

        if (!second_colon_result)
        {
            return std::unexpected { second_colon_result.error() };
        }

        return {};
    }

    auto parser::expect_equal(void) -> result<void>
    {
        if (!is_equal())
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_arrow(void) -> result<void>
    {
        auto arrow = get_if<tokenizer::token_info::arrow>(current_token);

        if (arrow == nullptr || !arrow->is_forward)
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_semicolon(void) -> result<void>
    {
        if (!holds<tokenizer::token_info::semicolon>(current_token))
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::expect_scope_resolution(void) -> result<void>
    {
        if (!is_scope_resolution())
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        return advance();
    }

    auto parser::consume_comma_if_exists(void) -> result<bool>
    {
        if (!is_comma())
        {
            return false;
        }

        auto advance_result = advance();

        if (!advance_result)
        {
            return std::unexpected { advance_result.error() };
        }

        return true;
    }

    auto parser::expect_number_u64(void) -> result<std::uint64_t>
    {
        auto number = get_if<tokenizer::token_info::number>(current_token);

        if (number == nullptr)
        {
            if (is_eof())
            {
                return std::unexpected { error::UNEXPECTED_EOF };
            }

            return std::unexpected { error::UNEXPECTED_TOKEN };
        }

        auto parsed_value = parse_u64_decimal(number->value);

        if (!parsed_value)
        {
            return std::unexpected { error::INVALID_NUMBER };
        }

        auto advance_result = advance();

        if (!advance_result)
        {
            return std::unexpected { advance_result.error() };
        }

        return *parsed_value;
    }

    auto parser::expect_number_size(void) -> result<std::size_t>
    {
        auto value_result = expect_number_u64();

        if (!value_result)
        {
            return std::unexpected { value_result.error() };
        }

        return static_cast<std::size_t>(*value_result);
    }
}
