cmake_minimum_required(VERSION 3.30)
project(lab2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# AddressSanitizer
add_compile_options(-fsanitize=address)
add_link_options(-fsanitize=address)

add_executable(lab2
  main.cpp IO.cpp RingFinding.cpp
)
