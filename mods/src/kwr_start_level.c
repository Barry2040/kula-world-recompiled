/* Start Level: "Arcade" starts in the world and level picked in the launcher's Mods page.
 *
 * Wraps the game's 1-player menu (SinglePlayerMenu, 0x000491A8). When the menu has just
 * started an Arcade game, the plugin sets curWorld/curLevel and asks the main loop to load
 * that world, the same request "Load Game" makes. Load Game and Time Trial are unchanged.
 * Addresses are Kula World PAL (SCES-01000) only; the manifest targets that id. */
#include "mod_plugins.h"

#include <stdlib.h>

#define PKG "kwr.start-level"
#define FEATURE "start-level"
#define SINGLE_PLAYER_MENU 0x000491A8u
#define GAME_MODE 0x000A2E48u      /* 0 = normal 1-player game */
#define CUR_LEVEL 0x000A2EA0u      /* level within the world, 0-14 */
#define CUR_WORLD 0x000A2EA4u      /* 0-9 */
#define LOADED_WORLD 0x000A2EA8u   /* world whose file is in RAM */
#define LOAD_NEW_WORLD 0x000A2EACu
#define SKIP_NEXT_LOAD 0x000A2EB0u
#define GAME_STATE 0x000A2EC0u     /* 0 = menus, 1 = playing */

static long option(const char* id, long lo, long hi) {
    char text[16] = "";
    if (!psx_mod_option_value(PKG, FEATURE, id, text, sizeof text) || !text[0]) return lo;
    char* end = NULL;
    const long value = strtol(text, &end, 10);
    return (end && *end == '\0' && value >= lo && value <= hi) ? value : lo;
}

static int start_level_menu(struct CPUState* cpu) {
    const uint32_t state = psx_mod_read_word(GAME_STATE);
    func_override_call_original(cpu);
    /* Arcade: the menu entered play without requesting a world load (Load Game requests one) */
    if (state != 0 || psx_mod_read_word(GAME_STATE) != 1 || psx_mod_read_word(GAME_MODE) != 0 ||
        psx_mod_read_word(LOAD_NEW_WORLD) != 0)
        return 1;
    const uint32_t world = (uint32_t)(option("world", 1, 10) - 1);
    psx_mod_write_word(CUR_WORLD, world);
    psx_mod_write_word(CUR_LEVEL, (uint32_t)(option("level", 1, 15) - 1));
    psx_mod_write_word(LOAD_NEW_WORLD, 1);
    psx_mod_write_word(SKIP_NEXT_LOAD, world == psx_mod_read_word(LOADED_WORLD));
    return 1;
}

PSX_MOD_CONSTRUCTOR(kwr_register_start_level) {
    /* addiu $sp, $sp, -0x30: only wrap the function this was written for */
    static const uint32_t prologue[] = {0x27BDFFD0u};
    (void)psx_mod_register_function_override(PKG, SINGLE_PLAYER_MENU, start_level_menu,
                                             prologue, 1, FO_CREDIT_SELF);
}
