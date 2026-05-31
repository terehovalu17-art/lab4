#pragma once

#include "tfidf_index.h"

#include <istream>
#include <ostream>
#include <string>

namespace tfidf {

void processQueryLine(const TfIdfIndex& index, const std::string& line, std::ostream& output);
void processQueries(const TfIdfIndex& index, std::istream& input, std::ostream& output);

}
