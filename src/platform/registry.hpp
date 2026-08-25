#pragma once

#include <string>
#include <windows.h>

namespace platform {

std::string reg_read_string(HKEY root,
                            const char* sub_key,
                            const char* value_name,
                            bool wow64_view = false);

}
