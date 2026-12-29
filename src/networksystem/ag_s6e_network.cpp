// Source Engine: Network string validation, slot validity, and hash table lookup helpers.
#include "tier0/platform.h"

struct NetArrayHeader
{
    u8 pad00[0x08];
    void* entries; // +0x08
    u8 pad10[0x10];
    s32 count;     // +0x20
};

struct NetSlotOwner
{
    u8 pad00[0x08];
    u8* fallback;        // +0x08
    NetArrayHeader* arr; // +0x10
};

struct NetHashBucket
{
    u16 base;     // +0x00
    u16 size;     // +0x02
    u8 mul;       // +0x04
    u8 add;       // +0x05
    u8 pad06[12]; // stride 0x12
};

struct NetHashEntry
{
    u8 b0;        // +0x00
    u8 b1;        // +0x01
    u8 pad02[4];
    u16 tag;      // +0x06
};

struct NetHashTable
{
    u8 pad00[0x30];
    NetHashBucket* buckets; // +0x30
    NetHashEntry* entries;  // +0x38
    u8 pad40[0x0e];
    u16 bucketCount;        // +0x4e
};

struct NetHashCtx
{
    NetHashTable** tablePtr; // +0x00
    u8 pad08[4];
    u16 bucketIdx;           // +0x0c
    u16 bucketIdxCheck;      // +0x0e
};

// @decomp va=0x14035df40 symbol=Net_IsNumericString status=cleaned name=sub_14035df40 subsys=network
extern "C" DECOMP_NOINLINE bool Net_IsNumericString(const char* str)
{
    char c = *str;
    if (!c)
        return false;
    const char* p = str;
    while (c)
    {
        if ((u8)(c - '0') > 9 && c != '.' && (p != str || (c != '+' && c != '-')))
            return false;
        c = *++p;
    }
    return true;
}

// @decomp va=0x14033db80 symbol=Net_IsSlotValid status=cleaned name=sub_14033db80 subsys=network
extern "C" DECOMP_NOINLINE bool Net_IsSlotValid(NetSlotOwner* self, s32 idx)
{
    if (idx < 0)
        return false;
    NetArrayHeader* arr = self->arr;
    if (!arr)
        return idx < *(s32*)(self->fallback + 0xc0);
    if (idx >= arr->count)
        return false;
    return *(void**)((u8*)arr->entries + (s64)idx * 24 + 8) != nullptr;
}

// @decomp va=0x140301960 symbol=Net_HashLookupEntry status=cleaned name=sub_140301960 subsys=network
extern "C" DECOMP_NOINLINE s32 Net_HashLookupEntry(NetHashCtx* ctx, const char* key, u8 seed, u8 tagByte)
{
    NetHashTable* tbl = *ctx->tablePtr;
    if (ctx->bucketIdxCheck >= tbl->bucketCount)
        return -1;
    NetHashBucket* b = &tbl->buckets[ctx->bucketIdx];
    if (!b->size)
        return -1;
    u32 h = seed;
    while (*key)
    {
        h = (b->mul * h + b->add + *key++) ^ (h >> 20);
    }
    u32 slot = (b->size - 1) & h;
    NetHashEntry* e = &tbl->entries[b->base + slot];
    if (e->tag != (u16)(h >> 4))
        return -1;
    if (e->b0 != tagByte || e->b1 != seed)
        return -1;
    return (s32)slot;
}
