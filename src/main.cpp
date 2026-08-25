#include "hwid/hwid.hpp"
#include "app/console.hpp"
#include "app/report.hpp"

#include <cstdio>

int main( )
{
    ui::init_console( );
    ui::print_banner( );

    auto sections = hwid::collect_all( );

    for ( const auto &s : sections )
        ui::print_section( s );

    ui::print_summary( sections );

    ui::reset_color( );
    printf( "\n  Press ENTER to exit...\n" );
    getchar( );
    return 0;
}
