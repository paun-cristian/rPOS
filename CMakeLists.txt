cmake_minimum_required(VERSION 3.16)
project(rPOS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(rpos src/main.cpp)

add_library(rpos_domain STATIC
	src/bon.cpp
	src/catalog.cpp
	src/comanda.cpp
	src/masa.cpp
	src/parser.cpp
	src/pozitie_comanda.cpp
	src/produs.cpp
	src/pos.cpp
)

find_package(Threads REQUIRED)
target_link_libraries(Threads::Threads)

target_include_directories(rpos_domain PUBLIC include)

add_executable(domain_ownership_tests tests/domain_ownership_tests.cpp)
target_link_libraries(domain_ownership_tests PRIVATE rpos_domain)

add_executable(menu_parser_tests tests/menu_parser_tests.cpp)
target_link_libraries(menu_parser_tests PRIVATE rpos_domain)

add_executable(catalog_load_tests tests/catalog_load_tests.cpp)
target_link_libraries(catalog_load_tests PRIVATE rpos_domain)

add_executable(order_tests tests/order_tests.cpp)
target_link_libraries(order_tests PRIVATE rpos_domain)

enable_testing()
add_test(
	NAME cli_exit_file_smoke
	COMMAND rpos "${CMAKE_CURRENT_SOURCE_DIR}/tests/smoke.ops"
)
add_test(
	NAME domain_product_shared_ownership
	COMMAND domain_ownership_tests "${CMAKE_CURRENT_SOURCE_DIR}/tests/menu_ownership.csv"
)
add_test(
	NAME menu_parser
	COMMAND menu_parser_tests
)
add_test(
	NAME catalog_load_invalid_rows
	COMMAND catalog_load_tests "${CMAKE_CURRENT_SOURCE_DIR}/tests/menu_invalid_rows.csv"
)
add_test(
	NAME order_rules
	COMMAND order_tests
)
