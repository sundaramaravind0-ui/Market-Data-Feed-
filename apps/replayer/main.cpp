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

	std::size_t limit = atoi(argv[2]); 

	print_messages(static_cast<const unsigned char*>(addr), static_cast<std::size_t>(sb.st_size), limit); 

	close_file(addr, sb, fd); 
}