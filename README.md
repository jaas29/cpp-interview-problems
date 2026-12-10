# C++ interview problems

Three problems that close the Fall 2026 C++ tutorial with Prof. Roy:
an owning pointer, a class with a copy bug, and an LRU cache.

## Build and run

```sh
cmake --preset asan && cmake --build --preset asan
./build/asan/unique_ptr_tests
./build/asan/buffer_broken      # fails on purpose, see p2-buffer/asan-report.txt
./build/asan/buffer_fixed
./build/asan/lru_cache_tests
```

The `asan` preset uses Homebrew clang because AddressSanitizer in Apple clang
hangs at startup on macOS 26. It turns on ASan and UBSan together. The `dev`
preset is Apple clang with UBSan only.

## 1. UniquePtr&lt;T&gt;

**Why does copying have to be deleted?**

A UniquePtr should exclusively own an object and deletes it in its destructor. So if you are able to copy a UniquePtr, then both objects would hold the same memory address. Both will then attempt to destroy the same memory when they are destroyed, leading to a double free and undefined behavior. By removing the copy constructor and copy assignment, code that copies a UniquePtr will no longer compile, so the error cannot occur.

## 2. What's wrong with this class?

**What did ASan report, and why does the rule-of-zero version not need any
special member functions?**

ASan reported an attempting double free on line 12, which is this line: ~Buffer() { delete[] data\_; }. The compiler generated a copy constructor for Buffer b = a; and it copied the memory address of a, so both objects were pointing to the same array, and when both destructors ran, the array was freed twice. With the rule of zero, what I did is to replace the raw pointer with a `std::vector<char>`. When a Buffer is copied, the compiler generates a copy constructor that copies the vector, which gives b its own array. Now when a Buffer is destroyed, std::vector frees the memory. So I don't need to write a copy constructor, copy assignment, or destructor, which is what Core Guidelines C.20 says: if you can avoid defining them, do.

## 3. LRU cache

**Why is it safe for the map to hold `std::list` iterators, when the same
thing would break with a vector?**

It is safe for the map to contain std::list iterators because each node remains in the same location in memory, and splice just rewires the nodes' internal pointers without moving the actual data, so the iterators in the map stay valid. What happens in a vector is that moving an element to the front causes the remaining elements to move to the right. This would cause each iterator to have the incorrect position for the value it was previously holding, and when a vector grows it reallocates all of its elements, so each iterator would be pointing to memory that has already been released.
