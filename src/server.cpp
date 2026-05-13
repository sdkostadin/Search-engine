#include "storage.hpp"

#include <iostream>
#include <nlohmann/json.hpp>
#include "../external/httplib.h"

using json = nlohmann::json;

static json document_to_json(const Document& doc) {
    return {
        {"id", doc.id},
        {"text", doc.text},
        {"embedding", doc.embedding}
    };
}

int main() {
    DocumentStorage storage;
    httplib::Server server;

    server.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(json{{"status", "ok"}}.dump(4), "application/json");
    });

    server.Get("/stats", [&storage](const httplib::Request&, httplib::Response& res) {
        json response = {
            {"documents", storage.size()}
        };

        res.set_content(response.dump(4), "application/json");
    });

    auto post = [&storage](const httplib::Request& req, httplib::Response& res) {
        try {
            json body = json::parse(req.body);

            int id = body.at("id").get<int>();
            std::string text = body.at("text").get<std::string>();

            bool added = storage.add_document(id, text);

            if (!added) {
                res.status = 409;
                res.set_content(json{{"error", "document id already exists"}}.dump(4), "application/json");
                return;
            }

            json response = {
                {"message", "added"},
                {"id", id}
            };

            res.status = 201;
            res.set_content(response.dump(4), "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(json{{"error", e.what()}}.dump(4), "application/json");
        }
    };

    auto get = [&storage](const httplib::Request& req, httplib::Response& res) {
        int id = std::stoi(req.matches[1]);
        auto doc = storage.get_document(id);

        if (!doc.has_value()) {
            res.status = 404;
            res.set_content(json{{"error", "not found"}}.dump(4), "application/json");
            return;
        }

        res.set_content(document_to_json(*doc).dump(4), "application/json");
    };

    auto remove = [&storage](const httplib::Request& req, httplib::Response& res) {
        int id = std::stoi(req.matches[1]);
        bool deleted = storage.delete_document(id);

        if (!deleted) {
            res.status = 404;
            res.set_content(json{{"error", "not found"}}.dump(4), "application/json");
            return;
        }

        res.set_content(json{{"message", "removed"}, {"id", id}}.dump(4), "application/json");
    };

    auto search = [&storage](const httplib::Request& req, httplib::Response& res) {
        try {
            json body = json::parse(req.body);

            std::string query = body.at("query").get<std::string>();
            int top_k = body.value("top_k", 3);

            auto results = storage.search(query, top_k);

            json response;
            response["query"] = query;
            response["top_k"] = top_k;
            response["results"] = json::array();

            for (const auto& result : results) {
                response["results"].push_back({
                    {"id", result.id},
                    {"text", result.text},
                    {"score", result.score}
                });
            }

            res.set_content(response.dump(4), "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(json{{"error", e.what()}}.dump(4), "application/json");
        }
    };

    server.Post("/post", post);
    server.Get(R"(/get/(\d+))", get);
    server.Delete(R"(/remove/(\d+))", remove);
    server.Post("/search", search);

    std::cout << "Server running on http://localhost:8080\n";
    server.listen("0.0.0.0", 8080);

    return 0;
}
