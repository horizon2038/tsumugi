#ifndef TSUMUGI_TOKENIZER_TOKEN_HPP
#define TSUMUGI_TOKENIZER_TOKEN_HPP

#include <iostream>
#include <stdint.h>
#include <string_view>
#include <variant>

namespace tsumugi::tokenizer
{
    namespace token_info
    {
        struct paren
        {
            bool is_open { false };
        };

        struct brace
        {
            bool is_open { false };
        };

        struct bracket
        {
            bool is_open { false };
        };

        struct colon
        {
        };

        struct scope_resolution
        {
        };

        struct semicolon
        {
        };

        struct hyphen
        {
        };

        struct arrow
        {
            bool is_forward { false };
        };

        struct equal
        {
        };

        struct comma
        {
        };

        struct dot
        {
        };

        struct identifier
        {
            std::string_view name;
        };

        struct number
        {
            std::string_view value;
        };

        struct eof
        {
        };

        using kind = std::variant<
            paren,
            brace,
            bracket,
            colon,
            scope_resolution,
            semicolon,
            hyphen,
            arrow,
            equal,
            identifier,
            comma,
            dot,
            number,
            eof>;
    }

    struct token
    {
        token_info::kind kind;
        uintmax_t        index { 0 };
    };

    inline auto print_token(const token &t) -> void
    {
        std::visit(
            [](auto &&arg)
            {
                using T = std::decay_t<decltype(arg)>;
                if constexpr (std::is_same_v<T, token_info::paren>)
                {
                    std::cout << "Paren: " << (arg.is_open ? "open" : "close")
                              << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::brace>)
                {
                    std::cout << "Brace: " << (arg.is_open ? "open" : "close")
                              << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::bracket>)
                {
                    std::cout << "Bracket: " << (arg.is_open ? "open" : "close")
                              << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::colon>)
                {
                    std::cout << "Colon" << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::scope_resolution>)
                {
                    std::cout << "Scope resolution" << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::semicolon>)
                {
                    std::cout << "Semicolon" << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::hyphen>)
                {
                    std::cout << "Hyphen" << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::arrow>)
                {
                    std::cout
                        << "Arrow: " << (arg.is_forward ? "forward" : "backward")
                        << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::equal>)
                {
                    std::cout << "Equal" << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::comma>)
                {
                    std::cout << "Comma" << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::dot>)
                {
                    std::cout << "Dot" << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::identifier>)
                {
                    std::cout << "Identifier: " << arg.name << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::number>)
                {
                    std::cout << "Number: " << arg.value << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::eof>)
                {
                    std::cout << "End of file" << std::endl;
                }
            },
            t.kind
        );
    }

}

#endif
