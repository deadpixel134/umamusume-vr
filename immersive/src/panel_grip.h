#ifndef UMAVR_PANEL_GRIP_H
#define UMAVR_PANEL_GRIP_H
#include <stdint.h>

// XrTime is in nanoseconds. Zero is the menu's idle sentinel.
static inline int panel_settings_due(int64_t pressed_at, int64_t now) {
    return pressed_at != 0 && now >= pressed_at &&
        (uint64_t)now - (uint64_t)pressed_at >= UINT64_C(800000000);
}
#endif
