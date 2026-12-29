// @decomp-ltcg
// Source Engine filesystem: LZHAM uint8 and uint16 vector resize helpers.
#include "tier0/platform.h"

namespace
{
struct LzhamVec8
{
    u8* data;
    u32 size;
    u32 cap;
};
struct LzhamVec16
{
    u16* data;
    u32  size;
    u32  cap;
};
} // namespace

static volatile u64 g_lzhamSink_w4k2;

extern "C" {
void __fastcall ZeroMem_14119ffd0(void* dst, s32 val, size_t bytes);
}

static DECOMP_NOINLINE bool __fastcall sub_14037cd40(void* vec, u32 count, bool grow, u32 elemSize, void* /*unused*/, bool noThrow)
{
    u64 v = reinterpret_cast<u64>(vec);
    u64 t = (v ^ 0x9e3779b97f4a7c15ULL) + count;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(vec) + 0x0c) = static_cast<u32>(t);
    g_lzhamSink_w4k2 = t + static_cast<u64>(grow) + elemSize + static_cast<u64>(noThrow);
    return g_lzhamSink_w4k2 != 0;
}

// @decomp va=0x140368ae0 symbol=LzhamVec8_Resize status=cleaned name=sub_140368ae0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool LzhamVec8_Resize(LzhamVec8* self, u32 newSize)
{
    u32 oldSize = self->size;
    if (oldSize == newSize)
        return true;
    if (newSize >= oldSize)
    {
        if (newSize > self->cap)
        {
            if (!sub_14037cd40(self, newSize, newSize == oldSize + 1, 1, nullptr, true))
                return false;
        }
        ZeroMem_14119ffd0(self->data + self->size, 0, newSize - self->size);
    }
    self->size = newSize;
    return true;
}

// @decomp va=0x14037cb90 symbol=LzhamVec16_Resize status=cleaned name=sub_14037cb90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool LzhamVec16_Resize(LzhamVec16* self, u32 newSize)
{
    u32 oldSize = self->size;
    if (oldSize == newSize)
        return true;
    if (newSize >= oldSize)
    {
        if (newSize > self->cap)
        {
            if (!sub_14037cd40(self, newSize, newSize == oldSize + 1, 2, nullptr, true))
                return false;
        }
        ZeroMem_14119ffd0(self->data + self->size, 0, static_cast<size_t>(newSize - self->size) * 2);
    }
    self->size = newSize;
    return true;
}

extern "C" __declspec(dllexport) void __keep_ag_w4k_lzham(LzhamVec8* v, u32 c, bool grow, u32 elemSize, bool noThrow)
{
    sub_14037cd40(v, c, grow, elemSize, nullptr, noThrow);
}
