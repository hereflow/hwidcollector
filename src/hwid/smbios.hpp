#pragma once

#include <windows.h>

#include <functional>
#include <string>
#include <vector>

namespace hwid
{

    class smbios_table {
    public:
        static smbios_table &instance( );

        bool is_loaded( ) const
        {
            return m_loaded;
        }

        void for_each( const std::function<void( BYTE type, BYTE length, const BYTE *data )> &fn ) const;
        std::string string_at( const BYTE *structure, BYTE length, BYTE index ) const;

    private:
        smbios_table( )
        {
            load( );
        }

        void load( );
        const BYTE *next_structure( const BYTE *data ) const;

        std::vector<BYTE> m_buffer;
        bool m_loaded = false;
    };

}
