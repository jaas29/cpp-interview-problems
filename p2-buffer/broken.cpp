// The class exactly as given.
#include <cstddef>
using std::size_t;

class Buffer
{
    char *data_;
    size_t size_;

public:
    Buffer(size_t n) : data_(new char[n]), size_(n) {}
    ~Buffer() { delete[] data_; }
};

int main()
{
    Buffer a(10);
    Buffer b = a;
}
