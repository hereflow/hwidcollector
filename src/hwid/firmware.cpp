#include "hwid.hpp"

#include "smbios.hpp"
#include "../platform/registry.hpp"
#include "../utils/hash.hpp"
#include "../utils/strings.hpp"

#include <windows.h>

#include <cstdio>

namespace hwid
{

    std::string bios_serial( )
    {
        auto v = platform::reg_read_string( HKEY_LOCAL_MACHINE,
                                            "HARDWARE\\DESCRIPTION\\System\\BIOS", "SystemSerialNumber" );
        return utils::is_placeholder( v ) ? "invalid" : utils::fnv1a64( v );
    }

    std::string baseboard_serial( )
    {
        auto v = platform::reg_read_string( HKEY_LOCAL_MACHINE,
                                            "HARDWARE\\DESCRIPTION\\System\\BIOS", "BaseBoardSerialNumber" );
        return utils::is_placeholder( v ) ? "invalid" : utils::fnv1a64( v );
    }

    std::pair<std::string, std::string> motherboard_model( )
    {
        auto v = platform::reg_read_string( HKEY_LOCAL_MACHINE,
                                            "HARDWARE\\DESCRIPTION\\System\\BIOS", "BaseBoardProduct" );
        if ( utils::is_placeholder( v ) )
            return { "invalid", "" };
        return { utils::fnv1a64( v ), utils::truncate( v, 22 ) };
    }

    std::pair<std::string, std::string> bios_version( )
    {
        HKEY key;
        if ( RegOpenKeyExA( HKEY_LOCAL_MACHINE, "HARDWARE\\DESCRIPTION\\System\\BIOS",
                            0, KEY_READ, &key ) != ERROR_SUCCESS )
            return { "invalid", "" };

        char version[ 512 ] {}, date[ 256 ] {};
        DWORD v_size = sizeof( version ), d_size = sizeof( date );
        RegQueryValueExA( key, "BIOSVersion", nullptr, nullptr, ( LPBYTE ) version, &v_size );
        RegQueryValueExA( key, "BIOSReleaseDate", nullptr, nullptr, ( LPBYTE ) date, &d_size );
        RegCloseKey( key );

        std::string v( version ), d( date );
        if ( utils::is_placeholder( v ) && utils::is_placeholder( d ) )
            return { "invalid", "" };
        return { utils::fnv1a64( v + "|" + d ), utils::is_placeholder( d ) ? "" : d };
    }

    std::string smbios_uuid( )
    {
        auto &smbios = smbios_table::instance( );
        std::string result;

        smbios.for_each( [ & ]( BYTE type, BYTE length, const BYTE *data )
        {
            if ( !result.empty( ) || type != 1 || length < 24 )
                return;

            const BYTE *u = data + 8;

            bool all_ff = true, all_zero = true;
            for ( int i = 0; i < 16; i++ )
            {
                if ( u[ i ] != 0xFF ) all_ff = false;
                if ( u[ i ] != 0x00 ) all_zero = false;
            }
            if ( all_ff || all_zero )
                return;

            char uuid[ 37 ];
            sprintf_s( uuid, "%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X",
                       u[ 3 ], u[ 2 ], u[ 1 ], u[ 0 ], u[ 5 ], u[ 4 ], u[ 7 ], u[ 6 ],
                       u[ 8 ], u[ 9 ], u[ 10 ], u[ 11 ], u[ 12 ], u[ 13 ], u[ 14 ], u[ 15 ] );
            result = utils::fnv1a64( uuid );
        } );

        return result.empty( ) ? "invalid" : result;
    }

    std::string chassis_serial( )
    {
        auto &smbios = smbios_table::instance( );
        std::string result;

        smbios.for_each( [ & ]( BYTE type, BYTE length, const BYTE *data )
        {
            if ( !result.empty( ) || type != 3 || length < 8 )
                return;
            std::string s = smbios.string_at( data, length, data[ 0x07 ] );
            if ( !s.empty( ) && s.length( ) >= 4 && !utils::is_placeholder( s )
                 && s.find_first_not_of( '0' ) != std::string::npos )
                result = utils::fnv1a64( s );
        } );

        return result.empty( ) ? "invalid" : result;
    }

}
