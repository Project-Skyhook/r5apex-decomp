// VGUI container EnsureCapacity and element removal routines.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;
};

struct UtlMem2
{
    u8* data;
    s64 capacity;
    s64 growSize;
};

struct AssetRec28
{
    u8  pad_00[0x08];
    u8* data;
    s64 cap;
    s64 grow;
    s32 len;
    u32 pad24;
};
static_assert(sizeof(AssetRec28) == 0x28, "AssetRec28 size");

struct AssetList28
{
    AssetRec28* assets;
    s64         cap;
    s64         grow;
    s32         count;
};

extern "C"
{
    extern IMemAlloc* g_MemAlloc_14D40B538;
    IMemAlloc* CreateGlobalMemAlloc();
    void Error_140464C60(const char* fmt, ...);
}

static FORCEINLINE IMemAlloc* GetAlloc()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}

static FORCEINLINE void PurgeMem(u8*& data, s64& cap, s64 grow)
{
    if (grow >= 0)
    {
        u8* p = data;
        if (p)
        {
            IMemAlloc* a = g_MemAlloc_14D40B538;
            if (!a)
            {
                a = CreateGlobalMemAlloc();
                p = data;
                _ReadWriteBarrier();
                g_MemAlloc_14D40B538 = a;
            }
            a->Free(p);
            data = nullptr;
        }
        cap = 0;
    }
}
} // namespace

// @decomp va=0x1404e19e0 size=169 symbol=CUtlMemory2_EnsureCapacity_1404E19E0 status=cleaned name=sub_1404e19e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CUtlMemory2_EnsureCapacity_1404E19E0(UtlMem2* __restrict storage, s32 count)
{
    s64 n = static_cast<s64>(count);
    if (storage->capacity >= n)
        return;
    if (storage->growSize < 0)
        Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", n, storage->capacity);

    storage->capacity = n;
    if (storage->data)
    {
        storage->data = static_cast<u8*>(GetAlloc()->Realloc(storage->data, static_cast<size_t>(storage->capacity * 2)));
    }
    else
    {
        size_t bytes = static_cast<size_t>(storage->capacity * 2);
        storage->data = static_cast<u8*>(GetAlloc()->Alloc(bytes));
    }
}

// @decomp va=0x140489ee0 size=265 symbol=RemoveAsset28_140489EE0 status=cleaned name=sub_140489ee0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RemoveAsset28_140489EE0(AssetList28* self, s32 index)
{
    AssetRec28& asset = self->assets[index];
    asset.len = 0;
    PurgeMem(asset.data, asset.cap, asset.grow);
    PurgeMem(asset.data, asset.cap, asset.grow);

    s64 remaining = self->count - index - 1;
    if (remaining > 0)
        memmove(&self->assets[index], &self->assets[index + 1], remaining * sizeof(AssetRec28));
    --self->count;
}
