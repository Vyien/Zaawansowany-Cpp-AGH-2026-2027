cmake_minimum_required(VERSION 3.12)
project(porownywanie_cpp20 LANGUAGES CXX)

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

add_subdirectory(zadanie_1)
add_subdirectory(zadanie_2)
add_subdirectory(zadanie_3)
add_subdirectory(zadanie_4)
add_subdirectory(zadanie_5)
