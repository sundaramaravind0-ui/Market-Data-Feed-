#include "reader.hpp"
#include <stdexcept>
#include <iostream>

int main(int argc, char* argv[]) {

	if (argc < 2) {
		throw std::logic_error("Not enough arguments"); 
	}

	try {
		Reader r{ argv[1] };

		int limit = atoi(argv[2]);

		r.print_messages(static_cast<std::size_t>(limit));
	}
	catch (std::exception& e) {
		std::cerr << e.what(); 
	}
}