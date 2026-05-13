#pragma once

#include <string>
#include <vector>

struct Document {
    int id{};
    std::string text;
    std::vector<double> embedding;
};

struct SearchResult {
    int id{};
    std::string text;
    double score{};
};
