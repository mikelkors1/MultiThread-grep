#include "kmp.h"

namespace grep {

std::vector<int> prefix_function(const std::string& str) {
    std::vector<int> pi(str.size(), 0);
    for (size_t i = 1; i < str.size(); ++i) {
        int j = pi[i - 1];
        
        while (j > 0 && str[i] != str[j]) {
            j = pi[j - 1];
        }

        if (str[i] == str[j]) {
            ++j;
        }

        pi[i] = j;
    }
    return pi;
}

size_t kmp(const std::string& file_string, const std::string& obraz) {
    if (obraz.empty() || obraz.size() > file_string.size()) {
        return 0;
    }

    std::vector<std::thread> array;

    size_t positions = file_string.size() - obraz.size() + 1;
    size_t chunk_size = (positions + potok_counter - 1) / potok_counter;
    std::vector<size_t> counts(potok_counter, 0);

    for (size_t i = 0; i < potok_counter; ++i) {
        size_t begin = i * chunk_size;
        size_t end = std::min(begin + chunk_size, positions);

        if (begin >= end) {
            break;
        }

        array.emplace_back([&, i, begin, end]() {
            size_t scan_end = std::min(file_string.size(), end + obraz.size() - 1);
            std::string text_part = file_string.substr(begin, scan_end - begin);
            
            std::string combined = obraz + '#' + text_part;
            std::vector<int> pi = prefix_function(combined);
            
            size_t text_begin = obraz.size() + 1;
            
            for (size_t pos = text_begin; pos < combined.size(); ++pos) {
                if (pi[pos] == static_cast<int>(obraz.size())) {
                    size_t local_end = pos - text_begin;
                    size_t local_begin = local_end + 1 - obraz.size();
                    size_t global_begin = begin + local_begin;

                    if (global_begin < end) {
                        ++counts[i];
                    }
                }
            }
        });
    }

    for (auto& thread : array) {
        thread.join();
    }

    size_t result = 0;

    for (size_t num : counts) {
        result += num;
    }

    return result;
}

} //namespace grep
