cmake_minimum_required(VERSION 3.14)
project(PositionPnLEngine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(position_engine
    src/PositionEngine.cpp
)

target_include_directories(position_engine PUBLIC src)

add_executable(position_pnl_app
    src/main.cpp
)

target_link_libraries(position_pnl_app PRIVATE position_engine)

add_executable(position_pnl_tests
    tests/PositionEngineTests.cpp
)

target_link_libraries(position_pnl_tests PRIVATE position_engine)

enable_testing()
add_test(NAME PositionPnLTests COMMAND position_pnl_tests)