cmake_minimum_required(VERSION 3.21)

project(glad)

# Create static library
add_library(glad STATIC
    src/glad.c
)

# Set include directories for this target
target_include_directories(glad PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)