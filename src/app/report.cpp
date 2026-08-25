#include "report.hpp"

#include "console.hpp"
#include "../utils/strings.hpp"

#include <cstdio>
#include <cstring>

namespace ui {

static void print_separator(color c = color::gray) {
    set_color(c);
    printf("  ");
    for (int i = 0; i < 70; i++)
        printf("-");
    printf("\n");
    set_color(color::normal);
}

static void print_component(const hwid::component& c) {
    bool ok = !utils::is_placeholder(c.value);

    if (ok) { set_color(color::green); printf("  [OK  ]"); }
    else    { set_color(color::red);   printf("  [MISS]"); }

    if (c.strong) { set_color(color::yellow); printf(" [STRONG]"); }
    else          { set_color(color::gray);   printf("          "); }

    set_color(color::normal);
    printf("  %-24s  ", c.name.c_str());

    if (ok) {
        set_color(color::white);
        printf("%-16s", c.value.c_str());
        if (!c.hint.empty()) {
            set_color(color::gray);
            printf("  %s", c.hint.c_str());
        }
    } else {
        set_color(color::darkred);
        printf("(%s)", (c.miss_reason && c.miss_reason[0]) ? c.miss_reason : "not detected");
    }

    set_color(color::normal);
    printf("\n");
}

static void print_bar(const char* label, int value, int total, color c) {
    const int width = 32;
    int filled = (total > 0) ? (value * width / total) : 0;

    printf("  %-10s  [", label);
    set_color(c);
    for (int i = 0; i < filled; i++)
        printf("#");
    set_color(color::gray);
    for (int i = filled; i < width; i++)
        printf("-");
    set_color(color::normal);
    printf("]  %2d / %2d", value, total);
}

void print_banner() {
    set_color(color::white);
    printf("\n  ====================================================\n");
    printf("  HWID COLLECTOR  v1.0\n");
    printf("  ====================================================\n");
    set_color(color::normal);
}

void print_section(const hwid::section& s) {
    printf("\n");
    set_color(color::cyan);
    printf("  -- %s ", s.title.c_str());
    set_color(color::gray);
    int used = 6 + (int)s.title.size();
    for (int i = used; i < 68; i++)
        printf("-");
    set_color(color::normal);
    printf("\n");

    for (const auto& item : s.items)
        print_component(item);
}

void print_summary(const std::vector<hwid::section>& sections) {
    int total_valid = 0, strong_valid = 0, strong_total = 0, total_all = 0;

    for (const auto& s : sections) {
        for (const auto& c : s.items) {
            bool ok = !utils::is_placeholder(c.value);
            total_all++;
            if (ok)
                total_valid++;
            if (c.strong) {
                strong_total++;
                if (ok)
                    strong_valid++;
            }
        }
    }

    printf("\n");
    print_separator();
    print_bar("Score", total_valid, total_all, color::green);
    printf("\n");
    print_bar("Strong", strong_valid, strong_total, color::yellow);
    printf("\n\n");

    const char* verdict;
    color verdict_color;
    if (strong_valid >= 5 && total_valid >= 18) {
        verdict = "GOAT -- fingerprint is bulletproof";
        verdict_color = color::yellow;
    } else if (strong_valid >= 4 && total_valid >= 14) {
        verdict = "EXCELLENT -- fingerprint is very strong";
        verdict_color = color::green;
    } else if (strong_valid >= 2 && total_valid >= 8) {
        verdict = "GOOD -- fingerprint is reliable";
        verdict_color = color::green;
    } else if (strong_valid >= 1 && total_valid >= 4) {
        verdict = "OK -- meets minimum threshold (TOLERANCE=4, STRONG=1)";
        verdict_color = color::yellow;
    } else {
        verdict = "WEAK -- may fail HWID check on login";
        verdict_color = color::red;
    }

    printf("  Verdict:  ");
    set_color(verdict_color);
    printf("%s\n", verdict);
    set_color(color::normal);

    print_separator(color::white);
}

}
