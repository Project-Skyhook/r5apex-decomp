#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct MemoryOwner
{
    void* reserved;
    void (*Free)(MemoryOwner*, void*);
};
struct Streams
{
    void* buffer;
    int handles[4];
    unsigned count;
    byte reserved[4];
};
struct PakSlot
{
    unsigned reserved;
    unsigned active;
    unsigned reserved1;
    unsigned job;
    byte reserved2[8];
    void* directory;
    MemoryOwner* owner;
    void* records;
    void* auxiliary[4];
    void* buffer;
    byte reserved3[8];
    byte reserved4[8];
    Streams streams[2];
    byte reserved5[8];
    void* completion;
};
struct PakGlobals
{
    byte reserved[0xb01040];
    PakSlot slots[512];
};
static_assert(sizeof(PakSlot) == 0xb8, "Pak slot stride");
struct Job
{
    byte reserved[64];
};
}

extern "C" PakGlobals g_PakGlobals_16723FB30;
extern "C" unsigned g_PakFreeCount_167D40B50;
extern "C" unsigned g_PakFreeHead_167D40B54;
extern "C" unsigned g_PakIdStride_167D40B58;
extern "C" unsigned g_PakIdLimit_167D40B5C;
extern "C" byte* g_PakIdEntries_167D40B60;
extern "C" unsigned g_PakIdsIssued_167D40B68;
extern "C" byte g_AuxiliaryOwner_14171C180[];
extern "C" void (*FreeAuxiliary_14171C188)(void*, void*);
extern "C" __declspec(dllimport) int FreeLibrary(void*);
extern "C" void ReleaseFile_140439400(int);
extern "C" Job g_Jobs_167EE3E00[];
extern "C" void RefNode_Release(unsigned, Job*);

namespace
{
FORCEINLINE void ReleasePakId(unsigned id)
{
    unsigned limit = g_PakIdLimit_167D40B5C;
    unsigned long bit;
    unsigned bits = _BitScanReverse(&bit, limit - 1) ? bit + 1 : 0;
    unsigned generation = 1u << (bits + 1);
    unsigned stride = g_PakIdStride_167D40B58;
    unsigned mask = generation - 1;
    unsigned highMask = mask;
    unsigned index = id & mask;
    highMask = ~highMask;
    unsigned recycle = id & highMask;
    unsigned offset = stride * index;
    recycle += generation;
    byte* entries = g_PakIdEntries_167D40B60;
    recycle += limit;
    *reinterpret_cast<unsigned*>(entries + offset) = recycle;

    unsigned* slot;
    if (g_PakFreeCount_167D40B50 == limit)
        slot = &g_PakFreeCount_167D40B50;
    else
    {
        unsigned offset = g_PakFreeHead_167D40B54 * g_PakIdStride_167D40B58;
        slot = reinterpret_cast<unsigned*>(offset + g_PakIdEntries_167D40B60);
    }

    highMask &= *slot;
    _ReadWriteBarrier();
    u32 generationBits;
    _addcarry_u32(0, 0, highMask, &generationBits);
    *slot = generationBits | index;

    --g_PakIdsIssued_167D40B68;
    g_PakFreeHead_167D40B54 = index;
}
}

// @decomp va=0x140440780 symbol=Pak_FreeMemory_140440780 status=cleaned name=Pak_FreePakMemory subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Pak_FreeMemory_140440780(unsigned id)
{
    PakSlot* slot = &g_PakGlobals_16723FB30.slots[id & 0x1ff];
    if (slot->completion)
    {
        FreeLibrary(slot->completion);
        slot->completion = nullptr;
    }
    void* buffer = slot->buffer;
    MemoryOwner* owner = slot->owner;
    if (buffer)
        owner->Free(owner, buffer);
    void** auxiliary = slot->auxiliary;
    slot->buffer = nullptr;
    size_t auxiliaryCount = 4;
    do
    {
        if (*auxiliary)
            FreeAuxiliary_14171C188(g_AuxiliaryOwner_14171C180, *auxiliary);
        ++auxiliary;
    } while (--auxiliaryCount);

    void* directory = slot->directory;
    owner = slot->owner;
    if (directory)
        owner->Free(owner, directory);
    uintptr_t count = reinterpret_cast<uintptr_t>(&slot->streams[0].count);
    slot->directory = nullptr;
    size_t streamCount = 2;
    do
    {
        void*& streamBuffer = *reinterpret_cast<void**>(count - offsetof(Streams, count));
        if (streamBuffer)
        {
            owner = slot->owner;
            owner->Free(owner, streamBuffer);
            streamBuffer = nullptr;
        }
        unsigned& files = *reinterpret_cast<unsigned*>(count);
        int* handles = reinterpret_cast<int*>(count - offsetof(Streams, count) + offsetof(Streams, handles));
        for (size_t i = 0; i < files; ++i)
        {
            if (handles[i] != -1)
            {
                ReleaseFile_140439400(handles[i]);
                handles[i] = -1;
            }
        }
        count += sizeof(Streams);
    } while (--streamCount);

    void* records = slot->records;
    unsigned job = slot->job;
    owner = slot->owner;
    if (records)
        owner->Free(owner, records);
    slot->records = nullptr;
    slot->active = 0;
    _ReadWriteBarrier();
    ReleasePakId(id);
    if (job)
        RefNode_Release(job, &g_Jobs_167EE3E00[job & 0xfff]);
}
