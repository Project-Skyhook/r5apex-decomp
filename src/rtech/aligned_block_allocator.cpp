#include "tier0/platform.h"

namespace
{
struct Allocator
{
    void* (*allocate)(Allocator*, size_t, size_t);
};
extern "C" Allocator g_Pool_14171C180;
extern "C" void* Clear_14119FFD0(void*, int, size_t);
struct MemBlockDesc
{
    void** m_ppOut;   // +0x00
    size_t m_nSize;   // +0x08
    size_t m_nAlign;  // +0x10
    size_t m_nFlags;  // +0x18
};
static_assert(sizeof(MemBlockDesc) == 0x20, "MemBlockDesc");
}

// @decomp va=0x14043bdd0 symbol=MemBlock_AllocAlignedMulti_14043BDD0 status=cleaned name=MemBlock_AllocAlignedMulti subsys=rendering
extern "C" DECOMP_NOINLINE void* MemBlock_AllocAlignedMulti_14043BDD0(MemBlockDesc* descs, size_t count)
{
    size_t off = 0;
    size_t total = 0;
    size_t maxAlign = 16;
    size_t orFlags = 0;
    size_t andFlags = ~static_cast<size_t>(0);
    for (size_t i = 0; i < count; ++i)
    {
        size_t align = descs[i].m_nAlign;
        if (maxAlign < align)
            maxAlign = align;
        total = ((total + align - 1) & ~(align - 1)) + descs[i].m_nSize;
        orFlags |= descs[i].m_nFlags;
        andFlags &= descs[i].m_nFlags;
    }
    u8* base = static_cast<u8*>(g_Pool_14171C180.allocate(&g_Pool_14171C180, total, maxAlign));
    if (base)
    {
        bool bulkFill;
        if ((andFlags & 0x100) && ((andFlags ^ orFlags) & 0x1ff) == 0)
        {
            bulkFill = true;
            Clear_14119FFD0(base, static_cast<u8>(andFlags), total);
        }
        else
            bulkFill = false;
        for (size_t i = 0; i < count; ++i)
        {
            size_t align = descs[i].m_nAlign;
            size_t size = descs[i].m_nSize;
            off = (off + align - 1) & ~(align - 1);
            u8* ptr = base + off;
            off += size;
            *descs[i].m_ppOut = ptr;
            if (!bulkFill && (descs[i].m_nFlags & 0x100))
                Clear_14119FFD0(ptr, static_cast<u8>(descs[i].m_nFlags), size);
        }
    }
    else
    {
        for (size_t i = 0; i < count; ++i)
            *descs[i].m_ppOut = nullptr;
    }
    return base;
}
