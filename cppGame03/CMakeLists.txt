cmake_minimum_required(VERSION 3.14)
project(cppGame03 VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        master
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(
    enet
    GIT_REPOSITORY https://github.com/lsalzman/enet.git
    GIT_TAG        v1.3.18
)
FetchContent_MakeAvailable(enet)

file(GLOB_RECURSE SOURCES "src/*.cpp" "main.cpp")

if(WIN32 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/logo.rc")
    add_executable(${PROJECT_NAME} ${SOURCES} logo.rc)
else()
    add_executable(${PROJECT_NAME} ${SOURCES})
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE raylib enet)

if(WIN32 AND CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    target_link_options(${PROJECT_NAME} PRIVATE -static)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE
    include
    include/entities
    include/example_data
    ${enet_SOURCE_DIR}/include
)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})