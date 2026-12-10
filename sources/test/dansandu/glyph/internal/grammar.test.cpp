#include "dansandu/glyph/internal/grammar.hpp"
#include "dansandu/ballotin/container.hpp"
#include "dansandu/glyph/error.hpp"
#include "dansandu/glyph/symbol.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <map>
#include <string>
#include <vector>

using dansandu::glyph::error::GrammarError;
using dansandu::glyph::internal::grammar::Grammar;
using dansandu::glyph::internal::grammar::removeComments;
using dansandu::glyph::internal::rule::Rule;
using dansandu::glyph::symbol::Symbol;

TEST_CLASS(GrammarTest)
{
public:
    TEST_METHOD(comment_removal)
    {
        REQUIRE(removeComments("") == "");

        REQUIRE(removeComments("Not a comment") == "Not a comment");

        REQUIRE(removeComments("/* comment */Not a comment") == "Not a comment");

        REQUIRE(removeComments("Not a comment/* comment */") == "Not a comment");

        REQUIRE(removeComments("Prefix/* comment */ */") == "Prefix */");

        REQUIRE(removeComments("/* /* comment */Suffix") == "Suffix");

        REQUIRE_THROW(GrammarError, removeComments("Start /*Sums -> Sums"));

        const auto text = R"(
            /*0*/ Start -> S      /* first production rule */
            /*1*/ S     -> SS     /* some 
            multiline 
            explanation *//*2*/ SS    -> value  /* more details */
        )";

        const auto expected = R"(
             Start -> S      
             S     -> SS     
 SS    -> value  
        )";

        REQUIRE(removeComments(text) == expected);
    }

    TEST_METHOD(invalid_grammars)
    {
        REQUIRE_THROW(GrammarError, Grammar{"Start Sums -> Sums"});

        REQUIRE_THROW(GrammarError, Grammar{"Sums Sums"});

        REQUIRE_THROW(GrammarError, Grammar{"Sums -> Products Products -> Value"});

        REQUIRE_THROW(GrammarError, Grammar{"Sums0 -> Value"});

        REQUIRE_THROW(GrammarError, Grammar{"Sums -> Value$"});

        REQUIRE_THROW(GrammarError, Grammar{"Sums -> Value + Value"});

        REQUIRE_THROW(GrammarError, Grammar{"Start -> S\nStart -> SS"});

        REQUIRE_THROW(GrammarError, Grammar{"S -> SS\nStart -> SS"});

        REQUIRE_THROW(GrammarError, Grammar{"Start -> Sums\nSums -> Start"});
    }

    TEST_METHOD(function_call_grammar_rules)
    {
        const auto grammar = getFunctionCallGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto S = grammar.getSymbol("S");
        const auto Sum = grammar.getSymbol("Sum");
        const auto Value = grammar.getSymbol("Value");
        const auto ParametersBegin = grammar.getSymbol("ParametersBegin");
        const auto Parameters = grammar.getSymbol("Parameters");
        const auto add = grammar.getSymbol("add");
        const auto number = grammar.getSymbol("number");
        const auto id = grammar.getSymbol("id");
        const auto parenthesesStart = grammar.getSymbol("parenthesesStart");
        const auto parenthesesEnd = grammar.getSymbol("parenthesesEnd");
        const auto comma = grammar.getSymbol("comma");

        const auto expectedRules = std::vector<Rule>{
            Rule{Start, {S}},
            Rule{S, {Sum}},
            Rule{S, {}},
            Rule{Sum, {Sum, add, Value}},
            Rule{Sum, {Value}},
            Rule{Value, {number}},
            Rule{Value, {id}},
            Rule{Value, {id, parenthesesStart, ParametersBegin, Parameters, parenthesesEnd}},
            Rule{ParametersBegin, {}},
            Rule{Parameters, {Parameters, comma, Sum}},
            Rule{Parameters, {Sum}},
        };

        REQUIRE(grammar.getRules() == expectedRules);
    }

    TEST_METHOD(function_call_grammar_special_symbols)
    {
        const auto grammar = getFunctionCallGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto end = grammar.getSymbol("$");
        const auto empty = grammar.getSymbol("");

        REQUIRE(grammar.getStartSymbol() == Start);

        REQUIRE(grammar.getEndOfStringSymbol() == end);

        REQUIRE(grammar.getEmptySymbol() == empty);
    }

    TEST_METHOD(function_call_grammar_identifiers)
    {
        const auto grammar = getFunctionCallGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto S = grammar.getSymbol("S");
        const auto Sum = grammar.getSymbol("Sum");
        const auto Value = grammar.getSymbol("Value");
        const auto ParametersBegin = grammar.getSymbol("ParametersBegin");
        const auto Parameters = grammar.getSymbol("Parameters");
        const auto end = grammar.getSymbol("$");
        const auto empty = grammar.getSymbol("");
        const auto add = grammar.getSymbol("add");
        const auto number = grammar.getSymbol("number");
        const auto id = grammar.getSymbol("id");
        const auto parenthesesStart = grammar.getSymbol("parenthesesStart");
        const auto parenthesesEnd = grammar.getSymbol("parenthesesEnd");
        const auto comma = grammar.getSymbol("comma");

        REQUIRE(grammar.getIdentifier(Start) == "Start");

        REQUIRE(grammar.getIdentifier(S) == "S");

        REQUIRE(grammar.getIdentifier(Sum) == "Sum");

        REQUIRE(grammar.getIdentifier(Value) == "Value");

        REQUIRE(grammar.getIdentifier(ParametersBegin) == "ParametersBegin");

        REQUIRE(grammar.getIdentifier(Parameters) == "Parameters");

        REQUIRE(grammar.getIdentifier(add) == "add");

        REQUIRE(grammar.getIdentifier(number) == "number");

        REQUIRE(grammar.getIdentifier(id) == "id");

        REQUIRE(grammar.getIdentifier(empty) == "");

        REQUIRE(grammar.getIdentifier(end) == "$");

        REQUIRE(grammar.getIdentifier(parenthesesStart) == "parenthesesStart");

        REQUIRE(grammar.getIdentifier(parenthesesEnd) == "parenthesesEnd");

        REQUIRE(grammar.getIdentifier(comma) == "comma");
    }

    TEST_METHOD(function_call_grammar_non_terminals)
    {
        const auto grammar = getFunctionCallGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto S = grammar.getSymbol("S");
        const auto Sum = grammar.getSymbol("Sum");
        const auto Value = grammar.getSymbol("Value");
        const auto ParametersBegin = grammar.getSymbol("ParametersBegin");
        const auto Parameters = grammar.getSymbol("Parameters");

        REQUIRE(grammar.isNonTerminal(Start));

        REQUIRE(grammar.isNonTerminal(Sum));

        REQUIRE(grammar.isNonTerminal(Value));

        REQUIRE(grammar.isNonTerminal(S));

        REQUIRE(grammar.isNonTerminal(ParametersBegin));

        REQUIRE(grammar.isNonTerminal(Parameters));
    }

    TEST_METHOD(function_call_grammar_terminals)
    {
        const auto grammar = getFunctionCallGrammar();

        const auto end = grammar.getSymbol("$");
        const auto empty = grammar.getSymbol("");
        const auto add = grammar.getSymbol("add");
        const auto number = grammar.getSymbol("number");
        const auto id = grammar.getSymbol("id");
        const auto parenthesesStart = grammar.getSymbol("parenthesesStart");
        const auto parenthesesEnd = grammar.getSymbol("parenthesesEnd");
        const auto comma = grammar.getSymbol("comma");

        REQUIRE(grammar.isTerminal(add));

        REQUIRE(grammar.isTerminal(number));

        REQUIRE(grammar.isTerminal(id));

        REQUIRE(grammar.isTerminal(end));

        REQUIRE(grammar.isTerminal(empty));

        REQUIRE(grammar.isTerminal(parenthesesStart));

        REQUIRE(grammar.isTerminal(parenthesesEnd));

        REQUIRE(grammar.isTerminal(comma));
    }

    TEST_METHOD(nullable_sequence_grammar_rules)
    {
        const auto grammar = getNullableSequenceGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto A = grammar.getSymbol("A");
        const auto B = grammar.getSymbol("B");
        const auto C = grammar.getSymbol("C");
        const auto D = grammar.getSymbol("D");
        const auto a = grammar.getSymbol("a");
        const auto b = grammar.getSymbol("b");
        const auto c = grammar.getSymbol("c");
        const auto d = grammar.getSymbol("d");

        const auto expectedRules = std::vector<Rule>{Rule{Start, {A, B, C, D}},
                                                     Rule{A, {a}},
                                                     Rule{A, {}},
                                                     Rule{B, {C, D}},
                                                     Rule{B, {b}},
                                                     Rule{C, {c}},
                                                     Rule{C, {}},
                                                     Rule{D, {A, a}},
                                                     Rule{D, {d}},
                                                     Rule{D, {}}};

        REQUIRE(grammar.getRules() == expectedRules);
    }

    TEST_METHOD(nullable_sequence_grammar_special_symbols)
    {
        const auto grammar = getNullableSequenceGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto end = grammar.getSymbol("$");
        const auto empty = grammar.getSymbol("");

        REQUIRE(grammar.getStartSymbol() == Start);

        REQUIRE(grammar.getEndOfStringSymbol() == end);

        REQUIRE(grammar.getEmptySymbol() == empty);
    }

    TEST_METHOD(nullable_sequence_grammar_non_terminals)
    {
        const auto grammar = getNullableSequenceGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto A = grammar.getSymbol("A");
        const auto B = grammar.getSymbol("B");
        const auto C = grammar.getSymbol("C");
        const auto D = grammar.getSymbol("D");

        REQUIRE(grammar.isNonTerminal(Start));

        REQUIRE(grammar.isNonTerminal(A));

        REQUIRE(grammar.isNonTerminal(B));

        REQUIRE(grammar.isNonTerminal(C));

        REQUIRE(grammar.isNonTerminal(D));
    }

    TEST_METHOD(nullable_sequence_grammar_terminals)
    {
        const auto grammar = getNullableSequenceGrammar();

        const auto end = grammar.getSymbol("$");
        const auto empty = grammar.getSymbol("");
        const auto a = grammar.getSymbol("a");
        const auto b = grammar.getSymbol("b");
        const auto c = grammar.getSymbol("c");
        const auto d = grammar.getSymbol("d");

        REQUIRE(grammar.isTerminal(end));

        REQUIRE(grammar.isTerminal(empty));

        REQUIRE(grammar.isTerminal(a));

        REQUIRE(grammar.isTerminal(b));

        REQUIRE(grammar.isTerminal(c));

        REQUIRE(grammar.isTerminal(d));
    }

    TEST_METHOD(nullable_sequence_grammar_identifiers)
    {
        const auto grammar = getNullableSequenceGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto A = grammar.getSymbol("A");
        const auto B = grammar.getSymbol("B");
        const auto C = grammar.getSymbol("C");
        const auto D = grammar.getSymbol("D");
        const auto end = grammar.getSymbol("$");
        const auto empty = grammar.getSymbol("");
        const auto a = grammar.getSymbol("a");
        const auto b = grammar.getSymbol("b");
        const auto c = grammar.getSymbol("c");
        const auto d = grammar.getSymbol("d");

        REQUIRE(grammar.getIdentifier(Start) == "Start");

        REQUIRE(grammar.getIdentifier(A) == "A");

        REQUIRE(grammar.getIdentifier(B) == "B");

        REQUIRE(grammar.getIdentifier(C) == "C");

        REQUIRE(grammar.getIdentifier(D) == "D");

        REQUIRE(grammar.getIdentifier(end) == "$");

        REQUIRE(grammar.getIdentifier(empty) == "");

        REQUIRE(grammar.getIdentifier(a) == "a");

        REQUIRE(grammar.getIdentifier(b) == "b");

        REQUIRE(grammar.getIdentifier(c) == "c");

        REQUIRE(grammar.getIdentifier(d) == "d");
    }

    TEST_METHOD(nullable_sequence_grammar_terminal_lookup)
    {
        const auto grammar = getNullableSequenceGrammar();

        const auto a = grammar.getSymbol("a");
        const auto b = grammar.getSymbol("b");
        const auto c = grammar.getSymbol("c");
        const auto d = grammar.getSymbol("d");

        REQUIRE(grammar.getTerminalSymbol("a") == a);

        REQUIRE(grammar.getTerminalSymbol("b") == b);

        REQUIRE(grammar.getTerminalSymbol("c") == c);

        REQUIRE(grammar.getTerminalSymbol("d") == d);

        REQUIRE_THROW(GrammarError, grammar.getTerminalSymbol(""));

        REQUIRE_THROW(GrammarError, grammar.getTerminalSymbol("$"));
    }

    TEST_METHOD(indirect_left_recursion_grammar_rules)
    {
        const auto grammar = getIndirectLeftRecursionGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto A = grammar.getSymbol("A");
        const auto B = grammar.getSymbol("B");
        const auto a = grammar.getSymbol("a");
        const auto b = grammar.getSymbol("b");

        const auto expectedRules =
            std::vector<Rule>{Rule{Start, {A}}, Rule{A, {B, a}}, Rule{B, {A, b}}, Rule{B, {b}}, Rule{B, {}}};

        REQUIRE(grammar.getRules() == expectedRules);
    }

    TEST_METHOD(indirect_left_recursion_grammar_non_terminals)
    {
        const auto grammar = getIndirectLeftRecursionGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto A = grammar.getSymbol("A");
        const auto B = grammar.getSymbol("B");

        REQUIRE(grammar.isNonTerminal(Start));

        REQUIRE(grammar.isNonTerminal(A));

        REQUIRE(grammar.isNonTerminal(B));
    }

    TEST_METHOD(indirect_left_recursion_grammar_terminals)
    {
        const auto grammar = getIndirectLeftRecursionGrammar();

        const auto end = grammar.getSymbol("$");
        const auto empty = grammar.getSymbol("");
        const auto a = grammar.getSymbol("a");
        const auto b = grammar.getSymbol("b");

        REQUIRE(grammar.isTerminal(end));

        REQUIRE(grammar.isTerminal(empty));

        REQUIRE(grammar.isTerminal(a));

        REQUIRE(grammar.isTerminal(b));
    }

    TEST_METHOD(indirect_left_recursion_grammar_identifiers)
    {
        const auto grammar = getIndirectLeftRecursionGrammar();

        const auto Start = grammar.getSymbol("Start");
        const auto A = grammar.getSymbol("A");
        const auto B = grammar.getSymbol("B");
        const auto end = grammar.getSymbol("$");
        const auto empty = grammar.getSymbol("");
        const auto a = grammar.getSymbol("a");
        const auto b = grammar.getSymbol("b");

        REQUIRE(grammar.getIdentifier(Start) == "Start");

        REQUIRE(grammar.getIdentifier(A) == "A");

        REQUIRE(grammar.getIdentifier(B) == "B");

        REQUIRE(grammar.getIdentifier(end) == "$");

        REQUIRE(grammar.getIdentifier(empty) == "");

        REQUIRE(grammar.getIdentifier(a) == "a");

        REQUIRE(grammar.getIdentifier(b) == "b");
    }

private:
    static Grammar getFunctionCallGrammar()
    {
        return Grammar{R"(
            Start -> S
            S     -> Sum
            S     ->
            Sum   -> Sum add Value
            Sum   -> Value
            Value -> number
            Value -> id
            Value -> id parenthesesStart ParametersBegin Parameters parenthesesEnd
            ParametersBegin ->
            Parameters -> Parameters comma Sum
            Parameters -> Sum
        )"};
    }

    static Grammar getNullableSequenceGrammar()
    {
        return Grammar{R"(
            Start -> A B C D
            A -> a
            A ->
            B -> C D
            B -> b
            C -> c
            C ->
            D -> A a
            D -> d
            D ->
        )"};
    }

    static Grammar getIndirectLeftRecursionGrammar()
    {
        return Grammar{R"(
            Start -> A
            A -> B a
            B -> A b
            B -> b
            B ->
        )"};
    }
};
