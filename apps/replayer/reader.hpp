#pragma once 
#include <cstddef>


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