#include <iostream>
#include <limits>
#include <string>
#include "../external/httplib.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

static void print_response(const httplib::Result& response) {
    if (!response) {
        std::cout << "Request failed. Is the server running?\n";
        return;
    }

    std::cout << "HTTP " << response->status << "\n";
    std::cout << response->body << "\n";
}

int main() {
    httplib::Client client("http://localhost:8080");

    while (true) {
        std::cout << "\n1. Add document\n";
        std::cout << "2. Get document\n";
        std::cout << "3. Delete document\n";
        std::cout << "4. Search\n";
        std::cout << "5. Stats\n";
        std::cout << "6. Exit\n";
        std::cout << "Choose: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            int id;
            std::string text;

            std::cout << "Document id: ";
            std::cin >> id;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Text: ";
            std::getline(std::cin, text);

            json body = {
                {"id", id},
                {"text", text}
            };

            auto response = client.Post("/post", body.dump(), "application/json");
            print_response(response);
        }
        else if (choice == 2) {
            int id;
            std::cout << "Document id: ";
            std::cin >> id;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            auto response = client.Get(("/get/" + std::to_string(id)).c_str());
            print_response(response);
        }
        else if (choice == 3) {
            int id;
            std::cout << "Document id: ";
            std::cin >> id;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            auto response = client.Delete(("/remove/" + std::to_string(id)).c_str());
            print_response(response);
        }
        else if (choice == 4) {
            std::string query;
            int top_k;

            std::cout << "Query: ";
            std::getline(std::cin, query);

            std::cout << "Top K: ";
            std::cin >> top_k;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            json body = {
                {"query", query},
                {"top_k", top_k}
            };

            auto response = client.Post("/search", body.dump(), "application/json");
            print_response(response);
        }
        else if (choice == 5) {
            auto response = client.Get("/stats");
            print_response(response);
        }
        else if (choice == 6) {
            break;
        }
        else {
            std::cout << "Invalid choice\n";
        }
    }

    return 0;
}
