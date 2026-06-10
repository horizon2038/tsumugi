#include <parser/ast_debugger.hpp>

#include <cstddef>
#include <ostream>

namespace tsumugi::ast
{
    auto debugger::print(const document &document, std::ostream &output) -> void
    {
        print_document(document, output, 0);
    }

    auto debugger::print_document(
        const document &document,
        std::ostream   &output,
        std::size_t     indent_level
    ) -> void
    {
        print_indent(output, indent_level);
        output << "document" << '\n';

        for (const auto &declaration : document.declarations)
        {
            print_declaration(declaration, output, indent_level + 1);
        }
    }

    auto debugger::print_declaration(
        const declaration &declaration,
        std::ostream      &output,
        std::size_t        indent_level
    ) -> void
    {
        if (declaration.is_module())
        {
            print_module(declaration.as_module(), output, indent_level);
            return;
        }

        if (declaration.is_operation())
        {
            print_operation(declaration.as_operation(), output, indent_level);
            return;
        }

        if (declaration.is_notification())
        {
            print_notification(declaration.as_notification(), output, indent_level);
            return;
        }

        print_indent(output, indent_level);
        output << "unknown_declaration" << '\n';
    }

    auto debugger::print_module(
        const module &module,
        std::ostream &output,
        std::size_t   indent_level
    ) -> void
    {
        print_indent(output, indent_level);
        output << "module";

        if (!module.namespace_path.empty())
        {
            output << " namespace=";

            for (std::size_t index = 0; index < module.namespace_path.size();
                 index++)
            {
                if (index != 0)
                {
                    output << "::";
                }

                output << module.namespace_path[index];
            }
        }

        output << '\n';

        for (const auto &declaration : module.declarations)
        {
            print_declaration(declaration, output, indent_level + 1);
        }
    }

    auto debugger::print_operation(
        const operation &operation,
        std::ostream    &output,
        std::size_t      indent_level
    ) -> void
    {
        print_indent(output, indent_level);
        output << "operation"
               << " name=" << operation.name
               << " kind=" << operation_type_to_string(operation.operation_kind);

        if (operation.tag.has_value())
        {
            output << " tag=" << *operation.tag;
        }
        else
        {
            output << " tag=<none>";
        }

        output << '\n';

        print_indent(output, indent_level + 1);
        output << "request_parameters" << '\n';

        for (const auto &parameter : operation.request_parameters)
        {
            print_parameter(parameter, output, indent_level + 2);
        }

        print_indent(output, indent_level + 1);
        output << "response_parameters" << '\n';

        for (const auto &parameter : operation.response_parameters)
        {
            print_parameter(parameter, output, indent_level + 2);
        }
    }

    auto debugger::print_notification(
        const notification &notification,
        std::ostream       &output,
        std::size_t         indent_level
    ) -> void
    {
        print_indent(output, indent_level);
        output << "notification"
               << " name=" << notification.name
               << " bit_number=" << notification.bit_number << '\n';
    }

    auto debugger::print_parameter(
        const parameter &parameter,
        std::ostream    &output,
        std::size_t      indent_level
    ) -> void
    {
        print_indent(output, indent_level);
        output << "parameter"
               << " name=" << parameter.name << '\n';

        print_type(parameter.parameter_type, output, indent_level + 1);
    }

    auto debugger::print_type(
        const type   &type,
        std::ostream &output,
        std::size_t   indent_level
    ) -> void
    {
        print_indent(output, indent_level);
        output << "type"
               << " name=" << type.name;

        if (type.array_size.has_value())
        {
            output << " array_size=" << *type.array_size;
        }

        output << '\n';
    }

    auto debugger::print_indent(std::ostream &output, std::size_t indent_level)
        -> void
    {
        constexpr auto INDENT_WIDTH = std::size_t { 4 };

        for (std::size_t index = 0; index < indent_level * INDENT_WIDTH; index++)
        {
            output << ' ';
        }
    }

    auto debugger::operation_type_to_string(operation_type operation_kind)
        -> const char *
    {
        switch (operation_kind)
        {
            case operation_type::CALL :
                return "call";

            case operation_type::ONE_WAY :
                return "one_way";
        }

        return "unknown";
    }
}
