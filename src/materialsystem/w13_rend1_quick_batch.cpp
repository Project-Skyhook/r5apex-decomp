// @decomp-flags /GA
#include "tier0/platform.h"

namespace BufferLock
{

struct ID3D11Resource;

struct D3D11_MAPPED_SUBRESOURCE
{
    void* pData;
    u32 RowPitch;
    u32 DepthPitch;
};

struct ID3D11DeviceContextVtbl
{
    void* pad[14];
    s32 (__fastcall* Map)(void* self, ID3D11Resource* pResource, u32 Subresource, s32 MapType, u32 MapFlags, D3D11_MAPPED_SUBRESOURCE* pMappedResource);
};

struct ID3D11DeviceContext
{
    ID3D11DeviceContextVtbl* vtbl;
};

extern "C"
{
extern ID3D11DeviceContext* g_pImmediateContext_14D3F7F10;
extern u32 g_nVbLockNullCount_1696A9FE8;
extern u32 g_nVbLockFailCount_1696A9FF0;
extern u32 g_nIbLockNullCount_1696A9FEC;
extern u32 g_nIbLockFailCount_1696A9FE4;
}

} // namespace BufferLock

using namespace BufferLock;

// Maps a D3D11 vertex buffer (DISCARD when offset==0 && bNoOverwrite, else NO_OVERWRITE) and returns the offset byte pointer.
// @decomp va=0x140407de0 symbol=LockVertexBuffer_140407DE0 status=cleaned name=LockVertexBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void* LockVertexBuffer_140407DE0(ID3D11Resource* pRes, u32 offset, u8 bNoOverwrite)
{
    s32 mapType = (offset == 0 && bNoOverwrite) ? 4 : 5;
    D3D11_MAPPED_SUBRESOURCE mapped;
    if (g_pImmediateContext_14D3F7F10->vtbl->Map(g_pImmediateContext_14D3F7F10, pRes, 0, mapType, 0, &mapped) >= 0)
    {
        if (mapped.pData)
            return (u8*)mapped.pData + offset;
        if (g_nVbLockNullCount_1696A9FE8 < 60)
            g_nVbLockNullCount_1696A9FE8++;
        return nullptr;
    }
    if (g_nVbLockFailCount_1696A9FF0 < 60)
        g_nVbLockFailCount_1696A9FF0++;
    return nullptr;
}

// Maps a D3D11 index buffer (DISCARD when offset==0 && bNoOverwrite, else NO_OVERWRITE) and returns the offset u16 pointer.
// @decomp va=0x140407e70 symbol=LockIndexBuffer_140407E70 status=cleaned name=LockIndexBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void* LockIndexBuffer_140407E70(ID3D11Resource* pRes, u32 offset, u8 bNoOverwrite)
{
    s32 mapType = (offset == 0 && bNoOverwrite) ? 4 : 5;
    D3D11_MAPPED_SUBRESOURCE mapped;
    if (g_pImmediateContext_14D3F7F10->vtbl->Map(g_pImmediateContext_14D3F7F10, pRes, 0, mapType, 0, &mapped) >= 0)
    {
        if (mapped.pData)
            return (u16*)mapped.pData + offset;
        if (g_nIbLockNullCount_1696A9FEC < 60)
            g_nIbLockNullCount_1696A9FEC++;
        return nullptr;
    }
    if (g_nIbLockFailCount_1696A9FE4 < 60)
        g_nIbLockFailCount_1696A9FE4++;
    return nullptr;
}
