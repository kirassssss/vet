cmake_minimum_required(VERSION 3.15)
project(vet_server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(httplib
    URL "https://github.com/yhirose/cpp-httplib/archive/refs/tags/v0.18.3.zip"
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_Declare(json
    URL "https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz"
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(httplib json)

include_directories(include/vet)

add_executable(vet_app
    src/main.cpp
    src/animal.cpp
    src/pet.cpp
    src/cattle.cpp
    src/exotic.cpp
    src/dto.cpp
)

target_link_libraries(vet_app PRIVATE httplib::httplib nlohmann_json::nlohmann_json)
if(WIN32)
    target_link_libraries(vet_app PRIVATE ws2_32)
endif()
target_compile_features(vet_app PRIVATE cxx_std_20)
