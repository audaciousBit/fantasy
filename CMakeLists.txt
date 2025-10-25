cmake_minimum_required(VERSION 4.0)
project(fantasy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SRC_FILES
        "${PROJECT_SOURCE_DIR}/impls/*.cpp"
)

add_library(MyLib ${SRC_FILES})

target_include_directories(MyLib
        PUBLIC
        ${PROJECT_SOURCE_DIR}/headers
)

add_executable(fantasy main.cpp)

target_link_libraries(fantasy PRIVATE MyLib)
