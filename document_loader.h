#pragma once

#include "document.h"

#include <filesystem>
#include <string>
#include <vector>

namespace tfidf {

std::vector<std::string> readDocumentNames(const std::filesystem::path& listPath);
Document loadDocument(const std::string& displayName, const std::filesystem::path& path);
std::vector<Document> loadDocumentsFromList(const std::filesystem::path& listPath);

}
