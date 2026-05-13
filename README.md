# Semantic Search Engine

This project is a small semantic search engine written in C++.

The application works with a client-server architecture:
- the client sends HTTP requests
- the server stores documents in memory
- the server searches through the documents and returns the closest matches

The project uses:
- multithreading
- mutexes for thread safety
- HTTP communication
- JSON requests and responses
- cosine similarity for document ranking

Documents are stored in memory using a `std::vector<Document>` while the server is running.

## Features

- add documents
- search documents
- get documents
- remove documents
- client-server communication
- in-memory storage
- multithreaded request handling

## Technologies

- C++
- cpp-httplib
- nlohmann/json
- threads and mutexes
- CMake

## Project Structure

```text
server.cpp      -> HTTP server
client.cpp      -> client application
storage.cpp     -> document storage
embedding.cpp   -> search and similarity logic
document.hpp    -> document structure
```

## How Search Works

1. A document is added to the server.
2. The text is converted into a simple embedding vector.
3. The document is stored in memory.
4. A search query is sent from the client.
5. The server compares the query with all documents.
6. Results are ranked using cosine similarity.
7. The best matches are returned to the client.