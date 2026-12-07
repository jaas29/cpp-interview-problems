#pragma once
#include <iostream>

// The same harness as P1: count what ran, report what failed, and make
// main return nonzero if anything did.
inline int checks_run = 0;
inline int checks_failed = 0;

#define CHECK_EQ(actual, expected)                                       \
    do                                                                   \
    {                                                                    \
        ++checks_run;                                                    \
        if (!((actual) == (expected)))                                   \
        {                                                                \
            ++checks_failed;                                             \
            std::cout << "FAIL  " << __FILE__ << ":" << __LINE__ << "  " \
                      << #actual << "\n        expected " << (expected)  \
                      << ", got " << (actual) << "\n";                   \
        }                                                                \
    } while (false)

#define CHECK(condition) CHECK_EQ(static_cast<bool>(condition), true)

inline int report()
{
    std::cout << checks_run - checks_failed << "/" << checks_run << " checks passed\n";
    return checks_failed == 0 ? 0 : 1;
}
