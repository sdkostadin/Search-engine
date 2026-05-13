#pragma once

#include <string>
#include <vector>

std::vector<double> create_embedding(const std::string& text);
double cosine_similarity(const std::vector<double>& a, const std::vector<double>& b);
