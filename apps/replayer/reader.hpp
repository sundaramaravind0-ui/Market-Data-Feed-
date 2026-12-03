#pragma once 
#include <cstddef>

int open_file(const char* path);

void file_stats(int fd, struct stat* sb);

void* map(int fd, struct stat& sb);

void print_messages(const unsigned char* bytes, std::size_t size, std::size_t limit); 

void close_file(void* addr, struct stat& sb, int fd); 

