cmake_minimum_required(VERSION 3.16)
project(rPOS LANGUAGES CXX)

file(GLOB RPOS_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM RPOS_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(rpos_domain STATIC ${RPOS_SOURCES})


find_package(Threads REQUIRED)
target_link_libraries(rpos_domain PUBLIC Threads::Threads)

target_include_directories(rpos_domain PUBLIC include)

add_executable(rpos src/main.cpp)
target_link_libraries(rpos PRIVATE rpos_domain)

add_executable(domain_ownership_tests tests/domain_ownership_tests.cpp)
target_link_libraries(domain_ownership_tests PRIVATE rpos_domain)

add_executable(menu_parser_tests tests/menu_parser_tests.cpp)
target_link_libraries(menu_parser_tests PRIVATE rpos_domain)

add_executable(catalog_load_tests tests/catalog_load_tests.cpp)
target_link_libraries(catalog_load_tests PRIVATE rpos_domain)

add_executable(order_tests tests/order_tests.cpp)
target_link_libraries(order_tests PRIVATE rpos_domain)

add_executable(app_args_tests tests/app_args_tests.cpp)
target_link_libraries(app_args_tests PRIVATE rpos_domain)

add_executable(print_service_tests tests/print_service_tests.cpp)
target_link_libraries(print_service_tests PRIVATE rpos_domain)

enable_testing()
add_test(
	NAME cli_exit_file_smoke
	COMMAND sh -c "$<TARGET_FILE:rpos> \"${CMAKE_CURRENT_SOURCE_DIR}/tests/menu_ownership.csv\" \"${CMAKE_CURRENT_BINARY_DIR}/smoke_out\" < \"${CMAKE_CURRENT_SOURCE_DIR}/tests/smoke.ops\""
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
add_test(
	NAME app_args
	COMMAND app_args_tests
)
add_test(
	NAME print_service
	COMMAND print_service_tests "${CMAKE_CURRENT_BINARY_DIR}/print_service_out"
)

find_package(Python3 3.8 COMPONENTS Interpreter REQUIRED)

function(add_scenario name menu)
	set(scenario_dir "${CMAKE_CURRENT_SOURCE_DIR}/tests/scenarios")
	add_test(
		NAME scenario_${name}
		COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/run_scenario.py
			--rpos $<TARGET_FILE:rpos>
			--menu ${menu}
			--ops ${scenario_dir}/${name}.ops
			--workdir ${CMAKE_CURRENT_BINARY_DIR}/scenario_${name}
			--checks ${scenario_dir}/${name}.py
	)
	set_tests_properties(scenario_${name} PROPERTIES TIMEOUT 60)
endfunction()

set(SCENARIO_MENU "${CMAKE_CURRENT_SOURCE_DIR}/tests/menu_scenario.csv")
add_scenario(pdf_example ${SCENARIO_MENU})
add_scenario(two_tables ${SCENARIO_MENU})
add_scenario(no_overwrite ${SCENARIO_MENU})
add_scenario(errors ${SCENARIO_MENU})
add_scenario(write_failure ${SCENARIO_MENU})
add_scenario(missing_menu "${CMAKE_CURRENT_SOURCE_DIR}/tests/does_not_exist.csv")
