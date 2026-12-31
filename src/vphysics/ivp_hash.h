#pragma once
#include "tier0/platform.h"

namespace IvpVHashImpl
{
    struct IVP_VHash_Store_Elem
    {
        u32 hash_index;
        u32 _pad;
        void* elem;
    };

    struct IVP_VHash
    {
        s32 buffersize_minus_one;   // +0x08
        u32 nelems;                 // +0x0C (low 24 bits = nelems, high 8 bits = dont_free)
        IVP_VHash_Store_Elem* elems;// +0x10

        virtual ~IVP_VHash();
        IVP_VHash(s32 size);
    };
    static_assert(sizeof(IVP_VHash) == 0x18, "Hash bucket table size");
}

namespace PhysIvpQHullImpl
{
    struct HashStore18
    {
        s32 capacity; // +0x00
        s32 mask;     // +0x04
        s32 count;    // +0x08
        s32 pad0C;
        void** table; // +0x10
        void* extra;  // +0x18
    };
    static_assert(sizeof(HashStore18) == 0x20, "Hash lookup storage size");
    extern "C" HashStore18* IVP_HashStore_Init(HashStore18* self, s32 size);
}
