
cmake_minimum_required(VERSION 3.28)
project(aoc2017 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

file(GLOB DAY_DIRS CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/day*")

include(GoogleTest)

enable_testing()

foreach(DAY_DIR ${DAY_DIRS})
    get_filename_component(DAY_NAME ${DAY_DIR} NAME)

    # Solution executable
    add_executable(${DAY_NAME}
            "${DAY_DIR}/main.cpp"
            "${DAY_DIR}/solution.cpp"
    )

    # Test executable
    add_executable(${DAY_NAME}_tests
            "${DAY_DIR}/tests.cpp"
            "${DAY_DIR}/solution.cpp"
    )

    foreach(TARGET ${DAY_NAME} ${DAY_NAME}_tests)
        target_compile_features(${TARGET} PRIVATE cxx_std_20)

        target_compile_definitions(${TARGET} PRIVATE
                AOC_PROJECT_ROOT="${CMAKE_SOURCE_DIR}"
        )

        target_include_directories(${TARGET} PRIVATE
                "${CMAKE_SOURCE_DIR}/src"
        )
    endforeach()

    target_link_libraries(${DAY_NAME}_tests PRIVATE
            GTest::gtest_main
    )

    gtest_discover_tests(${DAY_NAME}_tests)
endforeach()
