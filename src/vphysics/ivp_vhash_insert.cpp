#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct IVP_VHash_Elem
{
    u32 hash_index;  // 0x00
    u32 pad04;
    void* elem;      // 0x08
};
static_assert(sizeof(IVP_VHash_Elem) == 0x10, "IVP_VHash_Elem size");

struct IVP_VHash
{
    u8 pad00[0x08];
    s32 size_mm;               // 0x08
    u32 nelems : 24;           // 0x0C
    u32 dont_free : 1;
    u32 unused : 7;
    IVP_VHash_Elem* elems;     // 0x10
};

extern "C" void IVP_VHash_rehash_w3k(IVP_VHash*, s32);
}

// @decomp va=0x14058a570 symbol=HashInsert_14058a570 status=cleaned name=IVP_VHash::add_elem subsys=physics
extern "C" DECOMP_NOINLINE void HashInsert_14058a570(IVP_VHash* self, void* elem, u32 hash_index)
{
    s32 size_mm = self->size_mm;
    void* cur = elem;
    s32 nelems = self->nelems;
    if (nelems * 2 > size_mm)
    {
        IVP_VHash_rehash_w3k(self, size_mm * 2 + 2);
        size_mm = self->size_mm;
    }
    s32 masked = static_cast<s32>(hash_index) & size_mm;
    ++self->nelems;
    s32 pos = masked;
    IVP_VHash_Elem* slot;
    while ((slot = &self->elems[pos])->elem != nullptr)
    {
        s32 existing = static_cast<s32>(slot->hash_index) & self->size_mm;
        if (masked < existing)
        {
            void* tmpElem = slot->elem;
            slot->elem = cur;
            cur = tmpElem;
            u32 tmpHash = slot->hash_index;
            slot->hash_index = hash_index;
            hash_index = tmpHash;
            masked = existing;
        }
        pos = (pos + 1) & self->size_mm;
    }
    self->elems[pos].elem = cur;
    self->elems[pos].hash_index = hash_index;
}
