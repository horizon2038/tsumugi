#ifndef TSUMUGI_PARSER_AST_HPP
#define TSUMUGI_PARSER_AST_HPP

#include <memory>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace tsumugi::ast
{
    enum class operation_type : uint8_t
    {
        CALL,
        ONE_WAY,
    };

    struct type
    {
        std::string              name {};
        std::optional<uintmax_t> array_size {};
    };

    struct parameter
    {
        std::string name {};
        type        parameter_type {};
    };

    struct operation
    {
        std::string              name {};
        std::optional<uintmax_t> tag {};
        operation_type           operation_kind {};
        std::vector<parameter>   request_parameters {};
        std::vector<parameter>   response_parameters {};
    };

    struct notification
    {
        std::string name {};
        uintmax_t   bit_number {};
    };

    struct module;

    struct declaration
    {
        using value_type
            = std::variant<std::unique_ptr<module>, operation, notification>;
        value_type value;

        static auto make_module(module parsed_module) -> declaration;
        static auto make_operation(operation parsed_operation) -> declaration;
        static auto make_notification(notification parsed_notification)
            -> declaration;

        auto is_module(void) const -> bool;
        auto is_operation(void) const -> bool;
        auto is_notification(void) const -> bool;

        auto as_module(void) -> module &;
        auto as_module(void) const -> const module &;

        auto as_operation(void) -> operation &;
        auto as_operation(void) const -> const operation &;

        auto as_notification(void) -> notification &;
        auto as_notification(void) const -> const notification &;
    };

    struct module
    {
        std::vector<std::string> namespace_path {};
        std::vector<declaration> declarations {};
    };

    struct document
    {
        std::vector<declaration> declarations {};
    };
}

#endif
