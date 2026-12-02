#include "reader.hpp"
#include <sys/stat.h>

int main() {

	int fd = open_file("/home/shorsorstone/data/12302019.NASDAQ_ITCH50"); 

	struct stat sb;

	file_stats(fd, &sb); 

	auto addr = map(fd, sb); 

	read_file(addr, 100);

	close_file(addr, sb, fd); 
}