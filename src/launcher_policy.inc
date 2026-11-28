/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "launcher_title.inc"
static const char* game_caption(const WiiGx* gx){(void)gx;return "Mega Man 9";}
static bool product_pointing(const WiiGx* gx){(void)gx;return false;}
static bool product_default_fit(const RecompLauncherCGameInfo* game){(void)game;return false;}
static bool product_renderer_active(const WiiGx* gx){return gx->title==0x1000157523945ull;}
static bool product_active(const WiiGx* gx){return gx->title==0x1000157523945ull;}
static void product_extent(const WiiGx* gx,unsigned w,unsigned h,bool fit){(void)gx;(void)w;(void)h;(void)fit;}
static void product_in_session(void){wii_launcher_mods_in_session();}
static void product_mod_finish(const RecompLauncherCGameInfo* game,const RecompLauncherCSettings* before){(void)game;(void)before;}
static void product_host_actions(unsigned held){wii_mm9_mods_host_actions(held);}
static bool product_set_view(WiiGx* gx,int value){
#if WIILLR_MM9_RENDERER
    return gx->title!=0x1000157523945ull || wii_mm9_renderer_set_view(gx,(WiiMm9View)value);
#else
    (void)gx;(void)value;return false;
#endif
}
int wii_launcher_menu_start(const char* a,const char* b,unsigned c,unsigned d,bool e,bool f,char* g,size_t h,unsigned i){(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h;(void)i;return 2;}
bool wii_launcher_menu_verify(const void* a,size_t b){(void)a;(void)b;return false;}
bool wii_launcher_menu_session(const char* a){(void)a;return false;}
int wii_launcher_menu_package(WiiPackage* a,bool b,bool c){(void)a;(void)b;(void)c;return 2;}
