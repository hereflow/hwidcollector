#include "hash.hpp"

#include <cstdint>

namespace utils
{

    std::string fnv1a64( const std::string &input )
    {
        uint64_t hash = 14695981039346656037ull;
        for ( unsigned char c : input )
        {
            hash ^= c;
            hash *= 1099511628211ull;
        }

        static const char digits[ ] = "0123456789ABCDEF";
        std::string out;
        out.reserve( 16 );
        for ( int shift = 60; shift >= 0; shift -= 4 )
            out.push_back( digits[ ( hash >> shift ) & 0xF ] );
        return out;
    }

}
