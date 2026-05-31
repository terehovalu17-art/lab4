#include "document_loader.h"
#include "query_processor.h"
#include "tfidf_index.h"

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <stdexcept>

int main(int argc, char* argv[]) {
    const std::filesystem::path listPath = argc > 1
        ? std::filesystem::path(argv[1])
        : std::filesystem::path("documents.txt");

    try {
        tfidf::TfIdfIndex index(tfidf::loadDocumentsFromList(listPath));

        std::cout << std::fixed << std::setprecision(4);
        tfidf::processQueries(index, std::cin, std::cout);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
