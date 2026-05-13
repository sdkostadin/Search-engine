cmake_minimum_required(VERSION 3.16)
project(semantic_search_simple)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(nlohmann_json REQUIRED)

add_executable(server
    src/server.cpp
    src/storage.cpp
    src/embedding.cpp
)
target_include_directories(server PRIVATE include)
target_link_libraries(server PRIVATE nlohmann_json::nlohmann_json)

add_executable(client
    src/client.cpp
)
target_link_libraries(client PRIVATE nlohmann_json::nlohmann_json)
