// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct QuadNodeRef
{
    u16 level;
    u16 index;
};

struct QuadTree
{
    u8 pad_00[0x8];
    u32 m_maxLevel;
    u32 m_baseSize;
    u8 pad_10[0x8];
    u32 m_stride;
    u32 m_divisor;
    u8 pad_20[0x8];
    u8 m_states[1];
};

}

// @decomp va=0x140745500 symbol=QuadTree_AllocNode_140745500 status=cleaned name=QuadTree::AllocateNode subsys=client_entities
extern "C" DECOMP_NOINLINE bool QuadTree_AllocNode_140745500(QuadTree* self, u16 level, QuadNodeRef* out)
{
    u32 count = 1u << (level * 2);
    u32 offset = ((count - 1) / 3) * self->m_stride;
    u32 len = count * self->m_stride;
    u8* begin = self->m_states + offset;
    u8* end = begin + len;
    for (u8* p = begin; p < end; ++p)
    {
        if (*p == 1)
        {
            *p = 2;
            out->level = level;
            out->index = (u16)(p - self->m_states);
            return true;
        }
    }

    if (level != 0)
    {
        u16 parentLevel = (u16)(level - 1);
        if (parentLevel <= self->m_maxLevel)
        {
            QuadNodeRef parent;
            if (QuadTree_AllocNode_140745500(self, parentLevel, &parent))
            {
                u32 childIdxInput = (u16)(parent.index * 4 + self->m_stride);
                unsigned childIdxBits;
                _addcarry_u32(0, static_cast<unsigned>(childIdxInput), 0, &childIdxBits);
                u32 childIdx = static_cast<u32>(childIdxBits);
                out->level = level;
                out->index = (u16)childIdx;
                *reinterpret_cast<u32*>(&self->m_states[childIdx]) = 0x01010102u;
                return true;
            }
        }
    }

    return false;
}
