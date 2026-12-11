cmake_minimum_required(VERSION 3.15)

project(vet_app)

include_directories(include/vet)
add_executable(vet_app src/main.cpp src/pet.cpp src/animal.cpp src/cattle.cpp src/exotic.cpp "include/vet/owner.h" "include/vet/reception.h" "include/vet/log_file.h")

