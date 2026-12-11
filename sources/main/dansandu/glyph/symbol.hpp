#pragma once

#include "dansandu/glyph/library_export.hpp"

#include <compare>
#include <ostream>
#include <string>

namespace dansandu::glyph::symbol
{

class DANSANDU_GLYPH_EXPORT Symbol
{
public:
    friend constexpr auto operator<=>(const Symbol& left, const Symbol& right) = default;

    constexpr Symbol() : identifierIndex_{-1}
    {
    }

    constexpr explicit Symbol(const int identifierIndex) : identifierIndex_{identifierIndex}
    {
    }

    constexpr int getIdentifierIndex() const
    {
        return identifierIndex_;
    }

    std::string toString() const;

private:
    int identifierIndex_;
};

DANSANDU_GLYPH_EXPORT std::ostream& operator<<(std::ostream& stream, const Symbol symbol);

}
