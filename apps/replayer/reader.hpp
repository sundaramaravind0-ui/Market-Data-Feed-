#pragma once 
#include <cstddef>
#include <sys/stat.h>


class Reader {
private: 
	int m_fd; 
	struct stat m_sb; 
	void* m_addr; 

public: 
	Reader(const char* path); 

	void print_messages(std::size_t limit);

	~Reader(); 

};