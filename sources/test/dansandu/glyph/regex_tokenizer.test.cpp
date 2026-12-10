#include "dansandu/glyph/regex_tokenizer.hpp"
#include "dansandu/glyph/error.hpp"
#include "dansandu/glyph/token.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::glyph::error::TokenizationError;
using dansandu::glyph::regex_tokenizer::RegexTokenizer;
using dansandu::glyph::symbol::Symbol;
using dansandu::glyph::token::Token;

TEST_CLASS(RegexTokenizerTest)
{
public:
    TEST_METHOD(empty_text)
    {
        const auto expected = std::vector<Token>{};

        REQUIRE(tokenizer_.tokenize("") == expected);
    }

    TEST_METHOD(valid_text)
    {
        const auto expected = std::vector<Token>{
            {identifier_, 0, 1}, {whitespace_, 1, 2}, {add_, 2, 3}, {whitespace_, 3, 4}, {number_, 4, 6}};

        REQUIRE(tokenizer_.tokenize("a + 10") == expected);
    }

    TEST_METHOD(invalid_text)
    {
        REQUIRE_THROW(TokenizationError, tokenizer_.tokenize("a + & + 20"));

        REQUIRE_THROW(TokenizationError, tokenizer_.tokenize("a + f()"));

        REQUIRE_THROW(TokenizationError, tokenizer_.tokenize("@a + 10"));
    }

private:
    const Symbol identifier_{0};
    const Symbol number_{1};
    const Symbol add_{2};
    const Symbol whitespace_{3};

    // clang-format off
    const RegexTokenizer tokenizer_{{
        {identifier_, "[a-zA-Z]\\w*"},
        {number_,     "([1-9]\\d*|0)(\\.\\d+)?"},
        {add_,        "\\+"},
        {whitespace_, "\\s+"},
    }};
    // clang-format on
};
