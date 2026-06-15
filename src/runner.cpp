#include "runner.h"
#include "logger.h"
#include "kmp.h"

#include <string>
#include <iostream>

namespace grep {

runner::runner(const std::string& file_name, const std::string& obraz)
    : filename_(file_name),
      obraz_(obraz)
      {}

void runner::run() const {
    try {
        logger object(filename_);
        std::string file_string = object.get_file();
        size_t cnt = kmp(file_string, obraz_);
        std::cout << cnt << std::endl;
    } catch(...) {
        throw std::runtime_error("error with file");
    }
}

} //namespace grep
