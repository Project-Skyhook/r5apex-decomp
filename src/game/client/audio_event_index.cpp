#include "tier0/wide_bits.h"
#include "tier0/platform.h"
#include <cassert>

struct AudioEventEntry_t
{
    u32 m_Next;     // 0x00
    u32 m_pad04;
    u64 m_Hash;     // 0x08 (low 12 bits used for bucket)
    u64 m_Id;       // 0x10
    u8 m_pad18[0x18];
};

struct AudioEventState_t
{
    u8 m_pad00;                    // 0x0000
    u8 m_bDoubleAlloc;             // 0x0001 (0x14D4DF231)
    u8 m_pad02[6];
    void* m_pDriver;               // 0x0008 (0x14D4DF238)
    u64 m_nBankCount;              // 0x0010 (0x14D4DF240)
    u8 m_pad18[0x10];
    u64 m_nEntryCount;             // 0x0028 (0x14D4DF258)
    u64 m_nEntryCapacity;          // 0x0030 (0x14D4DF260)
    void* m_Banks[0x300];          // 0x0038 (0x14D4DF268)
    u8 m_pad1838[0x80];
    u32 m_Buckets[4096];           // 0x18B8 (0x14D4E0AE8)
    AudioEventEntry_t* m_pEntries; // 0x58B8 (0x14D4E4AE8)
};

extern "C" void* CreateAllocator_140462930();
extern "C" bool ResolveEventHash_1409AF740(u64* outHash);
extern "C" void FinalizeEventIndex_1409AF9C0();
extern "C" void* FillMemory_14119FFD0(void* dst, int val, size_t size);

extern "C" {
__declspec(dllimport) u32 MilesBankGetSourceCount(void* bank);
__declspec(dllimport) u32 MilesBankGetSourceTemplateId(void* bank, u32 index, u64* id);
__declspec(dllimport) u32 MilesBankGetEventCount(void* bank);
__declspec(dllimport) u32 MilesBankGetEventTemplateId(void* bank, u32 index, u64* id);
__declspec(dllimport) u32 MilesEventGetDetails(void* driver, u64* id, u64* a, u32* b, u32* c, u32* d);
}

struct IMemAllocMini
{
    void** vtbl;
    void* Alloc(size_t size)
    {
        using FnAlloc = void* (*)(void*, size_t);
        return ((FnAlloc)vtbl[1])(this, size);
    }
    void Free(void* ptr)
    {
        using FnFree = void (*)(void*, void*);
        ((FnFree)vtbl[5])(this, ptr);
    }
};

extern "C" IMemAllocMini* g_MemAlloc_14D40B538;
extern "C" void* g_Global_14D415040;
extern "C" AudioEventState_t g_AudioEvents_14D4DF230;
extern "C" u8 g_Global_1655B9609;

static inline IMemAllocMini* GetMemAlloc()
{
    IMemAllocMini* alloc = g_MemAlloc_14D40B538;
    if (!alloc)
    {
        alloc = (IMemAllocMini*)CreateAllocator_140462930();
        g_MemAlloc_14D40B538 = alloc;
    }
    return alloc;
}

struct AudioAllocTag_t {};
inline void* operator new[](size_t size, AudioAllocTag_t) noexcept
{
    return GetMemAlloc()->Alloc(size);
}

static inline void Heartbeat()
{
    if (!g_Global_1655B9609)
    {
        using FnTick = void (*)(void*);
        void* eng = g_Global_14D415040;
        ((FnTick)(*(void***)eng)[0x9B0 / 8])(eng);
    }
}

// @decomp va=0x1409afb70 symbol=BuildAudioEventIndex_1409AFB70 status=cleaned name=BuildAudioEventIndex subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void BuildAudioEventIndex_1409AFB70()
{
    AudioEventEntry_t* old = g_AudioEvents_14D4DF230.m_pEntries;
    if (old)
    {
        GetMemAlloc()->Free(old);
        g_AudioEvents_14D4DF230.m_pEntries = nullptr;
    }

    FillMemory_14119FFD0(g_AudioEvents_14D4DF230.m_Buckets, 0, sizeof(g_AudioEvents_14D4DF230.m_Buckets));

    u64 count = 1;
    for (u64 i = 0; i != g_AudioEvents_14D4DF230.m_nBankCount; ++i)
    {
        void* bank = g_AudioEvents_14D4DF230.m_Banks[i];
        u32 srcCount = MilesBankGetSourceCount(bank);
        for (u32 j = 0; j != srcCount; ++j)
        {
            u64 tmpId;
            if (MilesBankGetSourceTemplateId(bank, j, &tmpId))
                ++count;
        }
        count += MilesBankGetEventCount(bank);
    }

    if (g_AudioEvents_14D4DF230.m_bDoubleAlloc)
        count += count;

    AudioEventEntry_t* entries = new (AudioAllocTag_t{}) AudioEventEntry_t[count];
    assert(entries);
    g_AudioEvents_14D4DF230.m_pEntries = entries;
    FillMemory_14119FFD0(entries, 0, count * sizeof(AudioEventEntry_t));

    g_AudioEvents_14D4DF230.m_nEntryCount = 1;
    g_AudioEvents_14D4DF230.m_nEntryCapacity = count;

    for (u64 i = 0; i != g_AudioEvents_14D4DF230.m_nBankCount; ++i)
    {
        void* bank = g_AudioEvents_14D4DF230.m_Banks[i];
        u32 srcCount = MilesBankGetSourceCount(bank);
        for (u32 j = 0; j != srcCount; ++j)
        {
            u64 id;
            if (MilesBankGetSourceTemplateId(bank, j, &id))
            {
                u64 a = 0;
                u32 c = 0, b = 0, d = 0;
                if (MilesEventGetDetails(g_AudioEvents_14D4DF230.m_pDriver, &id, &a, &b, &c, &d))
                {
                    g_AudioEvents_14D4DF230.m_pEntries[g_AudioEvents_14D4DF230.m_nEntryCount].m_Id = id;
                    ++g_AudioEvents_14D4DF230.m_nEntryCount;
                }
            }
        }

        u32 evtCount = MilesBankGetEventCount(bank);
        for (u32 j = 0; j != evtCount; ++j)
        {
            if ((j & 0x7F) == 0)
                Heartbeat();

            u64 id;
            MilesBankGetEventTemplateId(bank, j, &id);
            u64 a = 0;
            u32 c = 0, b = 0, d = 0;
            if (MilesEventGetDetails(g_AudioEvents_14D4DF230.m_pDriver, &id, &a, &b, &c, &d))
            {
                g_AudioEvents_14D4DF230.m_pEntries[g_AudioEvents_14D4DF230.m_nEntryCount].m_Id = id;
                ++g_AudioEvents_14D4DF230.m_nEntryCount;
            }
        }
    }

    for (u64 i = 1; i != g_AudioEvents_14D4DF230.m_nEntryCount; ++i)
    {
        if ((i & 0x7F) == 1)
            Heartbeat();

        bool ok = ResolveEventHash_1409AF740(&g_AudioEvents_14D4DF230.m_pEntries[i].m_Hash);
        g_AudioEvents_14D4DF230.m_pEntries[i].m_Next = ok ? 1u : 0u;
    }

    for (u64 i = 1, off = sizeof(AudioEventEntry_t); i != g_AudioEvents_14D4DF230.m_nEntryCount; ++i, off += sizeof(AudioEventEntry_t))
    {
        if ((i & 0x7F) == 1)
            Heartbeat();

        u8* base = reinterpret_cast<u8*>(g_AudioEvents_14D4DF230.m_pEntries);
        const u64 offset = WideOps::ThroughSimd(off);
        if (reinterpret_cast<AudioEventEntry_t*>(offset + base)->m_Next)
        {
            const u32 bucketIdx = static_cast<u32>(reinterpret_cast<AudioEventEntry_t*>(offset + base)->m_Hash) & 0xFFF;
            reinterpret_cast<AudioEventEntry_t*>(WideOps::ThroughSimd(off) + base)->m_Next = g_AudioEvents_14D4DF230.m_Buckets[bucketIdx];
            g_AudioEvents_14D4DF230.m_Buckets[bucketIdx] = (u32)i;
        }
    }
    FinalizeEventIndex_1409AF9C0();
}
