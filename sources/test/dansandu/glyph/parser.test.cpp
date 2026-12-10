#include "dansandu/glyph/parser.hpp"
#include "dansandu/glyph/error.hpp"
#include "dansandu/glyph/node.hpp"
#include "dansandu/glyph/regex_tokenizer.hpp"
#include "dansandu/glyph/token.hpp"
#include "dansandu/journey/exception.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <cmath>
#include <map>
#include <sstream>
#include <string>

using dansandu::glyph::error::SyntaxError;
using dansandu::glyph::node::Node;
using dansandu::glyph::parser::Parser;
using dansandu::glyph::regex_tokenizer::RegexTokenizer;
using dansandu::glyph::token::Token;
using dansandu::radiance::Tolerance;

template<typename T>
auto pop(std::vector<T>& stack)
{
    auto value = std::move(stack.at(stack.size() - 1));
    stack.pop_back();
    return value;
}

// clang-format off
class ArithmeticParser
{
public:
    ArithmeticParser()
        : parser_{R"(
            /* 0*/ Start -> Sums
            /* 1*/ Sums  -> Sums plus Products
            /* 2*/ Sums  -> Sums minus Products
            /* 3*/ Sums  -> Products
            /* 4*/ Products -> Products multiply Signed
            /* 5*/ Products -> Products divide Signed
            /* 6*/ Products -> Signed
            /* 7*/ Signed -> plus Exponentials
            /* 8*/ Signed -> minus Exponentials
            /* 9*/ Signed -> Exponentials
            /*10*/ Exponentials -> Value power Signed
            /*11*/ Exponentials -> Value
            /*12*/ Value -> identifier
            /*13*/ Value -> number
            /*14*/ Value -> identifier parenthesesStart Sums parenthesesEnd
            /*15*/ Value -> parenthesesStart Sums parenthesesEnd
          )"},
          tokenizer_{{{parser_.getTerminalSymbol("plus"),             "\\+"},
                      {parser_.getTerminalSymbol("minus"),            "\\-"},
                      {parser_.getTerminalSymbol("multiply"),         "\\*"},
                      {parser_.getTerminalSymbol("divide"),           "\\/"},
                      {parser_.getTerminalSymbol("power"),            "\\^"},
                      {parser_.getTerminalSymbol("identifier"),       "[a-zA-Z]\\w*"},
                      {parser_.getTerminalSymbol("number"),           "([1-9]\\d*|0)(\\.\\d+)?"},
                      {parser_.getTerminalSymbol("parenthesesStart"), "\\("},
                      {parser_.getTerminalSymbol("parenthesesEnd"),   "\\)"},
                      {parser_.getDiscardedSymbolPlaceholder(),       "\\s+"}}}
    {
    }

    double evaluate(const std::map<std::string, double (*)(double)>& functions,
                    const std::map<std::string, double>& variables,
                    const std::string_view formula) const
    {
        const auto identifier = parser_.getTerminalSymbol("identifier");
        const auto number = parser_.getTerminalSymbol("number");

        const auto nodes = parser_.parse(formula, tokenizer_);

        auto tokensStack = std::vector<Token>{};
        auto valuesStack = std::vector<double>{};

        for (const auto& node : nodes)
        {
            if (node.isToken())
            {
                const auto token = node.getToken();
                if (token.getSymbol() == identifier || token.getSymbol() == number)
                {
                    tokensStack.push_back(token);
                }
            }
            else
            {
                switch (node.getRuleIndex())
                {
                case 0:
                    break;
                case 1:
                {
                    const auto rhs = pop(valuesStack);
                    const auto lhs = pop(valuesStack);
                    valuesStack.push_back(lhs + rhs);
                    break;
                }
                case 2:
                {
                    const auto rhs = pop(valuesStack);
                    const auto lhs = pop(valuesStack);
                    valuesStack.push_back(lhs - rhs);
                    break;
                }
                case 3:
                    break;
                case 4:
                {
                    const auto rhs = pop(valuesStack);
                    const auto lhs = pop(valuesStack);
                    valuesStack.push_back(lhs * rhs);
                    break;
                }
                case 5:
                {
                    const auto rhs = pop(valuesStack);
                    const auto lhs = pop(valuesStack);
                    valuesStack.push_back(lhs / rhs);
                    break;
                }
                case 6:
                    break;
                case 7:
                    break;
                case 8:
                {
                    const auto value = pop(valuesStack);
                    valuesStack.push_back(-value);
                    break;
                }
                case 9:
                    break;
                case 10:
                {
                    const auto rhs = pop(valuesStack);
                    const auto lhs = pop(valuesStack);
                    valuesStack.push_back(std::pow(lhs, rhs));
                    break;
                }
                case 11:
                    break;
                case 12:
                {
                    const auto token = pop(tokensStack);
                    const auto id = std::string{formula.begin() + token.begin(), formula.begin() + token.end()};
                    valuesStack.push_back(variables.at(id));
                    break;
                }
                case 13:
                {
                    const auto token = pop(tokensStack);
                    const auto nr = std::string{formula.begin() + token.begin(), formula.begin() + token.end()};
                    valuesStack.push_back(std::stod(nr));
                    break;
                }
                case 14:
                {
                    const auto token = pop(tokensStack);
                    const auto argument = pop(valuesStack);
                    const auto function = std::string{formula.begin() + token.begin(), formula.begin() + token.end()};
                    valuesStack.push_back(functions.at(function)(argument));
                    break;
                }
                case 15:
                    break;
                default:
                    THROW(std::logic_error, "unrecognized rule index: ", node.getRuleIndex());
                }
            }
        }

        if (!tokensStack.empty())
        {
            THROW(std::logic_error, "tokens stack was not exhausted");
        }

        if (valuesStack.size() != 1)
        {
            THROW(std::logic_error, "values stack must only contain the result");
        }

        return valuesStack.front();
    }

    void print(std::ostream& stream) const
    {
        parser_.print(stream);
    }

private:
    Parser parser_;
    RegexTokenizer tokenizer_;
};

TEST_CLASS(ParserTest)
{
public:
    TEST_METHOD(arithmetic_parser_evaluation)
    {
        const auto parser = ArithmeticParser{};

        const auto functions = std::map<std::string, double (*)(double)>{
            {"sin", std::sin},
            {"cos", std::cos},
            {"ln", std::log}
        };

        const auto variables = std::map<std::string, double>{
            {"x", 0.5},
            {"y", 50.0},
            {"z", 100.0},
            {"pi", 3.14}
        };

        REQUIRE(parser.evaluate(functions, variables, "z + 20 * y ^ sin(x * pi) * ln(1024) + -100") == Tolerance(6931.46320796));

        REQUIRE(parser.evaluate(functions, variables, "(20 * -z - -y) / (+300.0 + x)") == Tolerance(-6.48918469));

        REQUIRE(parser.evaluate(functions, variables, "-3^2") == Tolerance(-9.0));

        REQUIRE(parser.evaluate(functions, variables, "2^3^2") == Tolerance(512.0));

        REQUIRE(parser.evaluate(functions, variables, "2^-3^2") == Tolerance(0.001953125));

        REQUIRE(parser.evaluate(functions, variables, "-2 + 5") == Tolerance(3.0));

        REQUIRE(parser.evaluate(functions, variables, "-2 * 5") == Tolerance(-10.0));
    }

    TEST_METHOD(arithmetic_parser_syntax_errors)
    {
        const auto parser = ArithmeticParser{};

        REQUIRE_THROW(SyntaxError, parser.evaluate({}, {}, "(50 + 30"));

        REQUIRE_THROW(SyntaxError, parser.evaluate({}, {}, ""));

        REQUIRE_THROW(SyntaxError, parser.evaluate({}, {}, "(50 + 30"));

        REQUIRE_THROW(SyntaxError, parser.evaluate({}, {}, "50+"));
    }

    TEST_METHOD(print)
    {
        const auto parser = Parser{R"(
            Start -> Sums
            Sums  -> Sums plus  identifier
            Sums  -> Sums minus identifier
            Sums  -> identifier
        )"};

        const auto expectedPrint =
R"(Rules:
  Start -> Sums
  Sums -> Sums plus identifier
  Sums -> Sums minus identifier
  Sums -> identifier

First table:
  'Start': ['identifier']
  'Sums': ['identifier']
  '$': ['$']
  '': ['']
  'plus': ['plus']
  'identifier': ['identifier']
  'minus': ['minus']

Automaton:
  States:
    State #0:
      Start -> .Sums , $
      Sums -> .Sums plus identifier , $ plus minus
      Sums -> .Sums minus identifier , $ plus minus
      Sums -> .identifier , $ plus minus

    State #1:
      Start -> Sums . , $
      Sums -> Sums .plus identifier , $ plus minus
      Sums -> Sums .minus identifier , $ plus minus

    State #2:
      Sums -> identifier . , $ plus minus

    State #3:
      Sums -> Sums plus .identifier , $ plus minus

    State #4:
      Sums -> Sums minus .identifier , $ plus minus

    State #5:
      Sums -> Sums plus identifier . , $ plus minus

    State #6:
      Sums -> Sums minus identifier . , $ plus minus

)";

        auto stream = std::stringstream{};

        parser.print(stream);

        REQUIRE(stream.str() == expectedPrint);
    }
};
// clang-format on
