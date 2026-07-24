cmake_minimum_required(VERSION 3.15)

if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    message(FATAL_ERROR "Configure from the repository root, not from this subdirectory.")
endif()

add_executable(MPP2
    Browser.cpp
    Browser.h
    Clipboard.cpp
    Clipboard.h
    Globals.cpp
    Globals.h
    Menu.cpp
    Menu.h
    MPP2.cpp
    MPP2.h
    Text.cpp
    Text.h
    Types.h
)

target_compile_features(MPP2 PRIVATE cxx_std_20)

if (MSVC)
    target_compile_options(MPP2 PRIVATE /utf-8)
endif()

target_link_libraries(MPP2 PRIVATE
    Boost::boost
    nlohmann_json::nlohmann_json
)
