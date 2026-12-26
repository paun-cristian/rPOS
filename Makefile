.PHONY: all init build clear test

init:
	cmake -S . -B build

build: init
	cmake --build build

clear:
	rm -rf build

test: build
	ctest --test-dir build --output-on-failure

all: clear init build test
