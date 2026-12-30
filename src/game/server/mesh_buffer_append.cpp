#include "tier0/platform.h"

namespace
{
struct CMeshBuffers
{
    u8 pad00[0x34];
    u32 m_nPrimCount;    // +0x34
    u32 m_nIdxCount;     // +0x38
    u8 pad3C[0x08];
    s32 m_nExtraCount;   // +0x44
    u8 pad48[0x1c038];
    u16* m_pPrimTypes;   // +0x1c080
    u32* m_pIndices;     // +0x1c088
    u8* m_pExtraData;    // +0x1c090
    u16* m_pExtraIdx;    // +0x1c098
};
}

extern "C" void* MemCpy_14119E100(void*, const void*, size_t);

// @decomp va=0x140d541f0 size=169 symbol=MeshBuffers_Append_140D541F0 status=cleaned name=sub_140d541f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void MeshBuffers_Append_140D541F0(CMeshBuffers* self, u16 primType, const void* indices, s32 count, const void* extra)
{
    u32 primIdx = self->m_nPrimCount;
    u32 idxBase = self->m_nIdxCount;
    self->m_pPrimTypes[primIdx] = primType;
    u64 byteSize = static_cast<s64>(count * 4);
    MemCpy_14119E100(&self->m_pIndices[idxBase], indices, byteSize);
    self->m_nIdxCount += count;

    u16* extraIdx = &self->m_pExtraIdx[primIdx];
    if (extra)
    {
        u16 base = static_cast<u16>(self->m_nExtraCount);
        *extraIdx = base;
        MemCpy_14119E100(self->m_pExtraData + (static_cast<u64>(base) << 4), extra, byteSize);
        self->m_nExtraCount += count;
    }
    else
    {
        *extraIdx = 0xffffu;
    }
    self->m_nPrimCount++;
}
