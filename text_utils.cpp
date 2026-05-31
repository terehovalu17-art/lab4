#include "text_utils.h"

#include <algorithm>
#include <cctype>
#include <iterator>
#include <numeric>
#include <sstream>

namespace tfidf {

std::string trim(const std::string& value) {
    const auto first = std::find_if_not(value.begin(), value.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
    const auto last = std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch) {
        return std::isspace(ch);
    }).base();

    if (first == value.end() || first >= last) {
        return {};
    }

    return {first, last};
}

std::string toUpper(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::toupper(ch));
    });
    return value;
}

std::string normalizeText(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char ch) {
        if (std::isalnum(ch)) {
            return static_cast<char>(std::tolower(ch));
        }
        return ' ';
    });
    return text;
}

std::string normalizeToken(const std::string& token) {
    std::string cleaned;
    std::copy_if(token.begin(), token.end(), std::back_inserter(cleaned), [](unsigned char ch) {
        return std::isalnum(ch);
    });
    std::transform(cleaned.begin(), cleaned.end(), cleaned.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return cleaned;
}

std::vector<std::string> splitWords(const std::string& text) {
    std::istringstream input(text);
    return {std::istream_iterator<std::string>(input), std::istream_iterator<std::string>()};
}

std::string joinWords(const std::vector<std::string>& words) {
    if (words.empty()) {
        return {};
    }

    return std::accumulate(std::next(words.begin()), words.end(), words.front(),
        [](const std::string& result, const std::string& word) {
            return result + " " + word;
        });
}

std::vector<std::string> normalizeWords(std::vector<std::string> rawWords) {
    std::vector<std::string> words;
    words.reserve(rawWords.size());

    std::transform(rawWords.begin(), rawWords.end(), std::back_inserter(words), normalizeToken);
    words.erase(std::remove_if(words.begin(), words.end(), [](const std::string& word) {
        return word.empty();
    }), words.end());

    return words;
}

}
