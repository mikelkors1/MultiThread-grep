#include "logger.h"


namespace grep {

logger::logger(const std::string& file_name)
    : file_(file_name, std::ios::in) {
        if (!file_.is_open()) {
            throw std::runtime_error("error with file opening");
        }
    }

std::string logger::get_file() {
    std::string file_string;

    std::string buffer;
    while (std::getline(file_, buffer)) {
        file_string += buffer;
        file_string += '\n';
    }

    return file_string;
}

logger::~logger() {
    file_.close();
}

} // namespace grep