include(FetchContent)

set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(
    cpr 
    GIT_REPOSITORY https://github.com/libcpr/cpr.git 
    GIT_TAG 1.10.5
    GIT_SHALLOW TRUE 
    GIT_PROGRESS TRUE 
)

if (NOT DEFINED CPR_USE_SYSTEM_CURL)
    set(CPR_USE_SYSTEM_CURL ON)
endif()

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE 
    GIT_PROGRESS TRUE 
)
FetchContent_MakeAvailable(cpr nlohmann_json)

# Подключаем исходник и каталог заголовков после создания цели pubg_stat.
cmake_language(DEFER CALL target_sources pubg_stat PRIVATE src/pubg_data.cpp)
cmake_language(DEFER CALL target_include_directories pubg_stat PRIVATE include)
