#include "dansandu/glyph/symbol.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::glyph::symbol::Symbol;

TEST_CLASS(SymbolTest)
{
public:
    TEST_METHOD(identifier_index)
    {
        const auto identifierIndex = 7;

        const auto symbol = Symbol{identifierIndex};

        REQUIRE(symbol.getIdentifierIndex() == identifierIndex);
    }

    TEST_METHOD(comparison)
    {
        const auto symbol = Symbol{7};

        REQUIRE(symbol < Symbol{8});

        REQUIRE(Symbol{8} > symbol);

        REQUIRE(symbol != Symbol{8});

        REQUIRE(symbol == symbol);
    }
};
