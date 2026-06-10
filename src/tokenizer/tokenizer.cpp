#include <tokenizer/tokenizer.hpp>

#include <iostream>

namespace tsumugi::tokenizer
{
    auto tokenizer::make(std::string_view source) -> result<tokenizer>
    {
        if (source.empty())
        {
            return std::unexpected { error::INVALID_FORMAT };
        }

        if (source.find_first_not_of(" \t\n\r") == std::string_view::npos)
        {
            return std::unexpected { error::INVALID_FORMAT };
        }

        return tokenizer(source);
    }

    tokenizer::tokenizer(std::string_view source) : source_internal(source)
    {
    }

    auto tokenizer::tokenize(void) -> result<token>
    {
        skip_whitespace();
        skip_comments();
        skip_whitespace();

        if (position >= source_internal.size())
        {
            return token { token_info::eof {}, position };
        }

        auto current_char = source_internal[position++];

        switch (current_char)
        {
            case '\0' :
                {
                    return token { token_info::eof {}, position - 1 };
                }
            case EOF :
                {
                    return token { token_info::eof {}, position - 1 };
                }

            case '{' :
                {
                    return token { token_info::brace { true }, position - 1 };
                }

            case '}' :
                {
                    return token { token_info::brace { false }, position - 1 };
                }

            case '(' :
                {
                    return token { token_info::paren { true }, position - 1 };
                }

            case ')' :
                {
                    return token { token_info::paren { false }, position - 1 };
                }

            case '[' :
                {
                    return token { token_info::bracket { true }, position - 1 };
                }

            case ']' :
                {
                    return token { token_info::bracket { false }, position - 1 };
                }

            case ';' :
                {
                    return token { token_info::semicolon {}, position - 1 };
                }

            case ':' :
                {
                    if (position < source_internal.size()
                        && source_internal[position] == ':')
                    {
                        auto scope_position  = position - 1;
                        position            += 1;
                        return token { token_info::scope_resolution {},
                                       scope_position };
                    }

                    return token { token_info::colon {}, position - 1 };
                }

            case '-' :
                {
                    if (position < source_internal.size()
                        && source_internal[position] == '>')
                    {
                        position += 1;
                        return token { token_info::arrow { true }, position - 1 };
                    }
                    else if (position < source_internal.size()
                             && source_internal[position] == '<')
                    {
                        position += 1;
                        return token { token_info::arrow { false }, position - 1 };
                    }
                    else
                    {
                        std::cout << "position: " << position - 1 << std::endl;
                        std::cout << "current_char: " << current_char << std::endl;
                        std::cout << "next_char: " << source_internal[position]
                                  << std::endl;
                        std::cout << "next next_char: "
                                  << source_internal[position + 1] << std::endl;
                        return token { token_info::hyphen {}, position - 1 };
                    }
                }

            case '=' :
                {
                    return token { token_info::equal {}, position - 1 };
                }

            case ',' :
                {
                    return token { token_info::comma {}, position - 1 };
                }

            case '.' :
                {
                    return token { token_info::dot {}, position - 1 };
                }

            default :
                {
                    if (std::isalpha(current_char) || current_char == '_')
                    {
                        // Record the starting position
                        size_t start = position - 1;

                        while (position < source_internal.size()
                               && (std::isalnum(source_internal[position])
                                   || source_internal[position] == '_'))
                        {
                            position++;
                        }

                        // Create the view once the end is found
                        std::string_view identifier { &source_internal[start],
                                                      position - start };

                        return token { token_info::identifier { identifier },
                                       start };
                    }
                    else if (std::isdigit(current_char))
                    {
                        size_t start = position - 1;

                        while (position < source_internal.size()
                               && std::isdigit(source_internal[position]))
                        {
                            position++;
                        }

                        std::string_view number { &source_internal[start],
                                                  position - start };

                        return token { token_info::number { number }, start };
                    }
                    else
                    {
                        std::cerr << "Unexpected character: " << current_char
                                  << std::endl;
                        std::cerr << "At position: " << position - 1 << std::endl;
                        std::cerr
                            << "Context: "
                            << source_internal.substr(position - 1, 20)
                            << std::endl;

                        return std::unexpected { error::UNEXPECTED_CHARACTER };
                    }

                    // unreachable
                }
        }

        // unreachable
        //
        // if (position >=
        return std::unexpected { error::INVALID_FORMAT };
    }

    auto tokenizer::skip_whitespace(void) -> void
    {
        while (position < source_internal.size()
               && (std::isspace(source_internal[position])
                   || source_internal[position] == '\n'
                   || source_internal[position] == '\r'
                   || source_internal[position] == '\f'
                   || source_internal[position] == '\t'))
        {
            position++;
        }
    }

    // skip comments
    // e.g.,
    // - // comment
    // - /* comment */
    // - /*
    //     comment #1
    //     comment #2
    //   */
    auto tokenizer::skip_comments(void) -> void
    {
        while (position < source_internal.size())
        {
            skip_whitespace();
            if (position >= source_internal.size())
            {
                break;
            }

            /*
            std::cout << "current position: " << position << std::endl;
            std::cout << "current char: " << source_internal[position] <<
            std::endl; std::cout << "next char: " << source_internal[position +
            1]
                      << std::endl;
            */

            // if we reach the end of the source, break the loop
            if (source_internal[position] == '\0')
            {
                break;
            }

            if (position + 1 >= source_internal.size())
            {
                break;
            }

            if (source_internal[position] != '/')
            {
                break;
            }

            // // comment
            if (source_internal[position + 1] == '/')
            {
                position += 2;
                while (position < source_internal.size()
                       && source_internal[position] != '\n')
                {
                    position++;
                }
                continue;
            }

            // /* comment */
            if (source_internal[position + 1] == '*')
            {
                position += 2;
                while (position + 1 < source_internal.size())
                {
                    if (source_internal[position] == '*'
                        && source_internal[position + 1] == '/')
                    {
                        position += 2;
                        break;
                    }
                    position++;
                }
                continue;
            }

            // No more comments to skip
            break;
        }
    }
}
