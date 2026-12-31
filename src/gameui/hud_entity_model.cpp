// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "game/shared/entity_handle.h"
#include "game/client/entity_root_parent.h"

namespace
{
union PlayerHandle
{
    u32 value;
    struct { u16 index, serial; };
};
struct ModelOptions
{
    byte pad[0x6c];
    int showLocal;
};
extern "C" PlayerHandle g_Player_14172E9CC;
extern "C" ModelOptions* g_Options_142337C58;
extern "C" byte* g_ModelInterface_14D415040;
extern "C" byte g_EntitySlots_141F33F50[];

static FORCEINLINE int LocalIndex()
{
    PlayerHandle handle = g_Player_14172E9CC;
    if (EntityHandles::IsAssigned(handle.value))
    {
        EntSlot& slot = g_entList_141f33f58[handle.value & 0xFFFF];
        _ReadWriteBarrier();
        if (slot.serial == g_Player_14172E9CC.serial && slot.ent)
            return *reinterpret_cast<int*>(slot.ent + 0x38);
    }
    return 0;
}
}

// @decomp va=0x1409a8250 symbol=Hud_UpdateEntityModel_1409A8250 status=cleaned name=Hud_UpdateEntityModel subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_UpdateEntityModel_1409A8250(int index)
{
    byte* ent = nullptr;
    int shifted = index + 1;
    if (shifted <= -2)
        ent = *reinterpret_cast<byte**>(g_EntitySlots_141F33F50 + s64(0x3ffe - shifted) * 32 + 8);
    else if (shifted >= 0)
        ent = *reinterpret_cast<byte**>(g_EntitySlots_141F33F50 + s64(index) * 32 + 0x28);
    if (!ent)
        return;
    using GetAnim = byte* (*)(byte*);
    byte* anim = (*reinterpret_cast<GetAnim**>(ent))[6](ent);
    if (!anim)
        return;
    if (shifted == LocalIndex() && !g_Options_142337C58->showLocal)
        return;
    using Update = void (*)(byte*, void*);
    (*reinterpret_cast<Update**>(g_ModelInterface_14D415040))[0xc20 / 8](
        g_ModelInterface_14D415040, *reinterpret_cast<void**>(anim + 0x2220));
}
