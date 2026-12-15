/* Widescreen: selects a 16:9 view when the package is active. psxrecomp widens the GTE
 * projection and keeps the BIOS boot, FMV and menus at 4:3.
 * Kula's sky is a full-screen backdrop, which psxrecomp's generic 2D-scene check reads as a
 * 2D screen and pillarboxes; the predicate tells it that a level is being played. */
#include "mod_plugins.h"

#define GAME_STATE 0x000A2EC0u /* 0 = menus, 1 = playing (Kula World PAL, SCES-01000) */

static int kwr_in_level(void) {
    return psx_mod_read_word(GAME_STATE) == 1u;
}

static void kwr_widescreen_activate(void) {
    (void)psx_mod_set_fixed_display_aspect(16u, 9u);
    psx_mod_set_world_scene_predicate(kwr_in_level);
}

PSX_MOD_CONSTRUCTOR(kwr_register_widescreen) {
    (void)psx_mod_register_activation_plugin("kwr.widescreen", kwr_widescreen_activate);
}
