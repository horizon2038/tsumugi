#include <parser/ast.hpp>

#include <utility>
#include <variant>

namespace tsumugi::ast
{
    auto declaration::make_module(module parsed_module) -> declaration
    {
        declaration result {};
        result.value = std::make_unique<module>(std::move(parsed_module));

        return result;
    }

    auto declaration::make_operation(operation parsed_operation) -> declaration
    {
        declaration result {};
        result.value = std::move(parsed_operation);

        return result;
    }

    auto declaration::make_notification(notification parsed_notification)
        -> declaration
    {
        declaration result {};
        result.value = std::move(parsed_notification);

        return result;
    }

    auto declaration::is_module(void) const -> bool
    {
        return std::holds_alternative<std::unique_ptr<module>>(value);
    }

    auto declaration::is_operation(void) const -> bool
    {
        return std::holds_alternative<operation>(value);
    }

    auto declaration::is_notification(void) const -> bool
    {
        return std::holds_alternative<notification>(value);
    }

    auto declaration::as_module(void) -> module &
    {
        return *std::get<std::unique_ptr<module>>(value);
    }

    auto declaration::as_module(void) const -> const module &
    {
        return *std::get<std::unique_ptr<module>>(value);
    }

    auto declaration::as_operation(void) -> operation &
    {
        return std::get<operation>(value);
    }

    auto declaration::as_operation(void) const -> const operation &
    {
        return std::get<operation>(value);
    }

    auto declaration::as_notification(void) -> notification &
    {
        return std::get<notification>(value);
    }

    auto declaration::as_notification(void) const -> const notification &
    {
        return std::get<notification>(value);
    }
}
