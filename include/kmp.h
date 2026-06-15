#pragma once

#include <string>
#include <string>
#include <vector>
#include <atomic>
#include <thread>
#include <algorithm>


static constexpr int potok_counter = 4;

namespace grep {

std::vector<int> prefix_function(const std::string& str);
size_t kmp(const std::string& file_string, const std::string& obraz);

} // namespace grep 
