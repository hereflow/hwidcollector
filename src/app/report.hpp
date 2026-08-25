#pragma once

#include "../hwid/hwid.hpp"

#include <vector>

namespace ui {

void print_banner();
void print_section(const hwid::section& s);
void print_summary(const std::vector<hwid::section>& sections);

}
