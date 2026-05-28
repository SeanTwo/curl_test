cmake_minimum_required(VERSION 3.10)

# 2. Define the project
project(CurlExample VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 3. Find and link Curl
find_package(CURL REQUIRED)

add_executable(my_program src/main.cpp)
target_link_libraries(my_program PRIVATE CURL::libcurl)