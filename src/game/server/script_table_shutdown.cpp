// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

#include "script_reference_slots.h"

using namespace ScriptRefs;

static DECOMP_NOINLINE void ClearScriptRefs_140C6FE00(void*, Slot* slots, int count)
{
    ClearSlots(slots, count);
}

struct SysIfaceVtbl
{
    void* pad[0x1c0 / 8];
    void (*SetMode1C0)(void*, s32, s32);
    void* pad2;
    void (*SetMode1D0)(void*, s32, s32);
};
struct SysIface { SysIfaceVtbl* vtbl; };

extern "C" ScriptRefs::Slot g_TableA_141725BC0[];
extern "C" ScriptRefs::Slot g_TableB_141729030[];
extern "C" SysIface* g_pSys_14D40B328;
extern "C" void VScript_ShutdownVM_140E51630();

// @decomp va=0x140e51a00 size=95 status=cleaned symbol=ShutdownScriptTables_140E51A00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ShutdownScriptTables_140E51A00(void* ctx)
{
    ClearScriptRefs_140C6FE00(ctx, g_TableA_141725BC0, 0x36);
    ClearScriptRefs_140C6FE00(ctx, g_TableB_141729030, 0x52);
    g_pSys_14D40B328->vtbl->SetMode1D0(g_pSys_14D40B328, 1, 0);
    g_pSys_14D40B328->vtbl->SetMode1C0(g_pSys_14D40B328, 1, 0);
    VScript_ShutdownVM_140E51630();
}
