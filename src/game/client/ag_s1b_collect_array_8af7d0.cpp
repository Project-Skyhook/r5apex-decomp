// Collects array entities matching collision bitmask filter.
#include "tier0/platform.h"

namespace CollectArray8AF7D0Impl
{
struct C_BaseEntity
{
    u8 m_pad00[0x58];
    u8 m_nFlags58;      // +0x58
    u8 m_pad59[0x98F];
    u64 m_nCollideBits; // +0x9E8
};

struct EntityArray
{
    C_BaseEntity** m_pData; // +0x00
    u8 m_pad08[0x10];
    s32 m_nSize;            // +0x18
};

extern "C" EntityArray g_EntityArray_14231EB30;
} // namespace CollectArray8AF7D0Impl

using namespace CollectArray8AF7D0Impl;

// @decomp va=0x1408af7d0 symbol=CollectArrayEntitiesByMask_1408AF7D0 status=cleaned name=sub_1408af7d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CollectArrayEntitiesByMask_1408AF7D0(
    C_BaseEntity** out, s32* outCount, s32 maxCount, u64 mask)
{
    s32 count = g_EntityArray_14231EB30.m_nSize;
    C_BaseEntity** data = (count > 0) ? g_EntityArray_14231EB30.m_pData : nullptr;
    s32 remain = maxCount - *outCount;
    s32 limit = (count < remain) ? count : remain;

    for (s32 i = 0; i < limit; ++i)
    {
        C_BaseEntity* ent = data[i];
        if ((ent->m_nFlags58 & 1) == 0 && (ent->m_nCollideBits & mask) != 0)
        {
            s32 n = *outCount;
            out[n] = ent;
            *outCount = n + 1;
        }
    }
}
