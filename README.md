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

_TODO_

## 3. LRU cache

**Why is it safe for the map to hold `std::list` iterators, when the same
thing would break with a vector?**

_TODO_
