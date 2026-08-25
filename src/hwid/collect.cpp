#include "hwid.hpp"

#include "../utils/hash.hpp"

namespace hwid {

std::vector<section> collect_all() {
    auto [mb_hash, mb_hint]           = motherboard_model();
    auto [d0_hash, d0_hint]           = disk0_serial();
    auto [d1_hash, d1_hint]           = disk1_serial();
    auto [brand_hash, brand_hint]     = cpu_brand();
    auto [ram_hash, ram_hint]         = ram_serials();
    auto [install_hash, install_hint] = install_date();
    auto [bios_hash, bios_hint]       = bios_version();

    return {
        {
            "HARDWARE (STRONG)",
            {
                { "SMBIOS UUID",       smbios_uuid(),      "",       true, "not found"    },
                { "BIOS Serial",       bios_serial(),      "",       true, "OEM default"  },
                { "Baseboard Serial",  baseboard_serial(), "",       true, "OEM default"  },
                { "Chassis Serial",    chassis_serial(),   "",       true, "OEM default"  },
                { "Disk0 Serial",      d0_hash,            d0_hint,  true, "not found"    },
                { "Disk1 Serial",      d1_hash,            d1_hint,  true, "not present"  },
                { "Motherboard Model", mb_hash,            mb_hint,  true, "OEM default"  },
                { "RAM Serials",       ram_hash,           ram_hint, true, "not readable" },
                { "Monitor EDID",      monitor_edid(),     "",       true, "no EDID data" },
            },
        },
        {
            "OS / INSTALL",
            {
                { "Machine GUID",       machine_guid(),       "",           false, nullptr },
                { "Machine SID",        machine_sid(),        "",           false, nullptr },
                { "Windows Product ID", windows_product_id(), "",           false, nullptr },
                { "Install Date",       install_hash,         install_hint, false, nullptr },
                { "SQM Machine ID",     sqm_machine_id(),     "",           false, nullptr },
                { "Volume Serial (C:)", volume_serial(),      "",           false, nullptr },
            },
        },
        {
            "CPU",
            {
                { "CPU Vendor ID", utils::fnv1a64(cpu_vendor()), cpu_vendor(), false, nullptr },
                { "CPU Brand",     brand_hash,                   brand_hint,   false, nullptr },
            },
        },
        {
            "PERIPHERALS",
            {
                { "GPU Hardware ID",     gpu_hardware_id(),      "", false, nullptr      },
                { "Monitor Device ID",   monitor_device_id(),    "", false, nullptr      },
                { "Audio Controller",    audio_hardware_id(),    "", false, nullptr      },
                { "USB Host Controller", usb_host_hardware_id(), "", false, nullptr      },
                { "NIC Hardware ID",     nic_hardware_id(),      "", false, nullptr      },
                { "Bluetooth MAC",       bluetooth_mac(),        "", false, "no adapter" },
                { "RAM Total",           ram_total(),            "", false, nullptr      },
            },
        },
        {
            "NETWORK",
            {
                { "Router MAC",   router_mac(),  "",        false, "no gateway" },
                { "NIC MAC",      own_nic_mac(), "",        false, nullptr      },
                { "BIOS Version", bios_hash,     bios_hint, false, nullptr      },
            },
        },
    };
}

}
