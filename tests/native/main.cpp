#include "pch.h"
#include "TestFramework.h"

#include <iostream>

int main(int argc, char** argv)
{
    bool listOnly = false;
    std::string filter;

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--list")
        {
            listOnly = true;
        }
        else if (arg == "--filter" && i + 1 < argc)
        {
            filter = argv[++i];
        }
        else
        {
            std::cerr << "Unknown argument: " << arg << "\n";
            return 2;
        }
    }

    const std::vector<NativeTests::TestEntry>& tests = NativeTests::registry();

    if (listOnly)
    {
        for (size_t i = 0; i < tests.size(); ++i)
        {
            std::string name = tests[i].fullName();
            if (filter.empty() || name.find(filter) != std::string::npos)
                std::cout << name << "\n";
        }
        return 0;
    }

    int ran = 0;
    int passed = 0;
    int failed = 0;

    for (size_t i = 0; i < tests.size(); ++i)
    {
        std::string name = tests[i].fullName();
        if (!filter.empty() && name.find(filter) == std::string::npos)
            continue;

        ++ran;
        try
        {
            tests[i].fn();
            ++passed;
            std::cout << "[PASS] " << name << "\n";
        }
        catch (const NativeTests::TestFailure& failure)
        {
            ++failed;
            std::cerr << "[FAIL] " << name << "\n  " << failure.message << "\n";
        }
        catch (const std::exception& exc)
        {
            ++failed;
            std::cerr << "[FAIL] " << name << "\n  std::exception: " << exc.what() << "\n";
        }
        catch (...)
        {
            ++failed;
            std::cerr << "[FAIL] " << name << "\n  unknown C++ exception\n";
        }
    }

    if (ran == 0)
    {
        std::cerr << "No native tests matched filter '" << filter << "'.\n";
        return 1;
    }

    std::cout << "Ran " << ran << " native tests (" << passed << " passed, " << failed << " failed).\n";
    return failed == 0 ? 0 : 1;
}
