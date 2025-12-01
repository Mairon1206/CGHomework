cmake_minimum_required(VERSION 3.10.0)
project(CGHomework VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCES src/*.cpp)

add_subdirectory(third_party/glad)
add_subdirectory(third_party/glfw)
add_subdirectory(third_party/glm)

add_executable(CGHomework ${SOURCES})

target_link_libraries(CGHomework PRIVATE
  glad
  glfw
  glm::glm
)

function(copy_directory_to_target target dir)
    # Get all files in the assets directory recursively
    file(GLOB_RECURSE ASSET_FILES "${CMAKE_CURRENT_SOURCE_DIR}/${dir}/*")
    
    if(APPLE)
        set(DEST_DIR "$<TARGET_BUNDLE_CONTENT_DIR:${target}>/Resources/${dir}")
    else()
        set(DEST_DIR "$<TARGET_FILE_DIR:${target}>/${dir}")
    endif()
    
    set(BINARY_DEST_DIR "${CMAKE_CURRENT_BINARY_DIR}/${dir}")
    add_custom_target(copy_${dir}_${target}
        COMMAND ${CMAKE_COMMAND} -E make_directory "${BINARY_DEST_DIR}"
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/${dir}"
            "${BINARY_DEST_DIR}"
        DEPENDS ${ASSET_FILES}
        COMMENT "Copying ${dir} to build dir (${CMAKE_CURRENT_LIST_FILE}:${CMAKE_CURRENT_LIST_LINE})"
        VERBATIM
    )

    add_dependencies(${target} copy_${dir}_${target})
    
    # Print debug info in verbose mode
    if(CMAKE_VERBOSE_MAKEFILE)
        message(STATUS "Asset tracking for ${dir}: ${ASSET_FILES}")
    endif()
endfunction()

copy_directory_to_target(CGHomework shaders)