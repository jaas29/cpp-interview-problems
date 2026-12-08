// Rule-of-zero version of Buffer.
#include <cstddef>
using std::size_t;
#include <vector>

class Buffer
{
    std::vector<char> data_;

public:
    Buffer(size_t n) : data_(n) {}
};

int main()
{
    Buffer a(10);
    Buffer b = a;
}
