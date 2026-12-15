/* Detail Distance: far cubes and items keep their full detail further away.
 *
 * Each world file (TGI, pointer at 0x000A52F0) carries 7 level-of-detail distances at
 * +0x110. Right after a world load the game builds its 9-phase table (0x000D0430) from them
 * (func_000263F8): phase 0 is the plain distance, the other phases blend towards shorter
 * fixed distances while the camera turns. Wrapping that builder and scaling the TGI values
 * first raises the plain distances and keeps the turning blur.
 *
 * More detail means more primitives. The game writes them into 48 KB per display buffer at
 * 0x179000 with no overflow check, and far detail can exceed that (world 10 at 300 %: about
 * 66 KB, then the game crashes). So the plugin also moves the primitive buffers into a larger
 * GPU-DMA arena: the main loop sets the write pointer (0x000A4CEC) at 0x412B8 and then calls
 * func_000431B8, and the wrap of that call re-points it. Addresses: SCES-01000 only. */
#include "mod_plugins.h"

#include <stdlib.h>

#define BUILD_LOD_TABLE 0x000263F8u
#define TGI_POINTER 0x000A52F0u
#define TGI_LOD_DISTANCES 0x110u
#define LOD_COUNT 7
#define AFTER_PRIM_POINTER_RESET 0x000431B8u
#define PRIM_WRITE_POINTER 0x000A4CECu
#define DISPLAY_BUFFER 0x000A52BCu /* which of the two buffers this frame draws into */
#define ARENA_HALF (256u * 1024u)  /* per display buffer; stock is 48 KB */

static uint32_t g_arena; /* 0: allocation failed, the game's own buffers stay */

static long option_percent(void) {
    char text[16] = "";
    if (!psx_mod_option_value("kwr.detail-distance", "detail-distance", "distance", text, sizeof text) || !text[0])
        return 200;
    char* end = NULL;
    const long value = strtol(text, &end, 10);
    return (end && *end == '\0' && value >= 100 && value <= 300) ? value : 200;
}

static int build_lod_table(struct CPUState* cpu) {
    const uint32_t tgi = psx_mod_read_word(TGI_POINTER);
    const long percent = option_percent();
    /* called once per world load, on values fresh from disc, so scaling never compounds */
    for (uint32_t i = 0; tgi && i < LOD_COUNT; i++) {
        const uint32_t at = tgi + TGI_LOD_DISTANCES + 4u * i;
        const long scaled = (long)(int32_t)psx_mod_read_word(at) * percent / 100;
        psx_mod_write_word(at, (uint32_t)(int32_t)scaled);
    }
    func_override_call_original(cpu);
    return 1;
}

static int repoint_prim_buffer(struct CPUState* cpu) {
    if (g_arena)
        psx_mod_write_word(PRIM_WRITE_POINTER, g_arena + (psx_mod_read_word(DISPLAY_BUFFER) ? ARENA_HALF : 0u));
    func_override_call_original(cpu);
    return 1;
}

static void detail_distance_activate(void) {
    if (!g_arena) g_arena = psx_mod_alloc_gpu_dma_memory(2u * ARENA_HALF, 4u);
}

PSX_MOD_CONSTRUCTOR(kwr_register_detail_distance) {
    (void)psx_mod_register_activation_plugin("kwr.detail-distance", detail_distance_activate);
    /* lui $t4, 0x000A: only wrap the function this was written for */
    static const uint32_t prologue[] = {0x3C0C000Au};
    (void)psx_mod_register_function_override("kwr.detail-distance", BUILD_LOD_TABLE, build_lod_table,
                                             prologue, 1, FO_CREDIT_SELF);
    /* lw $v1, %gp_rel(0x000A4950)($gp) */
    static const uint32_t reset_prologue[] = {0x8F831F70u};
    (void)psx_mod_register_function_override("kwr.detail-distance", AFTER_PRIM_POINTER_RESET,
                                             repoint_prim_buffer, reset_prologue, 1, FO_CREDIT_SELF);
}
