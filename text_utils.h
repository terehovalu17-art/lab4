#pragma once

#include <string>
#include <vector>

namespace tfidf {

std::string trim(const std::string& value);
std::string toUpper(std::string value);
std::string normalizeText(std::string text);
std::string normalizeToken(const std::string& token);
std::vector<std::string> splitWords(const std::string& text);
std::string joinWords(const std::vector<std::string>& words);
std::vector<std::string> normalizeWords(std::vector<std::string> rawWords);

}
