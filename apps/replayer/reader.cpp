#include "reader.hpp"
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdexcept>
#include <iostream>
#include <unistd.h>
#include <cstdint>
#include <string>


Reader::Reader(const char* path) {
    m_fd = open(path, O_RDONLY); 
    if (m_fd == -1) throw std::invalid_argument("path provided is not valid");

    if (fstat(m_fd, &m_sb) == -1) throw std::logic_error("fstat failed");

    if (m_sb.st_size == 0) throw std::logic_error("Invalid file size");

    m_addr = mmap(NULL, m_sb.st_size, PROT_READ, MAP_PRIVATE, m_fd, 0);

    if (m_addr == MAP_FAILED) throw std::runtime_error("mmap failed"); 
}

void Reader::print_messages() {
    const unsigned char* bytes = static_cast<const unsigned char*>(m_addr); 
    std::size_t pos{}; 

    while (pos + 2 <= static_cast<size_t>(m_sb.st_size)) {
        std::uint16_t len = static_cast<std::uint16_t>((bytes[pos] << 8) | bytes[pos + 1]); 

        if (pos + 2 + len > static_cast<size_t>(m_sb.st_size)) throw std::runtime_error("Truncated message at offset " + std::to_string(pos));

        char type = static_cast<char>(bytes[pos + 2]);

        std::cout << "offset=0x" << std::hex << pos << std::dec
            << "  len=" << len
            << "  type=" << type
            << '\n';

        pos += 2 + len;
    }
}

Reader::~Reader() {
    munmap(m_addr, m_sb.st_size); 
    close(m_fd); 
}