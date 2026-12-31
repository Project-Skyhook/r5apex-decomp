#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SQStackEntry
{
    u32 key0;   // +0x00
    u32 key1;   // +0x04
    u64 key2;   // +0x08
    s32 value;  // +0x10
    u32 pad14;  // +0x14
};
static_assert(sizeof(SQStackEntry) == 0x18, "SQStackEntry");

struct SQScopeTable
{
    SQStackEntry entries[0x100]; // +0x0000..+0x1800
    s32 count;                   // +0x1800
};

}

// @decomp va=0x141088240 symbol=SQScope_FindLocal status=cleaned name=SQScope::FindLocal subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQScope_FindLocal(const SQScopeTable* tbl, const SQStackEntry* key)
{
    s32 i = tbl->count - 1;
    if (i < 0)
        goto notFound;
    do
    {
        const SQStackEntry* e = &tbl->entries[i];
        if (e->key2 == key->key2 && e->key0 == key->key0 && e->key1 == key->key1)
        {
            u32 index;
            _addcarry_u32(0, 0, _mm_cvtsi128_si32(_mm_cvtsi32_si128(i)), &index);
            return tbl->entries[static_cast<s32>(index)].value;
        }
    } while (--i >= 0);
notFound:
    return -1;
}
