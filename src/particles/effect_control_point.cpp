// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct ControlPointEntry
{
    byte pad[0x40];
    void* data;
    byte reserved[0x28];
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

// @decomp va=0x140715cf0 symbol=SetControlPointPointer_140715CF0 linkage=internal status=cleaned name=SetControlPointPointer subsys=particles
static DECOMP_NOINLINE void SetControlPointPointer_140715CF0(ControlPointNode* node, s32 idx, void* val)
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
        node->m_pItems[clamped].data = val;
        node->m_nHighestPoint = (node->m_nHighestPoint > idx) ? node->m_nHighestPoint : idx;
    }

    for (ControlPointNode* child = node->m_pChildren; child; child = child->m_pNext)
        SetControlPointPointer_140715CF0(child, idx, val);

    // Each of the 64 control points has a dirty bit.
    if (node->m_nMaskFlag != 0xFFFF)
        node->m_uDirtyMask |= (1LL << idx);
}

struct ParticleEffect : ControlPointNode
{
    byte pad[0x7B4 - sizeof(ControlPointNode)];
    int controlPoints[64];
};

struct Slot
{
    u32 handle;
    byte pad[28];
    ParticleEffect* effect;
};

struct ControlPoint { int reserved[2]; int value; };
extern "C" Slot g_ParticleSlots_1647CCFD0[];
}

// @decomp va=0x1407fb410 symbol=SetEffectControlPoint_1407FB410 status=cleaned name=SetEffectControlPoint subsys=animation
extern "C" DECOMP_NOINLINE void SetEffectControlPoint_1407FB410(u32 handle, int point, const ControlPoint* value)
{
    u32 index = handle & 0xFFFF;
    if (index >= 1200 || g_ParticleSlots_1647CCFD0[index].handle != handle)
        return;
    ParticleEffect* effect = g_ParticleSlots_1647CCFD0[index].effect;
    if (!effect)
        return;
    if (value)
    {
        SetControlPointPointer_140715CF0(effect, point, &effect->controlPoints[point]);
        effect->controlPoints[point] = value->value;
    }
    else
        SetControlPointPointer_140715CF0(effect, point, nullptr);
}
