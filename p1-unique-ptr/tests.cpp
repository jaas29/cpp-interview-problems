#include "check.hpp"
#include "unique_ptr.hpp"
#include <utility> // std::move

int main()
{
    // move
    {
        UniquePtr<int> p(new int(9));
        UniquePtr<int> q(std::move(p));
        CHECK(p.get() == nullptr);
        CHECK_EQ(*q, 9);
    }

    // reset on a pointer that already owns something
    {
        UniquePtr<int> p(new int(4));
        p.reset(new int(2));
        CHECK_EQ(*p, 2);
    }

    return report();
}