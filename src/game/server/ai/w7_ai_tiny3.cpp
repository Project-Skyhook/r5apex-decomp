// AI and navigation tiny integer helpers.

#include "tier0/platform.h"

struct CEntInfo_AT3
{
    void* m_pEntity;
    u32 m_Serial;
    u8 pad0c[0x24];
}; // 0x30

extern "C" CEntInfo_AT3 g_EntList_AT3[];

static FORCEINLINE void* Resolve_AT3(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo_AT3* info = &g_EntList_AT3[h & 0xffffu];
    return (info->m_Serial == (h >> 16)) ? info->m_pEntity : nullptr;
}

struct AILinkEntry_f29780
{
    s16 m_Src;
    s16 m_Dst;
};

struct AINode_f29780
{
    s32 m_Id;
    u8 pad04[0x5c];
    AILinkEntry_f29780** m_ppLinks; // +0x60
    u8 pad68[0x10];
    s32 m_nLinks;                   // +0x78
};

struct AIHintList_eeb420
{
    u8 pad00[0x0c];
    s32 m_nCount;  // +0x0c
    u8 pad10[0x28];
    u8* m_pItems;  // +0x38 (stride 0x14, s32 score at +0)
};

struct AIHintCtx_eeb420
{
    AIHintList_eeb420* m_pList; // +0x00
    u8 pad08[0xa8];
    u32* m_pSkipBits;           // +0xb0
};

// @decomp va=0x140eeb420 symbol=AIHint_FindBestScore_eeb420 status=matched subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 AIHint_FindBestScore_eeb420(void* unused, AIHintCtx_eeb420* ctx)
{
    (void)unused;
    AIHintList_eeb420* list = ctx->m_pList;
    s32 bestIdx = -1;
    s32 bestScore = -1;
    s32 count = list->m_nCount;
    for (s32 i = 0; i < count; ++i)
    {
        if (ctx->m_pSkipBits[i >> 5] & (1u << (i & 31)))
            continue;
        s32 score = *reinterpret_cast<s32*>(list->m_pItems + i * 0x14);
        if (score > bestScore)
        {
            bestScore = score;
            bestIdx = i;
        }
    }
    return bestIdx;
}

struct StrTableEntry_efc8c0
{
    s32 m_Id;
    u32 pad04;
    const char* m_pName;
};

extern "C" const StrTableEntry_efc8c0 g_AITable_efc8c0[16];
extern "C" const char g_AINone_efc8c0[];

struct PageTable_ec09f0
{
    u8 pad00[0x10];
    u8* m_pPages;    // +0x10 (stride 0x80, ptr at +0x58)
    u8 pad18[0x6c];
    s32 m_nRowBits;  // +0x84
    s32 m_nColBits;  // +0x88
};
