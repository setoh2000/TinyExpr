#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>
#include "../TinyExpr.hpp"

namespace te = tinyexpr;

// ---------------------------------------------------------------------------
// Generic test case
// ---------------------------------------------------------------------------
template<typename T>
struct TestCase {
    std::string expr;
    std::map<std::string, T> vars;
    T expected;
    bool expectException;
    std::string expectMessage;

    TestCase(const std::string &e, const std::map<std::string, T> &v, T ex,
             bool exExc = false, const std::string &msg = "")
        : expr(e), vars(v), expected(ex), expectException(exExc), expectMessage(msg) {}
};

// ---------------------------------------------------------------------------
// Generic test runner — works for any TinyExprT<T> specialization
// ---------------------------------------------------------------------------
template<typename Eval>
void runTests(const std::string &label,
              const std::vector<TestCase<typename Eval::Type>> &tests,
              int &passed, int &failed)
{
    using T = typename Eval::Type;
    Eval evaluator;

    for (size_t i = 0; i < tests.size(); ++i) {
        const auto &tc = tests[i];
        try {
            T got = evaluator.evaluate(tc.expr, tc.vars);
            if (tc.expectException) {
                std::cout << "FAIL" << label << "[" << i << "] expected exception but got "
                          << static_cast<long long>(got) << " -- expr='" << tc.expr << "'\n";
                ++failed;
            } else if (got != tc.expected) {
                std::cout << "FAIL" << label << "[" << i << "] " << tc.expr
                          << " => expected=" << static_cast<long long>(tc.expected)
                          << " got=" << static_cast<long long>(got) << "\n";
                ++failed;
            } else {
                ++passed;
            }
        } catch (const std::exception &e) {
            if (!tc.expectException) {
                std::cout << "FAIL" << label << "[" << i << "] unexpected exception for '"
                          << tc.expr << "': " << e.what() << "\n";
                ++failed;
            } else if (!tc.expectMessage.empty() &&
                       std::string(e.what()).find(tc.expectMessage) == std::string::npos) {
                std::cout << "FAIL" << label << "[" << i << "] exception message mismatch for '"
                          << tc.expr << "' got='" << e.what()
                          << "' expected_contains='" << tc.expectMessage << "'\n";
                ++failed;
            } else {
                ++passed;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Test cases
// ---------------------------------------------------------------------------
using TC64 = TestCase<te::TinyExpr::Type>;
using TC32 = TestCase<te::TinyExpr32::Type>;
using TC16 = TestCase<te::TinyExpr16::Type>;
using TC8  = TestCase<te::TinyExpr8::Type>;

static const std::vector<TC64> tests64 = {
    {"-1", {}, -1},
    {"0", {}, 0},
    {"1", {}, 1},
    {"1+2*3", {}, 7},
    {"0x10 + 1", {}, 17},
    {"x + 3", {{"x",2}}, 5},
    {"-5 + 2", {}, -3},
        
        // bitwise operators
        {"1 & 3", {}, 1},
        {"1 | 2", {}, 3},
        {"1 ^ 3", {}, 2},
        {"~0", {}, -1},

        // Test bitwise NOT with a specific pattern
        // (needs masking to ensure it works correctly with 32-bit values)
        {"0xffffffff & ~0xa5a5a5a5", {}, 0x5a5a5a5a},

        // test 64-bit unsigned literal
        {"0xffffffffffffffff", {}, -1},  
        {"2 * -0xffffffffffffffff", {}, 2},  

        // Disabled: behavior of signed overflow (0xffffffffffffffff + 2) is undefined in C/C++.
        //{"0xffffffffffffffff + 2", {}, 1}, 

        // bitwise shifts
        {"4 << 1", {}, 8},
        {"8 >> 2", {}, 2},

        // Ternary operator
        {"1 ? 2 : 3", {}, 2},
        {"0 ? 2 : 3", {}, 3},
        
        // Parentheses and operator precedence
        {"(2+3) * 4", {}, 20},

        // comparison operators
        {"5 == 5", {}, 1},
        {"5 != 4", {}, 1},
        {"5 < 6", {}, 1},
        {"7 > 3", {}, 1},
        {"7 <= 7", {}, 1},
        {"-7 >= -7", {}, 1},
        {"-8 <= 8", {}, 1},
        {"7 <= 0", {}, 0},
        {"7 >= -2", {}, 1},
        {"10 / 2", {}, 5},
        // logical operators and short-circuiting
        {"(3!=2)", {}, 1},
        {"(19!=19)", {}, 0},
        {"1 && 1", {}, 1},
        {"1 && 0", {}, 0},
        {"0 && 1/0", {}, 0},
        {"1 || 0", {}, 1},
        {"0 || 1", {}, 1},
        {"1 || 1/0", {}, 1},
        {"0x1 && 0x7", {}, 1},  // logical AND operation
        {"0x80 || 0x2", {}, 1},  // logical OR operation
        {"!0", {}, 1},  // logical NOT operation
        {"!1", {}, 0},
        {"!-100", {}, 0},
        {"!999", {}, 0},
        {"!(100)", {}, 0},
        {"!(999)", {}, 0},
        // unary minus
        {"-(100)", {}, -100},
        {"-(-999)", {}, 999},
        // Ternary operator with variables
        {"a?b:c", {{"a",0},{"b",1},{"c",2}}, 2},
        {"a ? b : c", {{"a",0},{"b",1},{"c",2}}, 2},
        {"_foo + _bar * 3", {{"_foo",1},{"_bar",2}}, 7},
        {"(val1+val2) * 3", {{"val1",2},{"val2",3}}, 15},
        {"(b$y+a_x)*3", {{"b$y",2},{"a_x",3}}, 15},

    // exceptions
    {"1/0", {}, 0, true, "Div by zero"},
    {"undef + 1", {}, 0, true, "Undefined variable: undef"},
};

static const std::vector<TC32> tests32 = {
    {"-1", {}, -1},
    {"0", {}, 0},
    {"1+2*3", {}, 7},
    {"x + 3", {{"x",2}}, 5},
    {"1 & 3", {}, 1},
    {"1 | 2", {}, 3},
    {"1 ^ 3", {}, 2},
    {"~0", {}, -1},
    {"0xffffffff", {}, -1},          // truncated to int → -1
    {"4 << 1", {}, 8},
    {"8 >> 2", {}, 2},
    {"1 ? 2 : 3", {}, 2},
    {"(2+3) * 4", {}, 20},
    {"5 == 5", {}, 1},
    {"1 && 0", {}, 0},
    {"0 && 1/0", {}, 0},
    {"_foo + _bar * 3", {{"_foo",1},{"_bar",2}}, 7},
    {"(b$y+a_x)*3", {{"b$y",2},{"a_x",3}}, 15},
    {"1/0", {}, 0, true, "Div by zero"},
    {"undef + 1", {}, 0, true, "Undefined variable: undef"},
};

static const std::vector<TC16> tests16 = {
    {"-1", {}, -1},
    {"0", {}, 0},
    {"1+2*3", {}, 7},
    {"x + 3", {{"x",2}}, 5},
    {"1 & 3", {}, 1},
    {"1 | 2", {}, 3},
    {"1 ^ 3", {}, 2},
    {"~0", {}, -1},
    {"0xffff", {}, -1},              // truncated to short → -1
    {"4 << 1", {}, 8},
    {"8 >> 2", {}, 2},
    {"1 ? 2 : 3", {}, 2},
    {"(2+3) * 4", {}, 20},
    {"5 == 5", {}, 1},
    {"1 && 0", {}, 0},
    {"0 && 1/0", {}, 0},
    {"_foo + _bar * 3", {{"_foo",1},{"_bar",2}}, 7},
    {"1/0", {}, 0, true, "Div by zero"},
    {"undef + 1", {}, 0, true, "Undefined variable: undef"},
};

static const std::vector<TC8> tests8 = {
    {"-1", {}, -1},
    {"0", {}, 0},
    {"1+2*3", {}, 7},
    {"0x70+14", {}, 0x7e},
    {"0x8F+1", {}, (char)0x90},
    {"1+0xFF", {}, 0},
    {"1-3", {}, (char)0xfe},
    {"x + 3", {{"x",2}}, 5},
    {"1 & 3", {}, 1},
    {"1 | 2", {}, 3},
    {"1 ^ 3", {}, 2},
    {"~0", {}, -1},
    {"128", {}, -128},        // truncated to signed char → -128
    {"0xff", {}, -1},         // truncated to signed char → -1
    {"4 << 1", {}, 8},
    {"8 >> 2", {}, 2},
    {"1 ? 2 : 3", {}, 2},
    {"(2+3) * 4", {}, 20},
    {"5 == 5", {}, 1},
    {"1 && 0", {}, 0},
    {"0 && 1/0", {}, 0},
    {"_foo + _bar * 3", {{"_foo",1},{"_bar",2}}, 7},
    {"1/0", {}, 0, true, "Div by zero"},
    {"undef + 1", {}, 0, true, "Undefined variable: undef"},
};

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main() {
    int passed = 0, failed = 0;

    runTests<te::TinyExpr>  ("default", tests64, passed, failed);
    runTests<te::TinyExpr64>("64", tests64, passed, failed);
    runTests<te::TinyExpr32>("32", tests32, passed, failed);
    runTests<te::TinyExpr16>("16", tests16, passed, failed);
    runTests<te::TinyExpr8> ("8",  tests8,  passed, failed);

    std::cout << "\nResults: passed=" << passed << " failed=" << failed << "\n";
    return (failed == 0) ? 0 : 1;
}
