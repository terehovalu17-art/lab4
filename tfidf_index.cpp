#include "tfidf_index.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <numeric>
#include <utility>

namespace tfidf {

namespace {

constexpr std::size_t kTopWordsLimit = 5;

void sortByScore(std::vector<std::pair<std::string, double>>& values) {
    std::sort(values.begin(), values.end(), [](const auto& left, const auto& right) {
        if (std::fabs(left.second - right.second) > 1e-12) {
            return left.second > right.second;
        }
        return left.first < right.first;
    });
}

}

TfIdfIndex::TfIdfIndex(std::vector<Document> documents)
    : documents_(std::move(documents)) {
    std::vector<std::size_t> indexes(documents_.size());
    std::iota(indexes.begin(), indexes.end(), 0);

    std::for_each(indexes.begin(), indexes.end(), [this](std::size_t index) {
        const auto& document = documents_[index];
        documentByName_[document.name] = index;

        std::for_each(document.counts.begin(), document.counts.end(), [this, &document](const auto& entry) {
            documentsByWord_[entry.first].insert(document.name);
        });
    });
}

std::size_t TfIdfIndex::documentCount() const {
    return documents_.size();
}

const Document* TfIdfIndex::findDocument(const std::string& name) const {
    const auto found = documentByName_.find(name);
    if (found == documentByName_.end()) {
        return nullptr;
    }
    return &documents_[found->second];
}

std::vector<std::string> TfIdfIndex::documentsWithWord(const std::string& word) const {
    std::vector<std::string> names;
    const auto found = documentsByWord_.find(word);
    if (found == documentsByWord_.end()) {
        return names;
    }

    std::copy(found->second.begin(), found->second.end(), std::back_inserter(names));
    return names;
}

int TfIdfIndex::countInDocument(const std::string& word, const Document& document) const {
    const auto found = document.counts.find(word);
    return found == document.counts.end() ? 0 : found->second;
}

double TfIdfIndex::termFrequency(const std::string& word, const Document& document) const {
    if (document.words.empty()) {
        return 0.0;
    }

    return static_cast<double>(countInDocument(word, document)) / static_cast<double>(document.words.size());
}

double TfIdfIndex::inverseDocumentFrequency(const std::string& word) const {
    const auto found = documentsByWord_.find(word);
    if (found == documentsByWord_.end() || found->second.empty()) {
        return 0.0;
    }

    return std::log(static_cast<double>(documents_.size()) / static_cast<double>(found->second.size()));
}

double TfIdfIndex::tfIdf(const std::string& word, const Document& document) const {
    return termFrequency(word, document) * inverseDocumentFrequency(word);
}

std::vector<std::pair<std::string, double>> TfIdfIndex::topWords(const Document& document) const {
    std::vector<std::pair<std::string, double>> values;
    values.reserve(document.counts.size());

    std::transform(document.counts.begin(), document.counts.end(), std::back_inserter(values),
        [this, &document](const auto& entry) {
            return std::make_pair(entry.first, tfIdf(entry.first, document));
        });

    sortByScore(values);
    if (values.size() > kTopWordsLimit) {
        values.resize(kTopWordsLimit);
    }

    return values;
}

std::vector<std::pair<std::string, double>> TfIdfIndex::search(
    const std::vector<std::string>& queryWords) const {
    const std::set<std::string> uniqueWords(queryWords.begin(), queryWords.end());

    std::vector<std::pair<std::string, double>> results;
    results.reserve(documents_.size());

    std::transform(documents_.begin(), documents_.end(), std::back_inserter(results),
        [this, &uniqueWords](const Document& document) {
            const double score = std::accumulate(uniqueWords.begin(), uniqueWords.end(), 0.0,
                [this, &document](double total, const std::string& word) {
                    return total + tfIdf(word, document);
                });
            return std::make_pair(document.name, score);
        });

    results.erase(std::remove_if(results.begin(), results.end(), [](const auto& result) {
        return result.second <= 0.0;
    }), results.end());

    sortByScore(results);
    return results;
}

}
