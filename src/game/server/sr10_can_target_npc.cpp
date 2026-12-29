#include "tier0/platform.h"

extern "C" bool sub_140BB6A40(s32 teamB, s32 teamA);
extern "C" u8 g_Global_165E4B850[];

// @decomp va=0x140fa4a20 symbol=Sub_140FA4A20 status=cleaned name=sub_140fa4a20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Sub_140FA4A20(u8* self, u8* other)
{
    if (!other)
        return false;
    if (!self)
        return false;
    if (other[0x499])
        return false;
    if ((*reinterpret_cast<u64*>(self + 0xAE8) & *reinterpret_cast<u64*>(other + 0xAE8)) == 0)
        return false;
    s32 teamA = *reinterpret_cast<s32*>(self + 0x594);
    if (teamA < 2)
        return false;
    s32 teamB = *reinterpret_cast<s32*>(other + 0x594);
    if (teamB < 2)
        return false;
    if (sub_140BB6A40(teamB, teamA))
        return false;

    typedef bool(__fastcall* IsNPCFn)(u8*);
    void** vtbl = *reinterpret_cast<void***>(other);
    if (reinterpret_cast<IsNPCFn>(vtbl[0x230 / sizeof(void*)])(other))
    {
        u8* npc = reinterpret_cast<IsNPCFn>((*reinterpret_cast<void***>(other))[0x230 / sizeof(void*)])(other) ? other : nullptr;
        s64 typeIdx = *reinterpret_cast<s32*>(npc + 0x5B40);
        u8* base = *reinterpret_cast<u8**>(g_Global_165E4B850);
        if (!base[typeIdx * 0x1E10 + 0x18E2])
            return false;
    }
    return true;
}
