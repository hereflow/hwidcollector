#include "console.hpp"

namespace ui {

static HANDLE g_console = nullptr;
static WORD   g_default_attrs = 0x07;

void init_console() {
    g_console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO info{};
    if (GetConsoleScreenBufferInfo(g_console, &info))
        g_default_attrs = info.wAttributes;

    SetConsoleOutputCP(CP_UTF8);
}

void set_color(color c) {
    SetConsoleTextAttribute(g_console, static_cast<WORD>(c));
}

void reset_color() {
    SetConsoleTextAttribute(g_console, g_default_attrs);
}

}
