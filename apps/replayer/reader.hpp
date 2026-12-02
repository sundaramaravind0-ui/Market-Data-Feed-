#pragma once 

int open_file(const char* path);

void file_stats(int fd, struct stat* sb);

void* map(int fd, struct stat& sb);

void read_file(void* addr, int limit); 

void close_file(void* addr, struct stat& sb, int fd); 

