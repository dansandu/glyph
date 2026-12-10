#include "dansandu/glyph/internal/multimap.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <set>

using dansandu::glyph::internal::multimap::Multimap;
using dansandu::glyph::symbol::Symbol;

using Symbols = std::vector<Symbol>;

template<typename... T>
Symbols symbols(T... arguments)
{
    return {Symbol{arguments}...};
}

TEST_CLASS(MultimapTest)
{
public:
    void setUp() override
    {
        subscriptAt(0) = symbols(1, 2);

        subscriptAt(10) = symbols(13, 15);

        subscriptAt(20) = symbols(26, 29, 21);
    }

    TEST_METHOD(subscript)
    {
        REQUIRE(subscriptAt(0) == symbols(1, 2));

        REQUIRE(subscriptAt(10) == symbols(13, 15));

        REQUIRE(subscriptAt(20) == symbols(26, 29, 21));
    }

    TEST_METHOD(merge_with_new_symbol)
    {
        table_.merge(symbols(0, 40));

        REQUIRE(subscriptAt(0) == symbols(1, 2));

        REQUIRE(subscriptAt(40) == subscriptAt(0));

        REQUIRE(subscriptAt(10) == symbols(13, 15));

        REQUIRE(subscriptAt(20) == symbols(26, 29, 21));
    }

    TEST_METHOD(merge_with_existing_symbols)
    {
        table_.merge(symbols(0, 20));

        REQUIRE(subscriptAt(0) == symbols(1, 2, 26, 29, 21));

        REQUIRE(subscriptAt(0) == subscriptAt(20));

        REQUIRE(subscriptAt(10) == symbols(13, 15));
    }

    TEST_METHOD(iteration)
    {
        auto actualPartitions = std::vector<Symbols>{};
        auto actualValues = std::vector<Symbols>{};

        table_.forEach(
            [&](const auto& p, const auto& v)
            {
                actualPartitions.push_back(p);
                actualValues.push_back(v);
            });

        const auto expectedPartitions = std::vector<Symbols>{symbols(0), symbols(10), symbols(20)};

        const auto expectedValues = std::vector<Symbols>{symbols(1, 2), symbols(13, 15), symbols(26, 29, 21)};

        REQUIRE(actualPartitions == expectedPartitions);

        REQUIRE(actualValues == expectedValues);
    }

private:
    Symbols& subscriptAt(const int id)
    {
        return table_[Symbol{id}];
    }

    Multimap table_;
};
