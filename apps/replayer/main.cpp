#include "reader.hpp"
#include <sys/stat.h>
#include <stdexcept>

int main(int argc, char* argv[]) {

	if (argc < 2) {
		throw std::logic_error("Not enough arguments"); 
	}

	Reader r{ argv[0] }; 

	int limit = atoi(argv[1]); 

	r.print_messages(static_cast<size_t>(limit)); 
}