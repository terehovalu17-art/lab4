#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace tfidf {

struct Document {
    std::string name;
    std::vector<std::string> words;
    std::unordered_map<std::string, int> counts;
};

}
