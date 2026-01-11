cmake_minimum_required(VERSION 3.25)
project(chess_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Build tests" ON)
option(NATIVE_ARCH "Use -march=native (local builds only)" OFF)


add_library(chesslib STATIC
        chess_board.cpp
        chess_piece.cpp
        input_parses.cpp
        enumSquare.cpp
        printing.cpp
        constants_generator.cpp
        eval-fun/min_max.cpp
        eval-fun/static_eval.cpp
)

target_include_directories(chesslib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_options(chesslib PRIVATE -Wall -Wextra)

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(chesslib PRIVATE
            $<$<CONFIG:Release>:-O3>
            $<$<CONFIG:Release>:-DNDEBUG>
            $<$<CONFIG:Release>:-fomit-frame-pointer>
            $<$<CONFIG:Release>:-pipe>
            $<$<CONFIG:Release>:-fno-plt>
            $<$<CONFIG:Release>:-funroll-loops>
            $<$<CONFIG:Release>:-flto>
    )
    target_link_options(chesslib PRIVATE
            $<$<CONFIG:Release>:-flto>
    )

    if (NATIVE_ARCH)
        target_compile_options(chesslib PRIVATE $<$<CONFIG:Release>:-march=native>)
    else ()
        target_compile_options(chesslib PRIVATE
                $<$<CONFIG:Release>:-march=x86-64>
                $<$<CONFIG:Release>:-mtune=generic>
        )
    endif ()
endif ()

add_executable(chess_engine main.cpp)
target_link_libraries(chess_engine PRIVATE chesslib)

if (BUILD_TESTS)
    enable_testing()

    add_executable(chess_tests
            tests/test_main.cpp
            tests/test_perft.cpp
            tests/test_debug_suites.cpp
    )
    target_link_libraries(chess_tests PRIVATE chesslib)

    add_test(NAME chess_tests COMMAND chess_tests)
endif()
