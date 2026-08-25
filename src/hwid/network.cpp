#include "hwid.hpp"

#include "../utils/hash.hpp"

#include <windows.h>
#include <iphlpapi.h>
#include <BluetoothAPIs.h>

#include <cstdio>
#include <cstring>
#include <vector>

#pragma comment(lib, "iphlpapi.lib")

namespace hwid
{

    std::string own_nic_mac( )
    {
        ULONG size = sizeof( IP_ADAPTER_INFO );
        std::vector<BYTE> buffer( size );

        DWORD rc = GetAdaptersInfo( reinterpret_cast< PIP_ADAPTER_INFO >( buffer.data( ) ), &size );
        if ( rc == ERROR_BUFFER_OVERFLOW )
        {
            buffer.resize( size );
            rc = GetAdaptersInfo( reinterpret_cast< PIP_ADAPTER_INFO >( buffer.data( ) ), &size );
        }
        if ( rc != NO_ERROR )
            return "invalid";

        auto *adapter = reinterpret_cast< PIP_ADAPTER_INFO >( buffer.data( ) );
        if ( !adapter || adapter->AddressLength == 0 )
            return "invalid";

        char mac[ 32 ];
        sprintf_s( mac, "%02X-%02X-%02X-%02X-%02X-%02X",
                   adapter->Address[ 0 ], adapter->Address[ 1 ], adapter->Address[ 2 ],
                   adapter->Address[ 3 ], adapter->Address[ 4 ], adapter->Address[ 5 ] );
        return mac;
    }

    std::string router_mac( )
    {
        ULONG size = 0;
        GetAdaptersInfo( nullptr, &size );
        if ( !size )
            return "invalid";

        std::vector<BYTE> buffer( size );
        if ( GetAdaptersInfo( reinterpret_cast< PIP_ADAPTER_INFO >( buffer.data( ) ), &size ) != NO_ERROR )
            return "invalid";

        auto *adapter = reinterpret_cast< PIP_ADAPTER_INFO >( buffer.data( ) );
        while ( adapter )
        {
            bool is_net = ( adapter->Type == MIB_IF_TYPE_ETHERNET || adapter->Type == IF_TYPE_IEEE80211 );
            bool has_gw = strlen( adapter->GatewayList.IpAddress.String ) > 0 &&
                strcmp( adapter->GatewayList.IpAddress.String, "0.0.0.0" ) != 0;

            if ( is_net && has_gw )
            {
                unsigned long a, b, c, d;
                IPAddr gateway = 0;
                if ( sscanf_s( adapter->GatewayList.IpAddress.String, "%lu.%lu.%lu.%lu",
                               &a, &b, &c, &d ) == 4 )
                    gateway = ( IPAddr ) ( a | ( b << 8 ) | ( c << 16 ) | ( d << 24 ) );

                ULONG mac[ 2 ] {};
                ULONG mac_len = 6;
                if ( SendARP( gateway, 0, mac, &mac_len ) == NO_ERROR )
                {
                    BYTE *p = reinterpret_cast< BYTE * >( mac );
                    char s[ 32 ];
                    sprintf_s( s, "%02X:%02X:%02X:%02X:%02X:%02X", p[ 0 ], p[ 1 ], p[ 2 ], p[ 3 ], p[ 4 ], p[ 5 ] );
                    return s;
                }
            }
            adapter = adapter->Next;
        }
        return "invalid";
    }

    std::string bluetooth_mac( )
    {
        HMODULE bt = LoadLibraryA( "bthprops.cpl" );
        if ( !bt )
            bt = LoadLibraryA( "bthprops.dll" );
        if ( !bt )
            return "invalid";

        using find_first_fn = HBLUETOOTH_RADIO_FIND( WINAPI * )( const BLUETOOTH_FIND_RADIO_PARAMS *, HANDLE * );
        using get_info_fn = DWORD( WINAPI * )( HANDLE, PBLUETOOTH_RADIO_INFO );
        using find_close_fn = BOOL( WINAPI * )( HBLUETOOTH_RADIO_FIND );

        auto p_find_first = ( find_first_fn ) GetProcAddress( bt, "BluetoothFindFirstRadio" );
        auto p_get_info = ( get_info_fn ) GetProcAddress( bt, "BluetoothGetRadioInfo" );
        auto p_find_close = ( find_close_fn ) GetProcAddress( bt, "BluetoothFindRadioClose" );
        if ( !p_find_first || !p_get_info || !p_find_close )
        {
            FreeLibrary( bt );
            return "invalid";
        }

        BLUETOOTH_FIND_RADIO_PARAMS params { sizeof( params ) };
        HANDLE radio = nullptr;
        HBLUETOOTH_RADIO_FIND find = p_find_first( &params, &radio );
        if ( !find )
        {
            FreeLibrary( bt );
            return "invalid";
        }

        BLUETOOTH_RADIO_INFO info { sizeof( info ) };
        DWORD rc = p_get_info( radio, &info );
        CloseHandle( radio );
        p_find_close( find );
        FreeLibrary( bt );

        if ( rc != ERROR_SUCCESS )
            return "invalid";

        char buffer[ 32 ];
        sprintf_s( buffer, "%02X:%02X:%02X:%02X:%02X:%02X",
                   info.address.rgBytes[ 5 ], info.address.rgBytes[ 4 ],
                   info.address.rgBytes[ 3 ], info.address.rgBytes[ 2 ],
                   info.address.rgBytes[ 1 ], info.address.rgBytes[ 0 ] );
        return utils::fnv1a64( buffer );
    }

}
