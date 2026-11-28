cmake_minimum_required(VERSION 3.16)
project(lab05_lab_pcs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(lab_core
    src/Money.cpp
    src/LabPc.cpp
    src/LabCatalog.cpp
)
target_include_directories(lab_core PUBLIC src)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lab_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(lab05_app src/main.cpp)
target_link_libraries(lab05_app PRIVATE lab_core)

enable_testing()
add_executable(test_operators tests/test_operators.cpp)
target_link_libraries(test_operators PRIVATE lab_core)
add_test(NAME OperatorsTests COMMAND test_operators)

if(MSVC)
    target_compile_options(lab_core PRIVATE /W4 /utf-8)
    target_compile_options(lab05_app PRIVATE /W4 /utf-8)
    target_compile_options(test_operators PRIVATE /W4 /utf-8)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lab_core PRIVATE -Wall -Wextra -Wpedantic)
endif()