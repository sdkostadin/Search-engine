#pragma once

#include "document.hpp"
#include <mutex>
#include <optional>
#include <vector>

class DocumentStorage {
public:
    bool add_document(int id, const std::string& text);
    std::optional<Document> get_document(int id);
    bool delete_document(int id);
    std::vector<SearchResult> search(const std::string& query, int top_k);
    int size();

private:
    std::vector<Document> documents_;
    std::mutex mutex_;
};
