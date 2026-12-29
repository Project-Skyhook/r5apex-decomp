// HUD placement helper, progress bar fraction, and auto-text script binding helpers (hud_and_rui).
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace AgW5kHudExact
{
struct CPlacementHelper
{
    u8   pad00[0x520];
    bool flag520;
};

struct EntityList
{
    CPlacementHelper** entries;
    u8                 pad08[0x10];
    s32                count;
};

struct HudCfg
{
    u8  pad00[0x6c];
    s32 forceUpdate;
};

extern "C"
{
    extern u8         g_WarningStr_1413BB620;
    extern EntityList g_PlacementList;
    extern HudCfg*    g_pHudCfg;

    void DevWarning_8ddb70(const char* fmt, ...);
    void ClientSoundMiles_EntityDestroyed(CPlacementHelper* self);
    void HudUpdateProgress_14094B0B0(u8* self);
    void ScriptSetAutoTextVector_14097E200(const Value* obj, const char* a, s32 idx, const float* vec);
}

static FORCEINLINE s32 Finish(VM* vm, s32 count)
{
    auto* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
} // namespace AgW5kHudExact

using namespace AgW5kHudExact;

// @decomp va=0x140951100 size=50 symbol=CPlacementHelper_IsNotFlag520_140951100 status=cleaned name=C_InfoPlacementHelper__vfunc_209 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool CPlacementHelper_IsNotFlag520_140951100(CPlacementHelper* self)
{
    u8 v;
    if (!self)
    {
        DevWarning_8ddb70(reinterpret_cast<const char*>(&g_WarningStr_1413BB620));
        v = 0;
    }
    else
    {
        v = self->flag520;
    }
    return v == 0;
}

// @decomp va=0x140951790 size=107 symbol=CPlacementHelper_Destroy_140951790 status=cleaned name=C_InfoPlacementHelper__vfunc_122 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CPlacementHelper_Destroy_140951790(CPlacementHelper* self)
{
    ClientSoundMiles_EntityDestroyed(self);
    s32 idx = -1;
    for (s32 i = 0; i < g_PlacementList.count; ++i)
    {
        if (g_PlacementList.entries[i] == self)
        {
            idx = i;
            break;
        }
    }
    if (idx != -1 && g_PlacementList.count > 0)
    {
        s32 last = g_PlacementList.count - 1;
        if (idx != last)
            g_PlacementList.entries[idx] = g_PlacementList.entries[last];
        --g_PlacementList.count;
    }
}

// @decomp va=0x14094b340 size=96 symbol=HudProgress_SetFraction_14094B340 status=cleaned name=sub_14094b340 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudProgress_SetFraction_14094B340(u8* self, float frac)
{
    if (frac > *reinterpret_cast<float*>(self + 0x770) || g_pHudCfg->forceUpdate)
    {
        *reinterpret_cast<float*>(self + 0x770) = frac;
        s32 count = *reinterpret_cast<s32*>(self + 0x798);
        if (count != 0)
        {
            s32 idx = static_cast<s32>(static_cast<float>(count) * frac);
            s32 maxIdx = count - 1;
            *reinterpret_cast<s32*>(self + 0x7ac) = idx;
            if (idx < 0)
                idx = 0;
            else if (idx > maxIdx)
                idx = maxIdx;
            *reinterpret_cast<s32*>(self + 0x7ac) = idx;
        }
    }
    HudUpdateProgress_14094B0B0(self);
}

// @decomp va=0x1409bdb90 size=139 symbol=HudScript_SetAutoTextVector_1409BDB90 status=cleaned name=sub_1409bdb90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE s32 HudScript_SetAutoTextVector_1409BDB90(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value first = args[1];
    const Value& index = args[3];
    s32 val = index.type == 0x05000002u ? index.integer : static_cast<s32>(index.number);
    const float* vec = reinterpret_cast<const float*>(reinterpret_cast<const u8*>(&args[4]) + 4);
    const Value* p = &first;
    if (first.type == 0x01000001u)
        p = nullptr;
    ScriptSetAutoTextVector_14097E200(p, args[2].stringObject + 0x40, val, vec);
    return Finish(vm, 0);
}
