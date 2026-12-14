cmake_minimum_required(VERSION 3.15)

project(vet_app)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include/vet)
add_executable(vet_app src/main.cpp src/pet.cpp src/animal.cpp src/cattle.cpp src/exotic.cpp "include/vet/owner.h" "include/vet/reception.h" "include/vet/log_file.h"  "include/vet/repository.h" "include/vet/vet_error.h")

