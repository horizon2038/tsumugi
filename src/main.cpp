// common
#include <error.hpp>
// source
#include <source/source.hpp>
// tokenizer
#include <tokenizer/tokenizer.hpp>
// parser
#include <parser/ast_debugger.hpp>
#include <parser/parser.hpp>
// thirdparty
#include <inja/inja.hpp>
// std
#include <iostream>
#include <variant>

auto main(int argc, const char *argv[]) -> int
{
    if (argc <= 1)
    {
        std::cerr << "Usage: " << argv[0] << " <idl_file_path>" << std::endl;
        return 1;
    }

    auto idl_file_path = std::filesystem::path { argv[1] };

    auto source_reader_result = tsumugi::source::source_reader::make(idl_file_path);
    if (!source_reader_result)
    {
        std::cerr << "Error reading file: "
                  << tsumugi::error_to_string(source_reader_result.error())
                  << std::endl;
        return 1;
    }
    auto &source_reader = source_reader_result.value();

    auto source_result  = source_reader.read();
    if (!source_result)
    {
        std::cerr << "Error reading file content: "
                  << tsumugi::error_to_string(source_result.error()) << std::endl;
        return 1;
    }
    auto &source_content = source_result.value();

    std::cout << "Source content:\n"
              << "\e[34m" << source_content << "\e[0m" << std::endl;

    auto tokenizer_result = tsumugi::tokenizer::tokenizer::make(source_content);
    if (!tokenizer_result)
    {
        std::cerr << "Error creating tokenizer: "
                  << tsumugi::error_to_string(tokenizer_result.error())
                  << std::endl;
        return 1;
    }
    auto &tokenizer = tokenizer_result.value();

    /*
    std::vector<tsumugi::tokenizer::token> tokens;
    while (true)
    {
        auto token_result = tokenizer.tokenize();
        if (!token_result)
        {
            std::cerr << "Error tokenizing: "
                      << tsumugi::error_to_string(token_result.error())
                      << std::endl;
            return 1;
        }
        auto &token = token_result.value();
        tsumugi::tokenizer::print_token(token);
        tokens.push_back(token);

        // Check for EOF token
        if
    (std::holds_alternative<tsumugi::tokenizer::token_info::eof>(token.kind))
        {
            break;
        }
    }
    */

    auto parser_result = tsumugi::parser::parser::make(std::move(tokenizer));
    if (!parser_result)
    {
        std::cerr << "Error creating parser: "
                  << tsumugi::error_to_string(parser_result.error()) << std::endl;
        return 1;
    }
    auto &parser           = parser_result.value();

    auto &&document_result = parser.parse_document();
    if (!document_result)
    {
        std::cerr << "Error parsing document: "
                  << tsumugi::error_to_string(document_result.error())
                  << std::endl;
        return 1;
    }
    tsumugi::ast::debugger::print(document_result.value(), std::cout);

    /*
    inja::json data;
    data["tokens"] = inja::json::array();

    for (const auto &token : tokens)
    {
        inja::json token_json;

        std::visit(
            [&](const auto &token_info)
            {
                using token_info_type = std::decay_t<decltype(token_info)>;

                if constexpr (std::is_same_v<
                                  token_info_type,
                                  tsumugi::tokenizer::token_info::identifier>)
                {
                    token_json["type"]  = "identifier";
                    token_json["value"] = std::string { token_info.name };
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::number>)
                {
                    token_json["type"]  = "number";
                    token_json["value"] = std::string { token_info.value };
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::paren>)
                {
                    token_json["type"]
                        = token_info.is_open ? "open_paren" : "close_paren";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::brace>)
                {
                    token_json["type"]
                        = token_info.is_open ? "open_brace" : "close_brace";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::bracket>)
                {
                    token_json["type"]
                        = token_info.is_open ? "open_bracket" : "close_bracket";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::colon>)
                {
                    token_json["type"] = "colon";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::scope_resolution>)
                {
                    token_json["type"] = "scope_resolution";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::semicolon>)
                {
                    token_json["type"] = "semicolon";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::hyphen>)
                {
                    token_json["type"] = "hyphen";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::arrow>)
                {
                    token_json["type"]
                        = token_info.is_forward ? "forward_arrow" :
"backward_arrow";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::equal>)
                {
                    token_json["type"] = "equal";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::comma>)
                {
                    token_json["type"] = "comma";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::dot>)
                {
                    token_json["type"] = "dot";
                }
                else if constexpr (std::is_same_v<
                                       token_info_type,
                                       tsumugi::tokenizer::token_info::eof>)
                {
                    token_json["type"] = "eof";
                }
                else
                {
                    token_json["type"] = "unknown";
                }
            },
            token.kind
        );

        data["tokens"].push_back(token_json);
    }

    inja::Environment env;
    std::string       template_str = R"(
{
    "tokens": [
        {% for token in tokens %}
        {
            "type": "{{ token.type }}"{% if existsIn(token, "value") %},
            "value": "{{ token.value }}"
            {% endif %}
        }{% if not loop.is_last %},{% endif %}
        {% endfor %}
    ]
}
)";
    std::string       result       = env.render(template_str, data);
    std::cout << "JSON output:\n"
              << "\e[32m" << result << "\e[0m" << std::endl;

    return 0;
    */
}
