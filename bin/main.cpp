#include "runner.h"

#include <iostream>
#include <exception>
#include <chrono>

using namespace grep;

int main(int argc, char** argv) {
    if (argc < 3) { throw std::runtime_error("not enough aruments"); }
    auto begin = std::chrono::high_resolution_clock::now();
    
    runner object(argv[1], argv[2]); object.run();
    
    auto end = std::chrono::high_resolution_clock::now();
    auto time = end - begin;
    std::cout << "время выполнения в миллисекундах: " << time.count() << std::endl;
}