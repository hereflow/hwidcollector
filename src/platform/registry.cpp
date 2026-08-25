#include "registry.hpp"

namespace platform {

std::string reg_read_string(HKEY root, const char* sub_key, const char* value_name, bool wow64_view) {
    HKEY key = nullptr;
    DWORD access = KEY_READ | (wow64_view ? KEY_WOW64_64KEY : 0);
    if (RegOpenKeyExA(root, sub_key, 0, access, &key) != ERROR_SUCCESS)
        return "invalid";

    char buffer[1024]{};
    DWORD size = sizeof(buffer);
    bool ok = RegQueryValueExA(key, value_name, nullptr, nullptr,
                               reinterpret_cast<LPBYTE>(buffer), &size) == ERROR_SUCCESS;
    RegCloseKey(key);

    if (!ok || buffer[0] == '\0')
        return "invalid";
    return buffer;
}

}
