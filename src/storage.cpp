#include "storage.hpp"
#include "embedding.hpp"

#include <algorithm>

bool DocumentStorage::add_document(int id, const std::string& text) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto exists = std::find_if(documents_.begin(), documents_.end(),
        [id](const Document& doc) { return doc.id == id; });

    if (exists != documents_.end()) {
        return false;
    }

    documents_.push_back(Document{
        id,
        text,
        create_embedding(text)
    });

    return true;
}

std::optional<Document> DocumentStorage::get_document(int id) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = std::find_if(documents_.begin(), documents_.end(),
        [id](const Document& doc) { return doc.id == id; });

    if (it == documents_.end()) {
        return std::nullopt;
    }

    return *it;
}

bool DocumentStorage::delete_document(int id) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto old_size = documents_.size();

    documents_.erase(
        std::remove_if(documents_.begin(), documents_.end(),
            [id](const Document& doc) { return doc.id == id; }),
        documents_.end()
    );

    return documents_.size() != old_size;
}

std::vector<SearchResult> DocumentStorage::search(const std::string& query, int top_k) {
    std::lock_guard<std::mutex> lock(mutex_);

    std::vector<double> query_embedding = create_embedding(query);
    std::vector<SearchResult> results;

    for (const auto& doc : documents_) {
        double score = cosine_similarity(query_embedding, doc.embedding);

        results.push_back(SearchResult{
            doc.id,
            doc.text,
            score
        });
    }

    std::sort(results.begin(), results.end(),
        [](const SearchResult& a, const SearchResult& b) {
            return a.score > b.score;
        });

    if (top_k < static_cast<int>(results.size())) {
        results.resize(top_k);
    }

    return results;
}

int DocumentStorage::size() {
    std::lock_guard<std::mutex> lock(mutex_);
    return static_cast<int>(documents_.size());
}
