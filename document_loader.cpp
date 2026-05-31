#include "document_loader.h"

#include "text_utils.h"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace tfidf {

namespace {

std::string readFile(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("cannot open file " + path.string());
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

}

std::vector<std::string> readDocumentNames(const std::filesystem::path& listPath) {
    std::ifstream listFile(listPath);
    if (!listFile) {
        throw std::runtime_error("cannot open document list " + listPath.string());
    }

    std::vector<std::string> names;
    std::string line;
    while (std::getline(listFile, line)) {
        line = trim(line);
        if (!line.empty()) {
            names.push_back(line);
        }
    }

    if (names.empty()) {
        throw std::runtime_error("document list is empty");
    }

    return names;
}

Document loadDocument(const std::string& displayName, const std::filesystem::path& path) {
    auto words = splitWords(normalizeText(readFile(path)));

    std::unordered_map<std::string, int> counts;
    std::for_each(words.begin(), words.end(), [&counts](const std::string& word) {
        ++counts[word];
    });

    return {displayName, std::move(words), std::move(counts)};
}

std::vector<Document> loadDocumentsFromList(const std::filesystem::path& listPath) {
    const auto names = readDocumentNames(listPath);
    const auto basePath = listPath.parent_path();

    std::vector<Document> documents;
    documents.reserve(names.size());

    std::transform(names.begin(), names.end(), std::back_inserter(documents),
        [&basePath](const std::string& name) {
            std::filesystem::path documentPath(name);
            if (documentPath.is_relative() && !basePath.empty()) {
                documentPath = basePath / documentPath;
            }
            return loadDocument(name, documentPath);
        });

    return documents;
}

}
