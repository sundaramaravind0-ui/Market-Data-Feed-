#include "reader.hpp"
#include <stdexcept>
#include <iostream>

int main(int argc, char* argv[]) {

	if (argc < 2) {
		throw std::logic_error("Not enough arguments"); 
	}

	try {
		Reader r{ argv[1] };

		r.print_messages();
	}
	catch (std::exception& e) {
		std::cerr << e.what(); 
	}
}