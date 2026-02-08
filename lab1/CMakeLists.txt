cmake_minimum_required(VERSION 3.30)
project(lab_3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# AddressSanitizer
add_compile_options(-fsanitize=address)
add_link_options(-fsanitize=address)

# Исполняемый файл
add_executable(
  lab1
  main.cpp
  IO.h
  IO.cpp
  Beds.h
  Beds.cpp
)
