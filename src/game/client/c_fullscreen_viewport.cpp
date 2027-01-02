#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>

#include "tier0/memalloc.h"

extern "C" void* g_pPanelMgr_14D40B358;
extern "C" void FullscreenViewport_Base_1404C3AE0(u8*, int, int);
extern "C" void* SubPanel_Ctor_140A6BCA0(void*);

// @decomp va=0x140a6c0f0 size=239 status=cleaned subsys=weapons_and_combat symbol=FullscreenViewport_Initialize
extern "C" DECOMP_NOINLINE void FullscreenViewport_Initialize(u8* self, int oldWide, int oldTall)
{
    FullscreenViewport_Base_1404C3AE0(self, oldWide, oldTall);
    void** selfVtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void (__fastcall*)(u8*, s32)>(selfVtbl[0x860 / 8])(self, 0);
    selfVtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void (__fastcall*)(u8*)>(selfVtbl[0x840 / 8])(self);
    void* mem = MemAlloc_Get()->AllocImpl(0x3b0);
    void* sub = (mem != nullptr) ? SubPanel_Ctor_140A6BCA0(mem) : nullptr;
    void* mgr = g_pPanelMgr_14D40B358;
    *reinterpret_cast<void**>(self + 0x2e8) = sub;
    void** mgrVtbl = *reinterpret_cast<void***>(mgr);
    void** subVtbl = *reinterpret_cast<void***>(sub);
    void* subHandle = reinterpret_cast<void* (__fastcall*)(void*)>(subVtbl[0])(sub);
    unsigned order;
    _addcarry_u32(0, static_cast<unsigned>(-20), 0, &order);
    reinterpret_cast<void (__fastcall*)(void*, void*, s32)>(mgrVtbl[0x88 / 8])(PointerOps::ThroughSimd(mgr), subHandle, order);
    sub = *reinterpret_cast<void**>(self + 0x2e8);
    subVtbl = *reinterpret_cast<void***>(sub);
    reinterpret_cast<void (__fastcall*)(void*, s32)>(subVtbl[0x130 / 8])(sub, 0);
    sub = *reinterpret_cast<void**>(self + 0x2e8);
    mgr = g_pPanelMgr_14D40B358;
    subVtbl = *reinterpret_cast<void***>(sub);
    mgrVtbl = *reinterpret_cast<void***>(mgr);
    subHandle = reinterpret_cast<void* (__fastcall*)(void*)>(PointerOps::ThroughCarry(subVtbl)[0])(sub);
    reinterpret_cast<void (__fastcall*)(void*, void*)>(mgrVtbl[0x148 / 8])(mgr, subHandle);
    u8* child = self + 0x2d0;
    void** childVtbl = *reinterpret_cast<void***>(child);
    reinterpret_cast<void (__fastcall*)(u8*, const char*, s32)>(childVtbl[0x10 / 8])(child, "all", 0);
}
