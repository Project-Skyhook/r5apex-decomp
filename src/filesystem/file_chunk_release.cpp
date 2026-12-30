#include <intrin.h>
#include "tier0/memalloc.h"

namespace
{
struct SubChunk
{
    u8    pad_00[0xa8];
    void* pA8; // +0xa8
    u8    pad_b0[0x08];
    void* pB8; // +0xb8
};

struct AlignedPtr
{
    void* ptr;
    u64   pad;
    ~AlignedPtr()
    {
        void* data = ptr;
        if (data && (reinterpret_cast<uintptr_t>(data) & 0xf) == 0)
            MemAlloc_Get()->FreeImpl(data);
    }
};

struct FileChunk
{
    AlignedPtr p00;
    AlignedPtr p10;
    AlignedPtr p20;
    AlignedPtr p30;
    SubChunk* p40;
};

extern "C" void FreeChunkData_14037BC50(void*);
}

// @decomp va=0x14037bf20 symbol=DestroyFileChunk_14037BF20 status=cleaned name=sub_14037bf20 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyFileChunk_14037BF20(FileChunk* self)
{
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(self), &address);
    self = reinterpret_cast<FileChunk*>(address);
    SubChunk* p40 = self->p40;
    if (p40)
    {
        if (p40->pA8)
            FreeChunkData_14037BC50(p40->pA8);
        if (p40->pB8)
            FreeChunkData_14037BC50(p40->pB8);
        if ((reinterpret_cast<uintptr_t>(p40) & 0xf) == 0)
            MemAlloc_Get()->FreeImpl(p40);
    }
    self->~FileChunk();
}
