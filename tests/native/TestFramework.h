#pragma once

#include <sstream>
#include <string>
#include <vector>

namespace NativeTests
{
    struct TestFailure
    {
        std::string message;
        explicit TestFailure(const std::string& msg) : message(msg) {}
    };

    typedef void (*TestFn)();

    struct TestEntry
    {
        std::string suite;
        std::string name;
        TestFn fn;

        std::string fullName() const
        {
            return suite + "." + name;
        }
    };

    inline std::vector<TestEntry>& registry()
    {
        static std::vector<TestEntry> tests;
        return tests;
    }

    struct Registrar
    {
        Registrar(const char* suite, const char* name, TestFn fn)
        {
            TestEntry entry;
            entry.suite = suite;
            entry.name = name;
            entry.fn = fn;
            registry().push_back(entry);
        }
    };

    inline void failAt(const char* file, int line, const std::string& detail)
    {
        std::ostringstream oss;
        oss << file << "(" << line << "): " << detail;
        throw TestFailure(oss.str());
    }

    template <typename A, typename B>
    inline void checkEqual(const A& actual, const B& expected, const char* exprA, const char* exprB, const char* file, int line)
    {
        if (!(actual == expected))
        {
            std::ostringstream oss;
            oss << "CHECK_EQ failed: " << exprA << " == " << exprB
                << " (actual: " << actual << ", expected: " << expected << ")";
            failAt(file, line, oss.str());
        }
    }
}

#define TEST_CASE(SuiteName, CaseName) \
    static void test_fn_##SuiteName##_##CaseName(); \
    static NativeTests::Registrar test_reg_##SuiteName##_##CaseName(#SuiteName, #CaseName, &test_fn_##SuiteName##_##CaseName); \
    static void test_fn_##SuiteName##_##CaseName()

#define CHECK(expr) \
    do { \
        if (!(expr)) { \
            NativeTests::failAt(__FILE__, __LINE__, std::string("CHECK failed: ") + #expr); \
        } \
    } while (0)

#define CHECK_EQ(actual, expected) \
    NativeTests::checkEqual((actual), (expected), #actual, #expected, __FILE__, __LINE__)

#define CHECK_STREQ(actual, expected) \
    NativeTests::checkEqual(std::string(actual), std::string(expected), #actual, #expected, __FILE__, __LINE__)
