cmake_minimum_required(VERSION 3.12)
project(zadanie_1 LANGUAGES CXX)

# --- Standard C++20 ---
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Czytelne komunikaty, gdy kompilator jest za stary ---
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 10)
    message(FATAL_ERROR "Twoj g++ (${CMAKE_CXX_COMPILER_VERSION}) jest za stary. Potrzebny g++ >= 10 (najlepiej 11 lub nowszy).")
endif()
if(MSVC AND MSVC_VERSION LESS 1929)
    message(FATAL_ERROR "Twoj Visual Studio jest za stary. Potrzebny Visual Studio 2019 16.10 lub nowszy (najlepiej 2022).")
endif()
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 13)
    message(WARNING "Twoj clang (${CMAKE_CXX_COMPILER_VERSION}) moze byc za stary dla C++20. Zalecany clang >= 13.")
endif()

# --- Gdy nikt nie wybral typu budowania, uzyj Debug ---
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Typ budowania" FORCE)
endif()

add_executable(zadanie_1 main.cpp)

if(MSVC)
    target_compile_options(zadanie_1 PRIVATE /W4 /permissive- /utf-8 /EHsc)
else()
    target_compile_options(zadanie_1 PRIVATE -Wall -Wextra -Wpedantic)
endif()

# --- Program zawsze laduje w <build>/bin (takze w Visual Studio, bez podfolderow Debug/Release) ---
set_target_properties(zadanie_1 PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
foreach(konfiguracja DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set_target_properties(zadanie_1 PROPERTIES RUNTIME_OUTPUT_DIRECTORY_${konfiguracja} "${CMAKE_BINARY_DIR}/bin")
endforeach()

# --- Skrot: cmake --build build --target uruchom_zadanie_1 ---
add_custom_target(uruchom_zadanie_1
    COMMAND zadanie_1
    DEPENDS zadanie_1
    USES_TERMINAL)
