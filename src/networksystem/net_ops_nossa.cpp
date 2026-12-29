// @decomp-flags /d2SSAOptimizer-
// Source Engine: Session lookup helpers compiled without the SSA optimizer.
#include "tier0/platform.h"

// =============================================================================
// 0x140333450 - Find active session matching (tag, id)
// =============================================================================
struct SessionSlot333
{
    u8  active;
    u8  pad01[2];
    u8  kind;
    u8  pad04[0x104];
    u64 id;
    u8  pad110[0xc8];
};

extern s32 g_SessionInit333;            // 0x141851260
extern s32 g_SessionMode333;            // 0x1418510e8
extern s64 g_SessionCount333;           // 0x14186039c
extern SessionSlot333 g_Sessions333[];  // 0x1418512f8
extern "C" u8 __fastcall FindKeywordIndex8(const char* name); // 0x14023b5a0

// @decomp va=0x140333450 symbol=Session_FindByNameAndId status=cleaned name=sub_140333450 subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall Session_FindByNameAndId(const char* name, u64 id)
{
    u8 kind = FindKeywordIndex8(name);
    if (!g_SessionInit333 || g_SessionMode333 != 1)
        return false;
    s64 n = g_SessionCount333;
    for (s32 i = 0; i < (s32)n; ++i)
    {
        if (g_Sessions333[i].active && g_Sessions333[i].id == id && kind == g_Sessions333[i].kind)
            return true;
    }
    return false;
}
