cmake_minimum_required(VERSION 3.15)
project(TicTacToe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Force output to go directly to build/bin directory to keep it simple and clean
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Try to find a local SFML installation first
find_package(SFML 2.5 COMPONENTS graphics window system QUIET)

if(SFML_FOUND)
    message(STATUS "Found installed SFML: ${SFML_VERSION}")
    add_executable(TicTacToe main.cpp Game.cpp Game.h)
    target_link_libraries(TicTacToe PRIVATE sfml-graphics sfml-window sfml-system)
else()
    message(STATUS "SFML not found locally, fetching from GitHub...")
    include(FetchContent)
    
    # Configure SFML to build minimally and statically
    set(SFML_BUILD_AUDIO FALSE CACHE INTERNAL "")
    set(SFML_BUILD_NETWORK FALSE CACHE INTERNAL "")
    set(SFML_BUILD_DOCS FALSE CACHE INTERNAL "")
    set(SFML_BUILD_EXAMPLES FALSE CACHE INTERNAL "")
    set(BUILD_SHARED_LIBS OFF CACHE INTERNAL "")
    
    # Fetch SFML 2.6.1 source code via stable zip release
    FetchContent_Declare(
        sfml
        URL https://github.com/SFML/SFML/archive/refs/tags/2.6.1.zip
    )
    
    FetchContent_MakeAvailable(sfml)
    
    add_executable(TicTacToe main.cpp Game.cpp Game.h)
    target_link_libraries(TicTacToe PRIVATE sfml-graphics sfml-window sfml-system)
    
    # Enable static linking macro for SFML
    target_compile_definitions(TicTacToe PRIVATE SFML_STATIC)
endif()

# Configure MinGW to link standard libraries statically for standalone execution
if(MINGW)
    target_link_options(TicTacToe PRIVATE -static-libgcc -static-libstdc++ -static)
endif()

# Copy assets folder to the build/runtime directory so the app can find the font
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})