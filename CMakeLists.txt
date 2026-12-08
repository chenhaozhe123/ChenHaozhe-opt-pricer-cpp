cmake_minimum_required(VERSION 3.15)
project(OptPricer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(pricer_lib src/pricing.cpp)
target_include_directories(pricer_lib PUBLIC src)

add_executable(optpricer src/main.cpp)
target_link_libraries(optpricer PRIVATE pricer_lib)

enable_testing()
add_executable(test_pricer tests/test_pricing.cpp)
target_link_libraries(test_pricer PRIVATE pricer_lib)
add_test(NAME CoreTests COMMAND test_pricer)
