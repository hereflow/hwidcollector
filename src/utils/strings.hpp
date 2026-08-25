#pragma once

#include <string>

namespace utils
{

	std::string trim( const std::string &s );
	std::string truncate( const std::string &s, size_t max_len );
	bool is_placeholder( const std::string &s );

}
