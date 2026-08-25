#include "strings.hpp"

namespace utils
{

    std::string trim( const std::string &s )
    {
        auto first = s.find_first_not_of( ' ' );
        if ( first == std::string::npos )
            return "";
        auto last = s.find_last_not_of( ' ' );
        return s.substr( first, last - first + 1 );
    }

    std::string truncate( const std::string &s, size_t max_len )
    {
        if ( s.size( ) <= max_len )
            return s;
        return s.substr( 0, max_len - 3 ) + "...";
    }

    bool is_placeholder( const std::string &s )
    {
        if ( s.empty( ) )
            return true;

        static const char *sentinels[ ] = {
            "invalid", "invalid-bios", "invalid-guid", "invalid-router", "invalid-storage",
            "Unknown", "To Be Filled By O.E.M.", "Default string",
            "System Serial Number", "Not Specified", "None",
            "00000000-0000-0000-0000-000000000000",
        };

        for ( const char *sentinel : sentinels )
            if ( s == sentinel )
                return true;
        return false;
    }

}
