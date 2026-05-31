#include "query_processor.h"

#include "text_utils.h"

#include <algorithm>
#include <iterator>
#include <numeric>
#include <sstream>
#include <vector>

namespace tfidf {

namespace {

std::vector<std::string> readRemainingWords(std::istream& input) {
    std::vector<std::string> rawWords{
        std::istream_iterator<std::string>(input),
        std::istream_iterator<std::string>()
    };
    return normalizeWords(std::move(rawWords));
}

void printInvalidQuery(std::ostream& output) {
    output << "Invalid query\n";
}

void handleWordQuery(const TfIdfIndex& index, std::istream& input, std::ostream& output) {
    std::string rawWord;
    if (!(input >> rawWord)) {
        printInvalidQuery(output);
        return;
    }

    const auto word = normalizeToken(rawWord);
    if (word.empty()) {
        printInvalidQuery(output);
        return;
    }

    const auto documents = index.documentsWithWord(word);

    output << "Word : " << word << '\n';
    output << "Documents total : " << index.documentCount() << '\n';
    output << "Documents with word : " << documents.size() << '\n';
    output << "IDF : " << index.inverseDocumentFrequency(word) << '\n';
    output << "Appears in :\n";

    std::for_each(documents.begin(), documents.end(), [&output](const std::string& document) {
        output << "- " << document << '\n';
    });
}

void handleWordInDocumentQuery(const TfIdfIndex& index, std::istream& input, std::ostream& output) {
    std::string rawWord;
    std::string documentName;
    if (!(input >> rawWord >> documentName)) {
        printInvalidQuery(output);
        return;
    }

    const auto word = normalizeToken(rawWord);
    const auto* document = index.findDocument(documentName);
    if (word.empty() || document == nullptr) {
        printInvalidQuery(output);
        return;
    }

    output << "Word : " << word << '\n';
    output << "Document : " << documentName << '\n';
    output << "Count : " << index.countInDocument(word, *document) << '\n';
    output << "TF : " << index.termFrequency(word, *document) << '\n';
    output << "TF-IDF : " << index.tfIdf(word, *document) << '\n';
}

void handleDocumentQuery(const TfIdfIndex& index, std::istream& input, std::ostream& output) {
    std::string documentName;
    if (!(input >> documentName)) {
        printInvalidQuery(output);
        return;
    }

    const auto* document = index.findDocument(documentName);
    if (document == nullptr) {
        printInvalidQuery(output);
        return;
    }

    output << "Document : " << documentName << '\n';
    output << "Total words : " << document->words.size() << '\n';
    output << "Unique words : " << document->counts.size() << '\n';
    output << "Top words :\n";

    const auto topWords = index.topWords(*document);
    std::vector<std::size_t> indexes(topWords.size());
    std::iota(indexes.begin(), indexes.end(), 0);

    std::for_each(indexes.begin(), indexes.end(), [&topWords, &output](std::size_t index) {
        output << index + 1 << ". " << topWords[index].first << " (" << topWords[index].second << ")\n";
    });
}

void handleSearchQuery(const TfIdfIndex& index, std::istream& input, std::ostream& output) {
    const auto words = readRemainingWords(input);
    if (words.empty()) {
        printInvalidQuery(output);
        return;
    }

    const auto results = index.search(words);

    output << "Query : " << joinWords(words) << '\n';
    output << "Results :\n";

    std::vector<std::size_t> indexes(results.size());
    std::iota(indexes.begin(), indexes.end(), 0);

    std::for_each(indexes.begin(), indexes.end(), [&results, &output](std::size_t index) {
        output << index + 1 << ". " << results[index].first << " (" << results[index].second << ")\n";
    });
}

}

void processQueryLine(const TfIdfIndex& index, const std::string& line, std::ostream& output) {
    std::istringstream input(line);

    std::string queryType;
    input >> queryType;
    queryType = toUpper(queryType);

    if (queryType == "WORD") {
        handleWordQuery(index, input, output);
    } else if (queryType == "WORD_IN_DOC") {
        handleWordInDocumentQuery(index, input, output);
    } else if (queryType == "DOC") {
        handleDocumentQuery(index, input, output);
    } else if (queryType == "QUERY") {
        handleSearchQuery(index, input, output);
    } else {
        printInvalidQuery(output);
    }
}

void processQueries(const TfIdfIndex& index, std::istream& input, std::ostream& output) {
    std::string line;
    while (std::getline(input, line)) {
        line = trim(line);
        if (line.empty()) {
            continue;
        }

        processQueryLine(index, line, output);
        output << '\n';
    }
}

}
