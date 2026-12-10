#include "dansandu/glyph/token.hpp"
#include "dansandu/glyph/symbol.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::glyph::symbol::Symbol;
using dansandu::glyph::token::Token;

TEST_CLASS(TokenTest)
{
public:
    TEST_METHOD(accessors)
    {
        const auto token = Token{symbol_, begin_, end_};

        REQUIRE(token.getSymbol() == symbol_);

        REQUIRE(token.begin() == begin_);

        REQUIRE(token.end() == end_);
    }

    TEST_METHOD(comparison)
    {
        const auto token = Token{symbol_, begin_, end_};

        REQUIRE(token == token);

        REQUIRE(token == Token{symbol_, begin_, end_});

        REQUIRE(token != Token{Symbol{2}, begin_, end_});

        REQUIRE(token != Token{symbol_, 0, end_});

        REQUIRE(token != Token{symbol_, begin_, 0});
    }

private:
    static constexpr auto begin_ = 5;
    static constexpr auto end_ = 10;

    const Symbol symbol_{3};
};
