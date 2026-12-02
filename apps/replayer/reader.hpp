#pragma once 

int open_file(const char* path);

void file_stats(int fd, struct& sb);

void* map(int fd, struct& sb);

void read_file(void* addr, int limit); 

