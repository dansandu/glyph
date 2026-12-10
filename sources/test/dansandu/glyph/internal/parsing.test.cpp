#include "dansandu/glyph/internal/parsing.hpp"
#include "dansandu/glyph/error.hpp"
#include "dansandu/glyph/internal/grammar.hpp"
#include "dansandu/glyph/internal/parsing_table.hpp"
#include "dansandu/glyph/node.hpp"
#include "dansandu/glyph/regex_tokenizer.hpp"
#include "dansandu/glyph/token.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <vector>

using dansandu::glyph::error::SyntaxError;
using dansandu::glyph::internal::automaton::getAutomaton;
using dansandu::glyph::internal::grammar::Grammar;
using dansandu::glyph::internal::parsing::parse;
using dansandu::glyph::internal::parsing_table::getClr1ParsingTable;
using dansandu::glyph::node::Node;
using dansandu::glyph::regex_tokenizer::RegexTokenizer;
using dansandu::glyph::token::Token;

TEST_CLASS(ParsingTest)
{
public:
    TEST_METHOD(arithmetic_grammar_successful_parse)
    {
        const auto grammar = getArithmeticGrammar();
        const auto tokenizer = getArithmeticTokenizer(grammar);
        const auto parsingTable = getClr1ParsingTable(grammar, getAutomaton(grammar));

        const auto identifier = grammar.getSymbol("identifier");
        const auto plus = grammar.getSymbol("plus");
        const auto multiply = grammar.getSymbol("multiply");
        const auto number = grammar.getSymbol("number");

        const auto text = "a * b + 10";

        const auto nodes = parse(text, tokenizer.tokenize(text), parsingTable, grammar);

        const auto expectedNodes = std::vector<Node>{Node{Token{identifier, 0, 1}},
                                                     Node{8},
                                                     Node{5},
                                                     Node{4},
                                                     Node{Token{multiply, 2, 3}},
                                                     Node{Token{identifier, 4, 5}},
                                                     Node{8},
                                                     Node{5},
                                                     Node{3},
                                                     Node{2},
                                                     Node{Token{plus, 6, 7}},
                                                     Node{Token{number, 8, 10}},
                                                     Node{7},
                                                     Node{5},
                                                     Node{4},
                                                     Node{1},
                                                     Node{0}};

        REQUIRE(nodes == expectedNodes);
    }

    TEST_METHOD(arithmetic_grammar_failed_parse)
    {
        const auto grammar = getArithmeticGrammar();
        const auto tokenizer = getArithmeticTokenizer(grammar);
        const auto parsingTable = getClr1ParsingTable(grammar, getAutomaton(grammar));

        {
            const auto text = "a *";

            REQUIRE_THROW(SyntaxError, parse(text, tokenizer.tokenize(text), parsingTable, grammar));
        }

        {
            const auto text = "* 2";

            REQUIRE_THROW(SyntaxError, parse(text, tokenizer.tokenize(text), parsingTable, grammar));
        }

        {
            const auto text = "+ * a";

            REQUIRE_THROW(SyntaxError, parse(text, tokenizer.tokenize(text), parsingTable, grammar));
        }

        {
            const auto text = "x y";

            REQUIRE_THROW(SyntaxError, parse(text, tokenizer.tokenize(text), parsingTable, grammar));
        }
    }

    TEST_METHOD(indirect_left_recursion_grammar_successful_parse)
    {
        const auto grammar = getIndirectLeftRecursionGrammar();
        const auto tokenizer = getIndirectLeftRecursionTokenizer(grammar);
        const auto parsingTable = getClr1ParsingTable(grammar, getAutomaton(grammar));

        const auto a = grammar.getSymbol("a");
        const auto b = grammar.getSymbol("b");

        const auto text = "ababa";

        const auto nodes = parse(text, tokenizer.tokenize(text), parsingTable, grammar);

        const auto expected = std::vector<Node>{Node{4}, Node{Token{a, 0, 1}}, Node{1}, Node{Token{b, 1, 2}},
                                                Node{2}, Node{Token{a, 2, 3}}, Node{1}, Node{Token{b, 3, 4}},
                                                Node{2}, Node{Token{a, 4, 5}}, Node{1}, Node{0}};

        REQUIRE(nodes == expected);
    }

    TEST_METHOD(indirect_left_recursion_grammar_failed_parse)
    {
        const auto grammar = getIndirectLeftRecursionGrammar();
        const auto tokenizer = getIndirectLeftRecursionTokenizer(grammar);
        const auto parsingTable = getClr1ParsingTable(grammar, getAutomaton(grammar));

        {
            const auto text = "aa";

            REQUIRE_THROW(SyntaxError, parse(text, tokenizer.tokenize(text), parsingTable, grammar));
        }

        {
            const auto text = "aaba";

            REQUIRE_THROW(SyntaxError, parse(text, tokenizer.tokenize(text), parsingTable, grammar));
        }
    }

private:
    static Grammar getArithmeticGrammar()
    {
        return Grammar{R"(
            /*0*/ Start       -> Sums
            /*1*/ Sums        -> Sums plus Products
            /*2*/ Sums        -> Products
            /*3*/ Products    -> Products multiply SignedValue
            /*4*/ Products    -> SignedValue
            /*5*/ SignedValue -> Value
            /*6*/ SignedValue -> plus Value
            /*7*/ Value       -> number
            /*8*/ Value       -> identifier
        )"};
    }

    static RegexTokenizer getArithmeticTokenizer(const Grammar& grammar)
    {
        return RegexTokenizer{{{grammar.getSymbol("identifier"), "[a-z]\\w*"},
                               {grammar.getSymbol("number"), "([1-9]\\d*|0)(\\.\\d+)?"},
                               {grammar.getSymbol("plus"), "\\+"},
                               {grammar.getSymbol("multiply"), "\\*"},
                               {grammar.getDiscardedSymbolPlaceholder(), "\\s+"}}};
    }

    static Grammar getIndirectLeftRecursionGrammar()
    {
        return Grammar{R"(
            /*0*/ Start -> A
            /*1*/ A -> B a
            /*2*/ B -> A b
            /*3*/ B -> b
            /*4*/ B ->
        )"};
    }

    static RegexTokenizer getIndirectLeftRecursionTokenizer(const Grammar& grammar)
    {
        return RegexTokenizer{{{grammar.getSymbol("a"), "a"}, {grammar.getSymbol("b"), "b"}}};
    }
};
