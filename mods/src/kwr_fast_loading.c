/* Fast Loading: runs sustained disc loads faster in wall-clock time. Every guest VBlank,
 * CD deadline and interrupt is kept, so the game sees authentic timing. psxrecomp keeps its
 * own built-in loading mods out of release builds; this is the title's own package. */
#include "mod_plugins.h"

#include <stdlib.h>

static void kwr_fast_loading_activate(void) {
    char text[16] = "";
    long multiplier = 8;
    if (psx_mod_option_value("kwr.fast-loading", "fast-loading", "multiplier", text, sizeof text) && text[0]) {
        char* end = NULL;
        const long value = strtol(text, &end, 10);
        if (end && *end == '\0' && value >= 2 && value <= 16) multiplier = value;
    }
    /* release_frames 0: stop the moment the load ends */
    (void)psx_mod_set_load_acceleration((uint32_t)multiplier, 0u);
}

PSX_MOD_CONSTRUCTOR(kwr_register_fast_loading) {
    (void)psx_mod_register_activation_plugin("kwr.fast-loading", kwr_fast_loading_activate);
}
