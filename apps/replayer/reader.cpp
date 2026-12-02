#include "reader.hpp"
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdexcept>
#include <iostream>
#include <unistd.h>

int open_file(const char* path) {

	int fd = open(path, O_RDONLY);

	if (fd == -1) throw std::invalid_argument("fd provided is not valid");

	return fd;
}

void file_stats(int fd, struct stat* sb) {

	if (fstat(fd, sb) == -1) throw std::logic_error("fstat failed");
}

void* map(int fd, struct stat& sb) {

	if (sb.st_size == 0) throw std::logic_error("Invalid file size");

	auto addr = mmap(NULL, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);

	if (addr == MAP_FAILED) return nullptr;

	return addr;
}

void read_file(void* addr, int limit) {

	unsigned char* bytes = static_cast<unsigned char*>(addr); 

	for (int i{}; i < limit; i++) {
		std::cout << bytes[i];
	}
}

void close_file(void* addr, struct stat& sb, int fd) {
	munmap(addr, sb.st_size); 
	close(fd); 
}