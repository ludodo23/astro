cmake_minimum_required(VERSION 3.20)

project(astro VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Conan integration
if(EXISTS "${CMAKE_BINARY_DIR}/conanbuildinfo.cmake")
    include(${CMAKE_BINARY_DIR}/conanbuildinfo.cmake)
    conan_basic_setup()
endif()

# ── Library ────────────────────────────────────────────────────────────
add_library(astro INTERFACE)

# Interface include directories so users can #include <astro/core/...>
target_include_directories(astro INTERFACE
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Collect source files from src/
file(GLOB astro_src "src/*.cpp")
target_sources(astro INTERFACE ${astro_src})

# Link Conan dependencies
target_link_libraries(astro INTERFACE
    Eigen3::Eigen          # eigen/3.4.0
    Orbital::Orbital       # orbit/0.1.0
    Times::Times           # times/0.1.0
    Frames::Frames         # frames/0.3.0
    mp-units::mp-units     # mp-units/2.4.0
    Calceph::Calceph       # calceph/3.5.5
)

# ── Install headers ────────────────────────────────────────────────────
install(DIRECTORY include/
    DESTINATION include
)

# Install library
if(BUILD_SHARED_LIBS OR NOT MINGW)
    install(TARGETS astro
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION bin
        RUNTIME DESTINATION bin
    )
else()
    install(TARGETS astro
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
    )
endif()

# ── Tests (optional) ──────────────────────────────────────────────────
if(ASTRO_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()