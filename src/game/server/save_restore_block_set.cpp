#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct BlockEntry
{
    char m_name[0x20];
    u64 m_pad20;
};
static_assert(sizeof(BlockEntry) == 0x28, "BlockEntry size");

struct BlockSet
{
    u8 pad00[0x28];
    u8** m_ppHandlers;   // +0x28
    u8 pad30[0x10];
    s32 m_nCount;        // +0x40
    u8 pad44[0x0C];
    BlockEntry* m_pInfo; // +0x50
    u8 pad58[0x10];
    s32 m_nInfoCount;    // +0x68
};
}

extern "C" void InitBlocks_140C8F810(void* sub, s32 zero, s32 count);
extern "C" void CopyStr_1411BD6D0(char* dst, const char* src, size_t n);

// @decomp va=0x140c11880 size=167 status=cleaned symbol=CSaveRestoreBlockSet_vfunc_1 name=CSaveRestoreBlockSet::Save subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSaveRestoreBlockSet_vfunc_1(BlockSet* self, void* save)
{
    self = reinterpret_cast<BlockSet*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));

    self->m_nInfoCount = 0;
    InitBlocks_140C8F810(&self->m_pInfo, 0, self->m_nCount);
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        BlockEntry* e = &self->m_pInfo[i];
        u8* h = self->m_ppHandlers[i];
        using GetNameFn = const char* (__fastcall*)(u8*);
        const char* name = (*reinterpret_cast<GetNameFn**>(h))[0](h);
        CopyStr_1411BD6D0(e->m_name, name, 0x20);
        e->m_name[0x1F] = 0;
        u8* h2 = self->m_ppHandlers[i];
        using SaveFn = void (__fastcall*)(u8*, void*);
        (*reinterpret_cast<SaveFn**>(h2))[1](h2, save);
    }
}
