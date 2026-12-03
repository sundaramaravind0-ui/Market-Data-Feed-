#include "reader.hpp"
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdexcept>
#include <iostream>
#include <unistd.h>
#include <cstdint>
#include <string>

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

void print_messages(const unsigned char* bytes, std::size_t size, std::size_t limit) {
    std::size_t pos = 0;
    std::size_t count = 0;

    while (count < limit && pos + 2 <= size) {
        std::uint16_t len = static_cast<std::uint16_t>((bytes[pos] << 8) | bytes[pos + 1]);

        if (pos + 2 + len > size) {
            throw std::runtime_error("truncated message at offset " + std::to_string(pos));
        }

        char type = static_cast<char>(bytes[pos + 2]);

        char event_code = static_cast<char>(bytes[pos + 13]); 

        std::cout << "offset=0x" << std::hex << pos << std::dec
            << "  len=" << len
            << "  type=" << type
            << " event code=" << event_code << '\n';

        pos += 2 + len;
        ++count;
    }
}

void close_file(void* addr, struct stat& sb, int fd) {
	munmap(addr, sb.st_size); 
	close(fd); 
}