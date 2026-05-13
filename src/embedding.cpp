#include "embedding.hpp"

#include <algorithm>
#include <cmath>
#include <cctype>

static const std::vector<std::string> keywords = {
    "cpp", "c++", "database", "search", "ai",
    "performance", "backend", "vector", "memory", "systems"
};

static std::string to_lower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return text;
}

std::vector<double> create_embedding(const std::string& text) {
    std::vector<double> embedding;
    std::string lower_text = to_lower(text);

    for (const auto& keyword : keywords) {
        int count = 0;
        size_t position = lower_text.find(keyword);

        while (position != std::string::npos) {
            count++;
            position = lower_text.find(keyword, position + keyword.length());
        }

        embedding.push_back(static_cast<double>(count));
    }

    return embedding;
}

double cosine_similarity(const std::vector<double>& a, const std::vector<double>& b) {
    double dot_product = 0.0;
    double norm_a = 0.0;
    double norm_b = 0.0;

    for (size_t i = 0; i < a.size(); i++) {
        dot_product += a[i] * b[i];
        norm_a += a[i] * a[i];
        norm_b += b[i] * b[i];
    }

    if (norm_a == 0.0 || norm_b == 0.0) {
        return 0.0;
    }

    return dot_product / (std::sqrt(norm_a) * std::sqrt(norm_b));
}
