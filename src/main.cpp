#include <error.hpp>
#include <inja/inja.hpp>
#include <parser/parser.hpp>
#include <source/source.hpp>
#include <tokenizer/tokenizer.hpp>
#include <variant>

#include <iostream>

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
}
