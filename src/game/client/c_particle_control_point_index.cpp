// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ControlPointEntry
{
    byte pad[0x40];
    void* data;
    int index;
    byte reserved[0x24];
};
static_assert(sizeof(ControlPointEntry) == 0x70, "Control point stride");

struct ControlPointNode
{
    u8 m_pad00[0x14C];
    s32 m_nCount;          // +0x14C
    ControlPointEntry* m_pItems; // +0x150
    u8 m_pad158[0x10];
    ControlPointNode* m_pNext;     // +0x168
    u8 m_pad170[0x30];
    ControlPointNode* m_pChildren; // +0x1A0
    u8 m_pad1A8[0x08];
    u16 m_nMaskFlag;       // +0x1B0
    u8 m_pad1B2[0x06];
    u64 m_uDirtyMask;      // +0x1B8
    u8 m_pad1C0[0x28];
    s32 m_nHighestPoint;         // +0x1E8
};

}

// @decomp va=0x140715db0 symbol=SetControlPointIndex_140715DB0 status=cleaned name=SetControlPointIndex subsys=client_entities
extern "C" DECOMP_NOINLINE void SetControlPointIndex_140715DB0(ControlPointNode* node, s32 idx, int val)
{
    if (idx < node->m_nCount)
    {
        s32 last = node->m_nCount - 1;
        s32 clamped;
        if ((idx < last ? idx : last) < 0)
            clamped = 0;
        else
        {
            clamped = last;
            if (idx < last)
                clamped = idx;
        }
        node->m_pItems[clamped].index = val;
        node->m_nHighestPoint = (node->m_nHighestPoint > idx) ? node->m_nHighestPoint : idx;
    }

    for (ControlPointNode* child = node->m_pChildren; child; child = child->m_pNext)
        SetControlPointIndex_140715DB0(child, idx, val);

    // The x64 shift wraps the control point index modulo 64.
    if (node->m_nMaskFlag != 0xFFFF)
        node->m_uDirtyMask |= __ll_lshift(1, idx);
}
