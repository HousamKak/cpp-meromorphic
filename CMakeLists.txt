cmake_minimum_required(VERSION 3.16)
project(MeromorphicCollatz VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /O2")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O3 -march=native")
endif()

# Find packages
find_package(PkgConfig REQUIRED)

# Find MPFR
pkg_check_modules(MPFR REQUIRED mpfr)
if(NOT MPFR_FOUND)
    message(FATAL_ERROR "MPFR not found. Install with: sudo apt-get install libmpfr-dev (Ubuntu) or brew install mpfr (macOS)")
endif()

# Find SFML for graphics and input
find_package(PkgConfig REQUIRED)
pkg_check_modules(SFML REQUIRED sfml-graphics sfml-window sfml-system)

if(NOT SFML_FOUND)
    message(FATAL_ERROR "SFML not found. Install with: sudo apt-get install libsfml-dev (Ubuntu) or brew install sfml (macOS)")
endif()

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${MPFR_INCLUDE_DIRS})
include_directories(${SFML_INCLUDE_DIRS})

# Source files
set(SOURCES
    src/main.cpp
    src/Complex.cpp
    src/MeromorphicCollatz.cpp
    src/FractalRenderer.cpp
    src/Application.cpp
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Link libraries
target_link_libraries(${PROJECT_NAME} 
    ${MPFR_LIBRARIES}
    ${SFML_LIBRARIES}
)

# Link directories
target_link_directories(${PROJECT_NAME} PRIVATE ${MPFR_LIBRARY_DIRS} ${SFML_LIBRARY_DIRS})

# Compiler definitions
target_compile_definitions(${PROJECT_NAME} PRIVATE ${MPFR_CFLAGS_OTHER} ${SFML_CFLAGS_OTHER})

# Copy shaders and assets if they exist
file(GLOB ASSETS "assets/*")
if(ASSETS)
    file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
endif()

message(STATUS "Build configuration:")
message(STATUS "  C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  MPFR found: ${MPFR_FOUND}")
message(STATUS "  SFML found: ${SFML_FOUND}")
message(STATUS "  Compiler flags: ${CMAKE_CXX_FLAGS}")