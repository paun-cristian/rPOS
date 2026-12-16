cmake_minimum_required(VERSION 3.16)
project(rPOS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(rpos src/main.cpp)

enable_testing()
add_test(
	NAME cli_exit_file_smoke
	COMMAND rpos "${CMAKE_CURRENT_SOURCE_DIR}/tests/smoke.ops"
)
