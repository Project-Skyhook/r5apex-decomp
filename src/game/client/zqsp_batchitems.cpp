#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Settings
{
    byte data[24];
    u32 flags;
    u32 extra;
};
struct Record { byte data[24]; };
struct Entry { byte data[16]; };
struct Batch
{
    byte pad[16];
    long recordCount;
    byte gap[12];
    long entryCount;
    void* context;
    Settings* settings;
    void* items[8192];
    Record records[8192];
    u16 recordStart[8192];
    u16 recordSize[8192];
    u32 modeStart, modeCount;
    u32 flagStart, flagCount;
    Entry entries[8192];
    u16 entryStart[8192];
    u16 entrySize[8192];
};
extern "C" void Collect_140735D40(void*, Settings*, void*, int, Record**, Record*, Entry**, Entry*);

template<class T>
static FORCEINLINE u32 Append(T* data, T* end, T* dest, long* total, u16& size)
{
    u32 start = 0;
    u32 n = static_cast<u32>(end - data);
    if (n)
    {
        start = _InterlockedExchangeAdd(total, n);
        if (start + n > 8192)
            n = 0;
        memcpy(dest + start, data, n * sizeof(T));
    }
    size = static_cast<u16>(n);
    return start;
}
}

// @decomp va=0x14075f820 symbol=BatchItems_14075F820 status=cleaned name=BatchItems subsys=client_entities
extern "C" DECOMP_NOINLINE void BatchItems_14075F820(Batch* batch, u64 index, u64 count)
{
    u32 i = static_cast<u32>(index);
    _ReadWriteBarrier();
    u32 begin = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u32>(index)));
    Settings settings;
    auto* source = reinterpret_cast<const float*>(batch->settings);
    auto* dest = reinterpret_cast<float*>(&settings);
    __m128 upper = _mm_loadu_ps(source + 4);
    __m128 lower = _mm_loadu_ps(source);
    _mm_storeu_ps(dest + 4, upper);
    _mm_storeu_ps(dest, lower);
    u32 flags = settings.flags;
    u32 special = flags | 0x1000;
    do
    {
        Record records[8192];
        Entry entries[8192];
        Record* record = records;
        Entry* entry = entries;
        int mode = i >= batch->modeStart && i < batch->modeStart + batch->modeCount ? 2 : 1;
        settings.flags = i >= batch->flagStart && i < batch->flagStart + batch->flagCount ? special : flags;
        Collect_140735D40(batch->items[i], &settings, batch->context, mode,
                          &record, records + 8192, &entry, entries + 8192);
        u32 start = Append(records, record, batch->records, &batch->recordCount, batch->recordSize[i]);
        batch->entryStart[i] = static_cast<u16>(Append(entries, entry, batch->entries, &batch->entryCount, batch->entrySize[i]));
        _WriteBarrier();
        batch->recordStart[i] = static_cast<u16>(start);
        ++i;
    } while (i - begin != count);
    batch->settings->flags = flags;
}
