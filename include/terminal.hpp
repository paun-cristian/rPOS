#pragma once

#include <termios.h>
#include <unistd.h>
#include <string>
#include <deque>
#include <iostream>
#include <stdexcept>

#define MAX_COMMAND_HISTORY 100
#define MAX_BUFFER_SIZE 1024
#define BACKSPACE 127
#define ENTER 0x0A
#define ESCAPE 0x1B
#define UP_ARROW 0x41
#define DOWN_ARROW 0x42
#define END_OF_TRANSMISSION 0x04
#define CLEAR_LINE() { std::cout << std::string(input_buffer.size(), '\b') << "\033[K"; }

class Terminal {
	private:
		std::deque<std::string> command_history;
		struct termios original_termios;
		std::string input_buffer;
		bool is_raw_mode{false};
		size_t current_history_index{0};

		Terminal();
		void disable_raw_mode();
	public:
		~Terminal();

		static Terminal& get_instance();
		const std::string& read_line();
		void enable_raw_mode();

};