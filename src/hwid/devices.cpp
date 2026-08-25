#include "hwid.hpp"

#include "../utils/hash.hpp"
#include "../utils/strings.hpp"

#include <windows.h>
#include <setupapi.h>
#include <devguid.h>

#include <cstdio>
#include <cstring>
#include <string>

#pragma comment(lib, "setupapi.lib")

namespace hwid
{

    static std::string device_class_hash( const GUID &class_guid, bool filter_pci_usb, DWORD max_devices = 0 )
    {
        HDEVINFO dev_info = SetupDiGetClassDevs( &class_guid, nullptr, nullptr, DIGCF_PRESENT );
        if ( dev_info == INVALID_HANDLE_VALUE )
            return "invalid";

        std::string combined;
        SP_DEVINFO_DATA dev_data { sizeof( dev_data ) };

        for ( DWORD i = 0; SetupDiEnumDeviceInfo( dev_info, i, &dev_data ); i++ )
        {
            char buffer[ 512 ] {};
            if ( SetupDiGetDeviceRegistryPropertyA( dev_info, &dev_data, SPDRP_HARDWAREID,
                                                    nullptr, ( PBYTE ) buffer, sizeof( buffer ) - 1, nullptr ) )
            {
                std::string id( buffer );
                if ( !filter_pci_usb || id.find( "PCI" ) != std::string::npos
                     || id.find( "USB" ) != std::string::npos )
                    combined += id + "|";
            }
            if ( max_devices && i >= max_devices )
                break;
        }

        SetupDiDestroyDeviceInfoList( dev_info );
        return combined.empty( ) ? "invalid" : utils::fnv1a64( combined );
    }

    std::string gpu_hardware_id( )
    {
        return device_class_hash( GUID_DEVCLASS_DISPLAY, false );
    }

    std::string audio_hardware_id( )
    {
        static const GUID media_class =
        { 0x4d36e96c, 0xe325, 0x11ce, { 0xbf, 0xc1, 0x08, 0x00, 0x2b, 0xe1, 0x03, 0x18 } };
        return device_class_hash( media_class, false );
    }

    std::string usb_host_hardware_id( )
    {
        static const GUID usb_class =
        { 0x36fc9e60, 0xc465, 0x11cf, { 0x80, 0x56, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };
        return device_class_hash( usb_class, false, 7 );
    }

    std::string nic_hardware_id( )
    {
        static const GUID net_class =
        { 0x4d36e972, 0xe325, 0x11ce, { 0xbf, 0xc1, 0x08, 0x00, 0x2b, 0xe1, 0x03, 0x18 } };
        return device_class_hash( net_class, true );
    }

    std::string monitor_device_id( )
    {
        DISPLAY_DEVICEA dev { sizeof( dev ) };
        if ( !EnumDisplayDevicesA( nullptr, 0, &dev, 0 ) )
            return "invalid";
        std::string id( dev.DeviceID );
        if ( id.empty( ) || utils::is_placeholder( id ) )
            return "invalid";
        return utils::fnv1a64( id );
    }

    std::string monitor_edid( )
    {
        HKEY display;
        if ( RegOpenKeyExA( HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Enum\\DISPLAY",
                            0, KEY_READ, &display ) != ERROR_SUCCESS )
            return "invalid";

        std::string result;
        char model[ 256 ];
        DWORD model_index = 0;

        while ( result.empty( ) )
        {
            DWORD model_len = sizeof( model );
            if ( RegEnumKeyExA( display, model_index++, model, &model_len,
                                nullptr, nullptr, nullptr, nullptr ) != ERROR_SUCCESS )
                break;

            std::string model_path = std::string( "SYSTEM\\CurrentControlSet\\Enum\\DISPLAY\\" ) + model;
            HKEY model_key;
            if ( RegOpenKeyExA( HKEY_LOCAL_MACHINE, model_path.c_str( ), 0, KEY_READ, &model_key ) != ERROR_SUCCESS )
                continue;

            char instance[ 256 ];
            DWORD inst_index = 0;
            while ( result.empty( ) )
            {
                DWORD inst_len = sizeof( instance );
                if ( RegEnumKeyExA( model_key, inst_index++, instance, &inst_len,
                                    nullptr, nullptr, nullptr, nullptr ) != ERROR_SUCCESS )
                    break;

                std::string params_path = model_path + "\\" + instance + "\\Device Parameters";
                HKEY params;
                if ( RegOpenKeyExA( HKEY_LOCAL_MACHINE, params_path.c_str( ), 0, KEY_READ, &params ) != ERROR_SUCCESS )
                    continue;

                BYTE edid[ 256 ] {};
                DWORD edid_size = sizeof( edid );
                if ( RegQueryValueExA( params, "EDID", nullptr, nullptr, edid, &edid_size ) == ERROR_SUCCESS
                     && edid_size >= 128 )
                {

                    for ( int d = 0; d < 4 && result.empty( ); d++ )
                    {
                        const BYTE *desc = edid + 54 + d * 18;
                        if ( desc[ 0 ] == 0 && desc[ 1 ] == 0 && desc[ 2 ] == 0 && desc[ 3 ] == 0xFF )
                        {
                            std::string s;
                            for ( int i = 5; i < 18; i++ )
                            {
                                if ( desc[ i ] == 0x0A || desc[ i ] == 0x00 )
                                    break;
                                s += static_cast< char >( desc[ i ] );
                            }
                            s = utils::trim( s );
                            if ( !s.empty( ) && s.length( ) >= 4 && !utils::is_placeholder( s ) )
                                result = utils::fnv1a64( s );
                        }
                    }

                    if ( result.empty( ) )
                    {
                        DWORD serial32 = 0;
                        WORD  mfr16 = 0, product16 = 0;
                        memcpy( &mfr16, edid + 8, 2 );
                        memcpy( &product16, edid + 10, 2 );
                        memcpy( &serial32, edid + 12, 4 );
                        if ( serial32 != 0 && serial32 != 0x01010101 )
                        {
                            char buffer[ 32 ];
                            sprintf_s( buffer, "%04X%04X%08X", mfr16, product16, serial32 );
                            result = utils::fnv1a64( buffer );
                        }
                    }
                }
                RegCloseKey( params );
            }
            RegCloseKey( model_key );
        }

        RegCloseKey( display );
        return result.empty( ) ? "invalid" : result;
    }

}
