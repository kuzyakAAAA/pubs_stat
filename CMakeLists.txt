cmake_minimum_required(VERSION 3.28)
project(pubg_stat LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(cmake/download_depends.cmake)

add_executable(pubg_stat main.cpp)

target_link_libraries(pubg_stat
    PRIVATE nlohmann_json::nlohmann_json cpr::cpr
)