#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Handle { u16 path, name; };
struct Entry { const char* text; u64 reserved; };
struct Table
{
    byte pad[0x28];
    Entry* paths;
    byte pad30[0x48];
    Entry* names;
    byte pad80[0x20];
    volatile long lock;
};
static FORCEINLINE bool TryRead(volatile long* lock)
{
    long count = u16(*lock);
    return _InterlockedCompareExchange(lock, count + 1, count) == count;
}
extern "C" void ReadLock_1404631F0(volatile long*);
extern "C" void Copy_1411BD6D0(char*, const char*, size_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
}

// @decomp va=0x140480ae0 symbol=FileName_BuildPath status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool FileName_BuildPath(Table* table, char* out, ptrdiff_t size, const Handle* handle)
{
    volatile long* lock = &table->lock;
    if ((*lock & 0x10000) || !TryRead(lock))
        ReadLock_1404631F0(lock);
    const char* path = table->paths[handle->path].text;
    const char* name = table->names[handle->name].text;
    _InterlockedDecrement(&table->lock);
    if (!path || !name)
        return false;
    Copy_1411BD6D0(out, path, size);
    if (size > 0)
        out[size - 1] = 0;
    size_t prefix = strlen(out);
    size_t length = strlen(name);
    size_t total;
    _addcarry_u64(0, length, prefix, &total);
    if (total >= size_t(size))
        length = size - prefix - 1;
    if (length)
        Append_1411C1A80(out, name, length)[size - 1] = 0;
    return true;
}
