#include "hwid.hpp"

#include "../utils/hash.hpp"
#include "../utils/strings.hpp"

#include <windows.h>
#include <winioctl.h>

#include <cstdint>
#include <vector>

namespace hwid
{

    std::pair<std::string, std::string> disk_serial( const char *device_path )
    {
        HANDLE device = CreateFileA( device_path, 0,
                                     FILE_SHARE_READ | FILE_SHARE_WRITE,
                                     nullptr, OPEN_EXISTING, 0, nullptr );
        if ( device == INVALID_HANDLE_VALUE )
            return { "invalid", "" };

        STORAGE_PROPERTY_QUERY query {};
        query.PropertyId = StorageDeviceProperty;
        query.QueryType = PropertyStandardQuery;

        STORAGE_DESCRIPTOR_HEADER header {};
        DWORD returned = 0;
        if ( !DeviceIoControl( device, IOCTL_STORAGE_QUERY_PROPERTY,
                               &query, sizeof( query ), &header, sizeof( header ), &returned, nullptr ) )
        {
            CloseHandle( device );
            return { "invalid", "" };
        }

        std::vector<uint8_t> buffer( header.Size );
        if ( !DeviceIoControl( device, IOCTL_STORAGE_QUERY_PROPERTY,
                               &query, sizeof( query ), buffer.data( ), header.Size, &returned, nullptr ) )
        {
            CloseHandle( device );
            return { "invalid", "" };
        }
        CloseHandle( device );

        auto *desc = reinterpret_cast< STORAGE_DEVICE_DESCRIPTOR * >( buffer.data( ) );

        std::string model;
        if ( desc->ProductIdOffset )
            model = utils::truncate( utils::trim( reinterpret_cast< const char * >( buffer.data( ) + desc->ProductIdOffset ) ), 22 );

        if ( !desc->SerialNumberOffset )
            return { "invalid", model };

        std::string serial = utils::trim( reinterpret_cast< const char * >( buffer.data( ) + desc->SerialNumberOffset ) );
        if ( serial.empty( ) || utils::is_placeholder( serial ) )
            return { "invalid", model };

        return { utils::fnv1a64( serial ), model };
    }

    std::pair<std::string, std::string> disk0_serial( )
    {
        return disk_serial( "\\\\.\\PhysicalDrive0" );
    }

    std::pair<std::string, std::string> disk1_serial( )
    {
        return disk_serial( "\\\\.\\PhysicalDrive1" );
    }

}
