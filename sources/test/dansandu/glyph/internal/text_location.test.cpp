#include "dansandu/glyph/internal/text_location.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::glyph::internal::text_location::getTextLocation;

TEST_CLASS(TextLocationTest)
{
public:
    TEST_METHOD(empty_text)
    {
        const auto textLocation = getTextLocation("", 0, 0);

        REQUIRE(textLocation.lineNumber == 0);
        REQUIRE(textLocation.columnNumber == 0);
        REQUIRE(textLocation.highlight == "(empty text)");
    }

    TEST_METHOD(one_line_text_with_token_at_the_end)
    {
        const auto textLocation = getTextLocation("line", 4, 4);

        REQUIRE(textLocation.lineNumber == 1);
        REQUIRE(textLocation.columnNumber == 5);
        REQUIRE(textLocation.highlight == "line\n    ^ (end of text)");
    }

    TEST_METHOD(one_line_text_with_token_at_the_beginning)
    {
        const auto textLocation = getTextLocation("Single line.", 0, 0);

        REQUIRE(textLocation.lineNumber == 1);
        REQUIRE(textLocation.columnNumber == 1);
        REQUIRE(textLocation.highlight == "Single line.\n^");
    }

    TEST_METHOD(multiline_text_with_token_on_first_line)
    {
        const auto textLocation = getTextLocation("First line.\nSecond line.\nThird line.", 0, 5);

        REQUIRE(textLocation.lineNumber == 1);
        REQUIRE(textLocation.columnNumber == 1);
        REQUIRE(textLocation.highlight == "First line.\n^~~~~");
    }

    TEST_METHOD(multiline_text_with_token_on_second_line)
    {
        const auto textLocation = getTextLocation("First line.\nSecond line here.\nThe third line.", 19, 23);

        REQUIRE(textLocation.lineNumber == 2);
        REQUIRE(textLocation.columnNumber == 8);
        REQUIRE(textLocation.highlight == "Second line here.\n       ^~~~");
    }

    TEST_METHOD(multiline_text_with_token_on_third_line)
    {
        const auto textLocation = getTextLocation("First line.\nSecond line here.\nThe third line.", 40, 45);

        REQUIRE(textLocation.lineNumber == 3);
        REQUIRE(textLocation.columnNumber == 11);
        REQUIRE(textLocation.highlight == "The third line.\n          ^~~~~");
    }
};
