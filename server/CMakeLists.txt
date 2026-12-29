cmake_minimum_required(VERSION 3.15)
project(vet_server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include/vet)

add_executable(vet_app
    src/main.cpp
    src/animal.cpp
    src/pet.cpp
    src/cattle.cpp
    src/exotic.cpp
    src/dto.cpp
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/httplib.h")
    target_include_directories(vet_app PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/third_party")
    find_package(Threads REQUIRED)
    target_link_libraries(vet_app PRIVATE Threads::Threads)
else()
    include(FetchContent)
    set(GH "https://github.com")
    FetchContent_Declare(httplib
        URL "${GH}/yhirose/cpp-httplib/archive/refs/tags/v0.18.3.zip"
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_Declare(json
        URL "${GH}/nlohmann/json/releases/download/v3.12.0/json.tar.xz"
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(httplib json)
    target_link_libraries(vet_app PRIVATE httplib::httplib nlohmann_json::nlohmann_json)
endif()

if(WIN32)
    target_link_libraries(vet_app PRIVATE ws2_32)
endif()

target_compile_features(vet_app PRIVATE cxx_std_20)
