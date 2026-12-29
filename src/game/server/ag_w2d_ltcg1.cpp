// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
// Wave 2D server_and_world (< 400 B) LTCG exact matches with dead-parameter callee elimination.

#include "tier0/platform.h"

namespace AgW2DLtcg1
{

extern "C"
{
    void Warning_1408DDB70(const char* fmt, ...);
}

static DECOMP_NOINLINE void RemoveAttackableByAI_Internal_140CA3460(void* /*unused*/, u8* ent)
{
    volatile u8* p = ent;
    *p = 0;
}

extern "C" __declspec(dllexport) void _keep_RemoveAttackableByAI_140CA3460(void* a, u8* b)
{
    RemoveAttackableByAI_Internal_140CA3460(a, b);
}

// @decomp va=0x140d048a0 size=91 status=cleaned symbol=RemoveAttackableByAI_140D048A0
extern "C" DECOMP_NOINLINE void RemoveAttackableByAI_140D048A0(u8* ent)
{
    using BoolFn = bool (__fastcall*)(u8*);
    if ((*reinterpret_cast<BoolFn**>(ent))[0x2E8 / 8](ent) ||
        (*reinterpret_cast<BoolFn**>(ent))[0x230 / 8](ent))
    {
        Warning_1408DDB70("Don't call RemoveAttackableByAI() with a player or npc.");
        return;
    }
    if ((*reinterpret_cast<BoolFn**>(ent))[0x368 / 8](ent))
        ent[0x23E5] = 0;
    RemoveAttackableByAI_Internal_140CA3460(nullptr, ent);
}

} // namespace AgW2DLtcg1