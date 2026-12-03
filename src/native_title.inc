/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "wiillr/mm9_dlc.h"
#include "wiillr/mm9_mods.h"
#if WIILLR_MM9_RENDERER
#include "wiillr/mm9_renderer_hook.h"
#endif
enum {HOOK_MODS=1,HOOK_DLC=2,HOOK_RENDERER=4};
static void mm9_hook_pages(void) {
    /* SAVE returns false after staging its native snapshot: it must still
     * run before the original body, including when that body is bound. */
    const u32 mods[]={0x00d,0x089,0x0aa,0x0b5,0x0b7,0x0ba,0x0d5};
    for(u32 i=0;i<sizeof mods/sizeof *mods;++i)hook_pages[mods[i]]|=HOOK_MODS;
    hook_pages[0x24c]|=HOOK_DLC;hook_pages[0x24d]|=HOOK_DLC;
#if WIILLR_MM9_RENDERER
    /* Compositor/screen, sprite/HUD, frame continuations, HBM and texture
     * invalidation. Generated same-page seams remain inside their bodies. */
    const u32 renderer[]={0x083,0x099,0x09b,0x0a7,0x0d5,0x0e7,0x0e8,0x0ea,0x113};
    for(u32 i=0;i<sizeof renderer/sizeof *renderer;++i)hook_pages[renderer[i]]|=HOOK_RENDERER;
#endif
}
static bool mm9_dispatch_hooks(CPUState* cpu,u32 address,u8 hooks) {
    if((hooks&HOOK_MODS) && ((address&0xfffc0000u)==0x80080000u || address==0x8000d664u) &&
       wii_mm9_mods_dispatch(cpu,address))return true;
    if((hooks&HOOK_DLC) && (address&0xffffe000u)==0x8024c000u && wii_mm9_dlc_dispatch(cpu,address))return true;
#if WIILLR_MM9_RENDERER
    if((hooks&HOOK_RENDERER) && wii_mm9_renderer_hook_dispatch(cpu,address))return true;
#endif
    return false;
}
static void mm9_invalidate(u32 address,u32 size) {
    const u32 physical=address&0x1fffffffu;
    wii_mm9_mods_invalidate(address,size);
    if(physical<0x24e000u && (u64)physical+size>0x24c000u)wii_mm9_dlc_invalidate(address,size);
#if WIILLR_MM9_RENDERER
    wii_mm9_renderer_hook_invalidate(address,size);
#endif
}
