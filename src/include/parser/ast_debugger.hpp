#ifndef TSUMUGI_AST_DEBUGGER_HPP
#define TSUMUGI_AST_DEBUGGER_HPP

#include <parser/ast.hpp>

#include <ostream>

namespace tsumugi::ast
{
    class debugger
    {
      public:
        static auto print(const document &document, std::ostream &output) -> void;

      private:
        static auto print_document(
            const document &document,
            std::ostream   &output,
            std::size_t     indent_level
        ) -> void;

        static auto print_declaration(
            const declaration &declaration,
            std::ostream      &output,
            std::size_t        indent_level
        ) -> void;

        static auto print_module(
            const module &module,
            std::ostream &output,
            std::size_t   indent_level
        ) -> void;

        static auto print_operation(
            const operation &operation,
            std::ostream    &output,
            std::size_t      indent_level
        ) -> void;

        static auto print_notification(
            const notification &notification,
            std::ostream       &output,
            std::size_t         indent_level
        ) -> void;

        static auto print_parameter(
            const parameter &parameter,
            std::ostream    &output,
            std::size_t      indent_level
        ) -> void;

        static auto print_type(
            const type   &type,
            std::ostream &output,
            std::size_t   indent_level
        ) -> void;

        static auto print_indent(std::ostream &output, std::size_t indent_level)
            -> void;

        static auto operation_type_to_string(operation_type operation_kind)
            -> const char *;
    };
}

#endif
