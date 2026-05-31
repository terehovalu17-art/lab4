#pragma once

#include "document.h"

#include <cstddef>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace tfidf {

class TfIdfIndex {
public:
    explicit TfIdfIndex(std::vector<Document> documents);

    std::size_t documentCount() const;
    const Document* findDocument(const std::string& name) const;
    std::vector<std::string> documentsWithWord(const std::string& word) const;

    int countInDocument(const std::string& word, const Document& document) const;
    double termFrequency(const std::string& word, const Document& document) const;
    double inverseDocumentFrequency(const std::string& word) const;
    double tfIdf(const std::string& word, const Document& document) const;

    std::vector<std::pair<std::string, double>> topWords(const Document& document) const;
    std::vector<std::pair<std::string, double>> search(const std::vector<std::string>& queryWords) const;

private:
    std::vector<Document> documents_;
    std::unordered_map<std::string, std::size_t> documentByName_;
    std::unordered_map<std::string, std::set<std::string>> documentsByWord_;
};

}
