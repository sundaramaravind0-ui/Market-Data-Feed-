#pragma once 
#include <cstdint>
#include <cstddef>

inline std::uint16_t be16(const unsigned char* bytes) {
	return static_cast<std::uint16_t>(bytes[0] << 8 | bytes[1]); 
}


inline std::uint32_t be32(const unsigned char* bytes) {
	auto h = be16(bytes); 
	auto l = be16(bytes + 2); 

	return static_cast<std::uint32_t>(h) << 16 | l;
}

inline std::uint64_t be48(const unsigned char* bytes) {
	auto hi = be16(bytes); 
	auto mid = be16(bytes + 2); 
	auto low = be16(bytes + 4); 

	return static_cast<std::uint64_t>(hi) << 32 | static_cast<std::uint64_t>(mid) << 16 | low;
	
}


inline std::uint64_t be64(const unsigned char* bytes) {
	auto hi = be32(bytes); 
	auto low = be32(bytes + 4); 

	return static_cast<std::uint64_t>(hi) << 32 | low; 
}