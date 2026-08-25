#pragma once

#include <windows.h>

namespace ui {

enum class color : WORD {
    normal  = 0x07,
    white   = 0x0F,
    green   = 0x0A,
    red     = 0x0C,
    yellow  = 0x0E,
    cyan    = 0x0B,
    gray    = 0x08,
    darkred = 0x04,
};

void init_console();
void set_color(color c);
void reset_color();

}
