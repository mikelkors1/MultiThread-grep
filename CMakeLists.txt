cmake_minimum_required(VERSION 3.16)

project(MultiThreadGrep LANGUAGES CXX)

find_package(Threads REQUIRED)

add_executable(multithread_grep
    bin/main.cpp
    src/kmp.cpp
    src/logger.cpp
    src/runner.cpp
)

target_include_directories(multithread_grep PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(multithread_grep PRIVATE cxx_std_23)
target_link_libraries(multithread_grep PRIVATE Threads::Threads)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(multithread_grep PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
elseif(MSVC)
    target_compile_options(multithread_grep PRIVATE /W4)
endif()
