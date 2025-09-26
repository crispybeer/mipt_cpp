cmake_minimum_required(VERSION 3.14)
project(cache_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

if(NOT DEFINED GOOGLETEST_TAG)
  set(GOOGLETEST_TAG "v1.14.0")
endif()

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        ${GOOGLETEST_TAG}
)
# For Windows users: avoid overriding CRT settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

# Header-only target for cache.hpp (необязательно, но удобно)
add_library(cache INTERFACE)
target_include_directories(cache INTERFACE ${CMAKE_SOURCE_DIR})

# Тест для cache_t
add_executable(gtest_cache_tests tests/gtest_cache_tests.cpp)
target_link_libraries(gtest_cache_tests PRIVATE cache gtest_main)
add_test(NAME cache_gtests COMMAND gtest_cache_tests)

# Тест для ideal_cache_comp
add_executable(gtest_ideal_tests tests/gtest_ideal_tests.cpp)
target_link_libraries(gtest_ideal_tests PRIVATE cache gtest_main)
add_test(NAME ideal_cache_gtests COMMAND gtest_ideal_tests)

