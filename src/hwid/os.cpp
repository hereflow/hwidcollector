#include "hwid.hpp"

#include "../platform/registry.hpp"
#include "../utils/hash.hpp"
#include "../utils/strings.hpp"

#include <windows.h>

#include <cstdio>

#pragma comment(lib, "advapi32.lib")

namespace hwid
{

    std::string machine_guid( )
    {
        auto v = platform::reg_read_string( HKEY_LOCAL_MACHINE,
                                            "SOFTWARE\\Microsoft\\Cryptography", "MachineGuid", true );
        return utils::is_placeholder( v ) ? "invalid" : utils::fnv1a64( v );
    }

    std::string machine_sid( )
    {
        HKEY key;
        if ( RegOpenKeyExA( HKEY_LOCAL_MACHINE,
                            "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\ProfileList",
                            0, KEY_READ | KEY_WOW64_64KEY, &key ) != ERROR_SUCCESS )
            return "invalid";

        std::string sid;
        char name[ 256 ];
        DWORD index = 0;
        while ( true )
        {
            DWORD name_len = sizeof( name );
            if ( RegEnumKeyExA( key, index++, name, &name_len,
                                nullptr, nullptr, nullptr, nullptr ) != ERROR_SUCCESS )
                break;
            std::string sub( name, name_len );
            if ( sub.size( ) < 14 || sub.substr( 0, 9 ) != "S-1-5-21-" )
                continue;
            size_t last_dash = sub.rfind( '-' );
            if ( last_dash != std::string::npos && last_dash > 9 )
            {
                sid = sub.substr( 0, last_dash );
                break;
            }
        }
        RegCloseKey( key );

        return sid.empty( ) ? "invalid" : utils::fnv1a64( sid );
    }

    std::string windows_product_id( )
    {
        auto v = platform::reg_read_string( HKEY_LOCAL_MACHINE,
                                            "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", "ProductId", true );
        return utils::is_placeholder( v ) ? "invalid" : utils::fnv1a64( v );
    }

    std::pair<std::string, std::string> install_date( )
    {
        HKEY key;
        if ( RegOpenKeyExA( HKEY_LOCAL_MACHINE,
                            "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
                            0, KEY_READ | KEY_WOW64_64KEY, &key ) != ERROR_SUCCESS )
            return { "invalid", "" };

        DWORD timestamp = 0, size = sizeof( timestamp ), type = 0;
        bool ok = RegQueryValueExA( key, "InstallDate", nullptr, &type,
                                    reinterpret_cast< LPBYTE >( &timestamp ), &size ) == ERROR_SUCCESS;
        RegCloseKey( key );
        if ( !ok || timestamp == 0 )
            return { "invalid", "" };

        LONGLONG ticks = ( LONGLONG ) timestamp * 10000000LL + 116444736000000000LL;
        FILETIME ft { ( DWORD ) ( ticks & 0xFFFFFFFF ), ( DWORD ) ( ticks >> 32 ) };
        SYSTEMTIME st {};
        char date_buf[ 32 ] {};
        if ( FileTimeToSystemTime( &ft, &st ) )
            sprintf_s( date_buf, "%04d-%02d-%02d", st.wYear, st.wMonth, st.wDay );

        return { utils::fnv1a64( std::to_string( timestamp ) ), date_buf };
    }

    std::string sqm_machine_id( )
    {
        auto v = platform::reg_read_string( HKEY_LOCAL_MACHINE,
                                            "SOFTWARE\\Microsoft\\SQMClient", "MachineId", true );
        return utils::is_placeholder( v ) ? "invalid" : utils::fnv1a64( v );
    }

    std::string volume_serial( )
    {
        DWORD serial = 0;
        if ( !GetVolumeInformationA( "C:\\", nullptr, 0, &serial, nullptr, nullptr, nullptr, 0 ) )
            return "invalid";
        if ( serial == 0 )
            return "invalid";
        char buffer[ 16 ];
        sprintf_s( buffer, "%08X", serial );
        return utils::fnv1a64( buffer );
    }

}
