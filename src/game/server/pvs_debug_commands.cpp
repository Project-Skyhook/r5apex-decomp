#include "game/server/entity_handle_resolve.h"

namespace
{
struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime;
    u8 pad14[0x64];
    u8* pEdicts;
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    extern s32 g_PvsCount_165D2CE60;
    extern u32* g_pPvsHandles_165D2CE48;
    extern u8 g_Random_14241D000[];
    void FatalError_140464C60(const char* fmt, ...);
    s32 Atoi_1411ADD80(const char* s);
    void ClearFlag_140D649B0(void* ent);
    void Ent_AddFlagsC8_140B59DB0(void* ent, s32 flag);
}

static inline void MarkEdictChanged(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        u8* flags = gpGlobals_14D4EC368->pEdicts;
        _InterlockedOr16(reinterpret_cast<volatile short*>(flags + static_cast<s64>(edict) * 2 + 0x40), 0x200);
    }
}
}

// @decomp va=0x140e1bd00 size=359 symbol=CC_TestRandomizeInPVS_140E1BD00 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void CC_TestRandomizeInPVS_140E1BD00(u8* args)
{
    if (*reinterpret_cast<s32*>(args + 4) < 2)
        FatalError_140464C60("Test_RandomizeInPVS <percentage chance to change>");
    const char* s = "";
    if (*reinterpret_cast<s32*>(args + 4) > 1)
        s = *reinterpret_cast<const char**>(args + 0x418);
    s32 pct = Atoi_1411ADD80(s);
    for (s32 i = 0; i < g_PvsCount_165D2CE60; ++i)
    {
        u8* ent = ServerHandles::ResolveHandle(g_pPvsHandles_165D2CE48[i]);
        if (!ent)
            continue;
        s32 r = (*reinterpret_cast<s32 (**)(void*, s32, s32)>(*reinterpret_cast<u8**>(g_Random_14241D000) + 0x18))(
            g_Random_14241D000, 0, 100);
        if (r >= pct)
            continue;
        if (u8(*reinterpret_cast<u32*>(ent + 0xc8) >> 5) & 1)
        {
            u32 f = *reinterpret_cast<u32*>(ent + 0xc8);
            if (f & 0x20)
            {
                u32 nf = f & ~0x20u;
                if (f != nf)
                {
                    MarkEdictChanged(ent);
                    *reinterpret_cast<u32*>(ent + 0xc8) = nf;
                }
            }
            s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
            _InterlockedAnd16(reinterpret_cast<volatile short*>(gpGlobals_14D4EC368->pEdicts + static_cast<s64>(edict) * 2 + 0x40), -0x41);
            ClearFlag_140D649B0(ent);
        }
        else
        {
            Ent_AddFlagsC8_140B59DB0(ent, 0x20);
        }
    }
}
