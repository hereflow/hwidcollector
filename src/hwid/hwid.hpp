#pragma once

#include <string>
#include <utility>
#include <vector>

namespace hwid
{

    std::string smbios_uuid( );
    std::string bios_serial( );
    std::string baseboard_serial( );
    std::string chassis_serial( );
    std::pair<std::string, std::string> motherboard_model( );
    std::pair<std::string, std::string> bios_version( );
    std::pair<std::string, std::string> disk_serial( const char *device_path );
    std::pair<std::string, std::string> disk0_serial( );
    std::pair<std::string, std::string> disk1_serial( );
    std::string cpu_vendor( );
    std::pair<std::string, std::string> cpu_brand( );
    std::pair<std::string, std::string> ram_serials( );
    std::string ram_total( );
    std::string gpu_hardware_id( );
    std::string audio_hardware_id( );
    std::string usb_host_hardware_id( );
    std::string nic_hardware_id( );
    std::string monitor_device_id( );
    std::string monitor_edid( );
    std::string machine_guid( );
    std::string machine_sid( );
    std::string windows_product_id( );
    std::pair<std::string, std::string> install_date( );
    std::string sqm_machine_id( );
    std::string volume_serial( );
    std::string own_nic_mac( );
    std::string router_mac( );
    std::string bluetooth_mac( );

    struct component {
        std::string name;
        std::string value;
        std::string hint;
        bool        strong = false;
        const char *miss_reason = nullptr;
    };

    struct section {
        std::string title;
        std::vector<component> items;
    };

    std::vector<section> collect_all( );

}
