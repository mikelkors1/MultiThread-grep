#pragma once

#include <string>


namespace grep {

class runner {
public:
    explicit runner(const std::string& file_name, const std::string& obraz);
    void run() const;
private:
    std::string filename_;
    std::string obraz_;
};

} // namespace grep