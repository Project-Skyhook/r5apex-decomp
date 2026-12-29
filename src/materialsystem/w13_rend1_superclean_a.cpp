// @decomp-flags /GA
#include "tier0/platform.h"

namespace MgrSlotAlloc
{

struct MgrNode18
{
    u8 pad0[0x98];
    u16 m_nTag;
};

struct MgrNode210
{
    u8 pad0[0x208];
    u32 m_nRefCount;
};

struct MgrSlot28
{
    void* m_pNodeA;
    void* m_pNodeB;
    void* m_pAux10;
    void* m_pAux18;
    u32 m_bUsed;
    u16 m_nTag;
    u16 pad0;
};

struct MgrState
{
    u8 pad0[0x18];
    u8* m_pPoolA;
    u8 pad1[0x8];
    u8* m_pPoolB;
    MgrSlot28* m_pSlots;
    u8 pad2[0x10];
    u32 m_nActiveCount;
};

struct Aux50 { u8 pad[0x50]; };
struct Aux20 { u8 pad[0x20]; };

extern "C"
{
extern MgrState* g_pMgrState_14C1DF458;
extern Aux50 g_MgrAux10_1696B6EE0[];
extern Aux20 g_MgrAux18_1696C9EE0[];
void InitMgrAux_1403F1EB0(void* pAux, void* pNodeA);
}

} // namespace MgrSlotAlloc

using namespace MgrSlotAlloc;

// Allocates the first free slot in the 128-entry manager slot table, binding pool A/B nodes and initializing auxiliary state.
// @decomp va=0x1403f3640 symbol=AllocMgrSlot_1403F3640 status=cleaned name=AllocMgrSlot subsys=rendering
extern "C" DECOMP_NOINLINE u16 AllocMgrSlot_1403F3640(u16 idxA, u16 idxB)
{
    MgrState* pMgr = g_pMgrState_14C1DF458;
    MgrNode18* pA = (MgrNode18*)(pMgr->m_pPoolA + (u64)idxA * 0xa0);
    MgrNode210* pB = (MgrNode210*)(pMgr->m_pPoolB + (u64)idxB * 0x210);
    MgrSlot28* pSlots = pMgr->m_pSlots;
    for (u16 i = 0; i < 0x80; ++i)
    {
        if (!pSlots[i].m_bUsed)
        {
            pSlots[i].m_pNodeB = pB;
            pSlots[i].m_pNodeA = pA;
            pB->m_nRefCount++;
            pSlots[i].m_pAux10 = &g_MgrAux10_1696B6EE0[i];
            InitMgrAux_1403F1EB0(&g_MgrAux10_1696B6EE0[i], pA);
            pSlots[i].m_pAux18 = &g_MgrAux18_1696C9EE0[i];
            pSlots[i].m_nTag = pA->m_nTag;
            pSlots[i].m_bUsed = 1;
            pMgr->m_nActiveCount++;
            return i;
        }
    }
    return 0xffff;
}
