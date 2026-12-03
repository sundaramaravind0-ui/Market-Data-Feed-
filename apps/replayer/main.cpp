#include "reader.hpp"
#include <stdexcept>
#include <iostream>

int main(int argc, char* argv[]) {

	if (argc < 2) {
		throw std::logic_error("Not enough arguments"); 
	}

	std::cout << "Creating reader\n";
	Reader r{ argv[0] }; 

	int limit = atoi(argv[1]); 

	std::cout << "Reading file\n";
	r.print_messages(static_cast<size_t>(limit)); 
}