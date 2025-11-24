cmake_minimum_required(VERSION 3.21)
project(experiments)

include(CTest)
include(GoogleTest)
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest
    GIT_TAG v1.16.0
    EXCLUDE_FROM_ALL
    SYSTEM
    OVERRIDE_FIND_PACKAGE
)
FetchContent_MakeAvailable(googletest)

set(CMAKE_CONFIGURATION_TYPES Debug Release TSan)
set(CMAKE_CXX_FLAGS[variant=Debug] "${CMAKE_CXX_FLAGS_DEBUG} -fsanitize=address,undefined,leak")
set(CMAKE_CXX_FLAGS[variant=TSan] "${CMAKE_CXX_FLAGS_DEBUG} -fsanitize=thread")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS FALSE)
set(CMAKE_COMPILE_WARNING_AS_ERROR TRUE)

set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

add_compile_options(-Wall -Wextra -Wpedantic -Werror -Wconsumed)
add_compile_options(-Wno-error=cpp)

add_executable(starter-test src/starter.test.cc)
target_link_libraries(starter-test PRIVATE GTest::gtest_main)
gtest_discover_tests(starter-test)

add_executable(starter src/starter.cc)
add_test(starter starter)
install(TARGETS starter)

add_executable(safe-buffered-string src/safe-buffered-string.cc)
add_test(safe-buffered-string safe-buffered-string)
install(TARGETS safe-buffered-string)
