#include "check.hpp"
#include "lru_cache.hpp"

int main()
{
    // evicts the least recently used key
    {
        LRUCache c(2);
        c.put(1, 10);
        c.put(2, 20);
        c.put(3, 30);
        CHECK_EQ(c.get(1), -1);
        CHECK_EQ(c.get(2), 20);
        CHECK_EQ(c.get(3), 30);
    }

    // a get makes the key recent, so the other one is evicted
    {
        LRUCache c(2);
        c.put(1, 10);
        c.put(2, 20);
        c.get(1);
        c.put(3, 30);
        CHECK_EQ(c.get(2), -1);
        CHECK_EQ(c.get(1), 10);
        CHECK_EQ(c.get(3), 30);
    }

    return report();
}
