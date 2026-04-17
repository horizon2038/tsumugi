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

        struct colon
        {
        };

        struct semicolon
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

        using kind
            = std::variant<paren, brace, colon, semicolon, identifier, number, eof>;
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
                else if constexpr (std::is_same_v<T, token_info::colon>)
                {
                    std::cout << "Colon" << std::endl;
                }
                else if constexpr (std::is_same_v<T, token_info::semicolon>)
                {
                    std::cout << "Semicolon" << std::endl;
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
