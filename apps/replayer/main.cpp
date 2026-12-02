#include "reader.hpp"
#include <sys/stat.h>
#include <stdexcept>

int main(int argc, char* argv[]) {

	if (argc < 2) {
		throw std::logic_error("Not enough arguments"); 
	}

	int fd = open_file(argv[1]);

	struct stat sb;

	file_stats(fd, &sb); 

	auto addr = map(fd, sb); 

	int limit = atoi(argv[2]); 

	read_file(addr, limit);

	close_file(addr, sb, fd); 
}