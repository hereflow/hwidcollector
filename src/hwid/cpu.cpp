#include "hwid.hpp"

#include "smbios.hpp"
#include "../utils/hash.hpp"
#include "../utils/strings.hpp"

#include <windows.h>
#include <intrin.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <vector>

namespace hwid
{

    std::string cpu_vendor( )
    {
        int info[ 4 ] {};
        __cpuid( info, 0 );
        char id[ 13 ] {};
        memcpy( id, &info[ 1 ], 4 );
        memcpy( id + 4, &info[ 3 ], 4 );
        memcpy( id + 8, &info[ 2 ], 4 );
        return std::string( id, 12 );
    }

    std::pair<std::string, std::string> cpu_brand( )
    {
        int info[ 4 ] {};
        char brand[ 49 ] {};
        __cpuid( info, 0x80000002 ); memcpy( brand, info, 16 );
        __cpuid( info, 0x80000003 ); memcpy( brand + 16, info, 16 );
        __cpuid( info, 0x80000004 ); memcpy( brand + 32, info, 16 );

        std::string s = utils::trim( brand );
        if ( s.empty( ) || utils::is_placeholder( s ) )
            return { "invalid", "" };
        return { utils::fnv1a64( s ), utils::truncate( s, 36 ) };
    }

    std::pair<std::string, std::string> ram_serials( )
    {
        auto &smbios = smbios_table::instance( );
        std::vector<std::string> serials;

        smbios.for_each( [ & ]( BYTE type, BYTE length, const BYTE *data )
        {
            if ( type != 17 || length < 0x19 )
                return;
            std::string s = smbios.string_at( data, length, data[ 0x18 ] );
            if ( !s.empty( ) && s.length( ) >= 4 && !utils::is_placeholder( s )
                 && s.find_first_not_of( '0' ) != std::string::npos )
                serials.push_back( s );
        } );

        if ( serials.empty( ) )
            return { "invalid", "" };

        std::sort( serials.begin( ), serials.end( ) );
        std::string combined;
        for ( const auto &s : serials )
            combined += s + "|";

        char hint[ 32 ];
        sprintf_s( hint, "%d module%s", ( int ) serials.size( ), serials.size( ) == 1 ? "" : "s" );
        return { utils::fnv1a64( combined ), hint };
    }

    std::string ram_total( )
    {
        MEMORYSTATUSEX status {};
        status.dwLength = sizeof( status );
        if ( !GlobalMemoryStatusEx( &status ) )
            return "invalid";
        return utils::fnv1a64( std::to_string( status.ullTotalPhys ) );
    }

}
