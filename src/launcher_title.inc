/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "wiillr/launcher_wad.h"
static const unsigned char expected[1][32]={{
    0x67,0x8c,0x9e,0x1f,0x67,0xa9,0xb3,0x4c,0xd9,0x90,0x49,0xe2,0x99,0x75,0x1e,0x8d,
    0xc3,0x89,0x0b,0x1c,0xe8,0xfd,0x0e,0x09,0x17,0x9b,0x7e,0x1d,0x3c,0x71,0xfc,0x05}};
static bool view_supported(void) {
#if WIILLR_MM9_RENDERER
    return wii_mm9_renderer_view_supported();
#else
    return false;
#endif
}
bool wii_launcher_verify(const void* image,size_t size) {
    unsigned char actual[32];recompui_sha256_compute(image,size,actual);
    return !memcmp(actual,expected[0],sizeof actual);
}
static void mm9_launcher_controls(RecompLauncherCGameInfo* game) {
    static const char* const actions[]={"Previous weapon (L)","Next weapon (R)"};
    game->assist_binding_labels=actions;game->assist_binding_count=2;
    if(view_supported()) {
        game->has_supersampling=1;
        game->internal_resolution_labels=resolution_labels;
        game->internal_resolution_values=resolution_values;
        game->num_internal_resolutions=6;
        game->internal_resolution_note="Raster resolution for geometry and effects. Bitmap artwork retains its original detail.";
        game->aspect_labels=view_labels;game->num_aspect_labels=4;
        game->aspect_setting_label="View";
        game->aspect_setting_help="Fit to screen adapts the gameplay view to the window. Original 4:3 keeps the original view.";
    }
}
static const WiiLauncherWadTitle wad_title={
    .name="Mega Man 9",.region="USA",
    .original={0x0001000157523945ull,0x0000000100000025ull,
        {0x58,0x85,0x8c,0x85,0x66,0xa5,0x5e,0xde,0xec,0xc6,
         0xef,0x91,0x82,0xd7,0x6b,0x61,0xc3,0x89,0x71,0x42}},
    .boot_sha256=expected,.num_boot_hashes=1,.dlc_title=0x0001000577523945ull,
    .configure=mm9_launcher_controls
};
#include "wiillr/launcher_wad.inc"
