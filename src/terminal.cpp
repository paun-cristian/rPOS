#include "terminal.hpp"

Terminal::~Terminal() {
	disable_raw_mode();
}

Terminal::Terminal() {
	tcgetattr(STDIN_FILENO, &original_termios);
}

Terminal& Terminal::get_instance() {
	static Terminal instance;
	return instance;
}

void Terminal::enable_raw_mode() {
	if (is_raw_mode == true || !isatty(STDIN_FILENO)) {
		return;
	}

	struct termios raw = original_termios;
	raw.c_lflag &= ~(ECHO | ICANON);
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
	is_raw_mode = true;
}

void Terminal::disable_raw_mode() {
	if (is_raw_mode == false || !isatty(STDIN_FILENO)) {
		return;
	}

	tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
	is_raw_mode = false;
}

const std::string& Terminal::read_line() {
	current_history_index = 0;
	input_buffer.clear();

	if (!is_raw_mode) {
		if (!std::getline(std::cin, input_buffer)) {
			input_buffer = "exit";
		}
		return input_buffer;
	}

	std::cout << std::flush;

	char c;
	while (true) {
		ssize_t bytes_read = read(STDIN_FILENO, &c, 1);
		if (bytes_read <= 0) {
			input_buffer = "exit";
			return input_buffer;
		}

		switch (c) {
			case ENTER:
				std::cout << "\n";
				if (command_history.size() >= MAX_COMMAND_HISTORY) {
					command_history.pop_front();
				}
				if (!input_buffer.empty()) {
					command_history.push_back(input_buffer);
				}
				return input_buffer;
			case BACKSPACE:
				if (!input_buffer.empty()) {
					input_buffer.pop_back();
					std::cout << "\b \b" << std::flush;
				}
				break;
			case ESCAPE: {
				char s[2];
				int ret = read(STDIN_FILENO, s, 2);
				if (ret == 2 && s[0] == '[') {
					switch (s[1]) {
						case UP_ARROW:
							if (current_history_index < command_history.size()) {
								++current_history_index;
								CLEAR_LINE();
								input_buffer = command_history[command_history.size() - current_history_index];
								std::cout << input_buffer << std::flush;
							}
							break;
						case DOWN_ARROW:
							if (current_history_index > 1) {
								--current_history_index;
								CLEAR_LINE();
								input_buffer = command_history[command_history.size() - current_history_index];
								std::cout << input_buffer << std::flush;
							} else if (current_history_index == 1) {
								current_history_index--;
								CLEAR_LINE();
								input_buffer.clear();
								std::cout << std::flush;
							}
							break;
						default:
							break;
					}
				}
				break;
			}
			case END_OF_TRANSMISSION:
				if (input_buffer.empty()) {
					std::cout << "\n";
					input_buffer = "exit";
					return input_buffer;
				}
				break;
			default:
				if (static_cast<unsigned char>(c) < 32) {
					break;
				}
				if (input_buffer.size() < MAX_BUFFER_SIZE - 1) {
					input_buffer.push_back(c);
					std::cout << c << std::flush;
				} else {
					throw std::runtime_error("Input buffer overflow");
				}
				break;
		}
	}
}

