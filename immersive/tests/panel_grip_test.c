#include <assert.h>
#include "../src/panel_grip.h"

int main(void) {
    const int64_t start = 5000000000LL;
    assert(!panel_settings_due(0, start));
    assert(!panel_settings_due(start, start - 1));
    assert(!panel_settings_due(start, start + 750000000));
    assert(!panel_settings_due(start, start + 799999999));
    assert(panel_settings_due(start, start + 800000000));
    assert(panel_settings_due(start, start + 810000000));
    return 0;
}
