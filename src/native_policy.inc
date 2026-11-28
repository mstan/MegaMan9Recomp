/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "native_title.inc"
static void product_hook_pages(void){mm9_hook_pages();}
static bool dispatch_hooks(CPUState* c,u32 a,u8 h){return mm9_dispatch_hooks(c,a,h);}
static void product_invalidate(u32 a,u32 s){mm9_invalidate(a,s);}
