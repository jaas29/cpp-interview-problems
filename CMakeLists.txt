cmake_minimum_required(VERSION 3.28)
project(cpp_interview_problems LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Every target gets the same warnings and the shared CHECK harness.
add_library(common INTERFACE)
target_include_directories(common INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
target_compile_options(common INTERFACE -Wall -Wextra -Wpedantic -Werror)

# Problem 1: UniquePtr<T>
add_executable(unique_ptr_tests p1-unique-ptr/tests.cpp)
target_link_libraries(unique_ptr_tests PRIVATE common)

# Problem 2: Buffer. The broken version is kept on purpose: running it under
# the asan preset is how the report in p2-buffer/asan-report.txt is produced.
add_executable(buffer_broken p2-buffer/broken.cpp)
target_link_libraries(buffer_broken PRIVATE common)
# size_ is never read in the given class; keep the code verbatim, silence only that.
# (A source-file property, because it must land after the -Wall from common.)
set_source_files_properties(p2-buffer/broken.cpp PROPERTIES COMPILE_OPTIONS -Wno-unused-private-field)
add_executable(buffer_fixed p2-buffer/fixed.cpp)
target_link_libraries(buffer_fixed PRIVATE common)

# Problem 3: LRU cache
add_executable(lru_cache_tests p3-lru-cache/tests.cpp)
target_link_libraries(lru_cache_tests PRIVATE common)
