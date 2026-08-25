#include "smbios.hpp"

namespace hwid
{

    smbios_table &smbios_table::instance( )
    {
        static smbios_table table;
        return table;
    }

    void smbios_table::load( )
    {
        if ( m_loaded )
            return;

        DWORD size = GetSystemFirmwareTable( 'RSMB', 0, nullptr, 0 );
        if ( size == 0 )
            return;

        m_buffer.resize( size );
        m_loaded = GetSystemFirmwareTable( 'RSMB', 0, m_buffer.data( ), size ) != 0;
    }

    void smbios_table::for_each( const std::function<void( BYTE, BYTE, const BYTE * )> &fn ) const
    {
        if ( !m_loaded )
            return;

        const BYTE *end = m_buffer.data( ) + m_buffer.size( );
        const BYTE *data = m_buffer.data( ) + 8;

        while ( data + 4 < end )
        {
            BYTE type = data[ 0 ];
            BYTE length = data[ 1 ];
            if ( length < 4 || type == 127 )
                break;

            fn( type, length, data );

            data = next_structure( data );
            if ( data >= end )
                break;
        }
    }

    std::string smbios_table::string_at( const BYTE *structure, BYTE length, BYTE index ) const
    {
        if ( index == 0 )
            return "";

        const BYTE *end = m_buffer.data( ) + m_buffer.size( );
        const BYTE *p = structure + length;
        BYTE current = 1;

        while ( p < end && *p != 0 )
        {
            if ( current == index )
                return std::string( reinterpret_cast< const char * >( p ) );
            while ( p < end && *p != 0 )
                ++p;
            if ( p < end )
                ++p;
            ++current;
        }
        return "";
    }

    const BYTE *smbios_table::next_structure( const BYTE *data ) const
    {
        const BYTE *end = m_buffer.data( ) + m_buffer.size( );
        BYTE length = data[ 1 ];

        const BYTE *p = data + length;
        while ( p + 1 < end && !( p[ 0 ] == 0 && p[ 1 ] == 0 ) )
            ++p;
        return p + 2;
    }

}
