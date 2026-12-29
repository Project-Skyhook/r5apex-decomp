// AI hint scoring helper.

#include "tier0/platform.h"

struct AIHintList
{
    u8 pad00[0x0c];
    s32 m_nCount;  // +0x0c
    u8 pad10[0x28];
    u8* m_pItems;  // +0x38 (stride 0x14, s32 score at +0x00)
};

struct AIHintContext
{
    AIHintList* m_pList; // +0x00
    u8 pad08[0xa8];
    u32* m_pSkipBits;    // +0xb0
};

// Returns the index of the highest-scoring non-skipped AI hint entry (or -1 if none).
// @decomp va=0x140eeb420 symbol=AIHint_FindBestScore status=cleaned name=AIHint_FindBestScore subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 AIHint_FindBestScore(void* unused, AIHintContext* ctx)
{
    (void)unused;
    AIHintList* list = ctx->m_pList;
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
