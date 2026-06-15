#pragma once

#include <fstream>
#include <string>
#include <exception>


namespace grep {

class logger {
public:
    explicit logger(const std::string& file_name);
    std::string get_file();
    ~logger();
private:
    std::fstream file_;
};

} // namespace grep
