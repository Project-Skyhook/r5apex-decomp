// @decomp-flags /fp:fast
// Source Engine: Server 20x20 doubly-linked entity pair bucket sweep and unlink.
#include "tier0/platform.h"

namespace
{
struct PairNode
{
    uint8_t pad_0000[0x1f0];
    PairNode* m_pNext; // 0x1f0
    PairNode* m_pPrev; // 0x1f8
};
} // namespace

extern "C" PairNode* g_PairBuckets_14D4EDC10[20][20];
extern "C" int PairSweep_Callback_140F84AA0(void* ctx, PairNode* node, bool reverse);

// @decomp va=0x140f84ee0 symbol=Combat_SweepPairBuckets_140F84EE0 status=cleaned name=Combat_SweepPairBuckets subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Combat_SweepPairBuckets_140F84EE0(
    void* ctx,
    int bucketIndex,
    bool reverse)
{
    bool ok = true;
    for (int i = 0; i < 20; ++i)
    {
        int row = reverse ? i : bucketIndex;
        int col = reverse ? bucketIndex : i;
        PairNode** pHead = &g_PairBuckets_14D4EDC10[row][col];
        PairNode* cur = *pHead;
        while (cur)
        {
            int action = PairSweep_Callback_140F84AA0(ctx, cur, reverse);
            switch (action)
            {
            case 0:
                cur = cur->m_pNext;
                break;
            case 1:
                ok = false;
                cur = cur->m_pNext;
                break;
            case 2:
            {
                PairNode* next = cur->m_pNext;
                if (next || cur->m_pPrev || *pHead == cur)
                {
                    if (cur->m_pNext)
                        cur->m_pNext->m_pPrev = cur->m_pPrev;
                    if (cur->m_pPrev)
                        cur->m_pPrev->m_pNext = cur->m_pNext;
                    if (*pHead == cur)
                        *pHead = cur->m_pNext;
                    cur->m_pNext = nullptr;
                    cur->m_pPrev = nullptr;
                }
                cur = next;
                break;
            }
            default:
                break;
            }
        }
    }
    return ok;
}
