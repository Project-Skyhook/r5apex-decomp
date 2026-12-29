// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <windows.h>
#include <new>
#include <stddef.h>

// --- Merged from ec3_allocator_init_large.cpp ---
namespace src_u0 {
// Source Engine tier0: ConstructAllocator implementation.
#define WIN32_LEAN_AND_MEAN

namespace
{
struct Page
{
    void* first;
    void* next;
    volatile LONG index;
    byte reserved[44];
};

struct PageTable
{
    byte header[0x50];

    Page* Pages()
    {
        return reinterpret_cast<Page*>(this + 1);
    }
};

extern "C"
{
    void Error_140464C60(const char*, ...);
    PageTable* FixedPages_14045F0E0();
    PageTable* FallbackPages_14045F1B0();
    void SetupFixed_14045FCB0(void*, int, int, int, int*);
    void SetupFallback_14045F6B0(void*, int, int, int, int*);
    extern void* g_MemoryMethods_14136A7D0[];
    size_t DefaultHandler_1401E3990(size_t);
}

struct PoolLock
{
    CRITICAL_SECTION lock;

    FORCEINLINE PoolLock()
    {
        InitializeCriticalSectionAndSpinCount(&lock, 4000);
    }
};

template<int Count, PageTable* (*GetPages)()>
struct BlockPool
{
    bool initialized;

    struct FreeList
    {
        SLIST_HEADER freeList;
        void* current;
        unsigned size, committed;

        FORCEINLINE FreeList()
        {
            if (reinterpret_cast<size_t>(&freeList) & 15)
            {
                Error_140464C60("CTSListBase: Misaligned list\n");
                __debugbreak();
            }
            InitializeSListHead(&freeList);
            current = nullptr;
        }
    } list;

    void* end;
    PoolLock lock;

    FORCEINLINE BlockPool()
    {
        if (!initialized)
        {
            initialized = true;
            end = nullptr;
            list.size = list.committed = 0;
            PageTable* table = GetPages();
            for (int i = 0; i < Count; ++i)
            {
                Page& page = table->Pages()[i];
                page.first = nullptr;
                InterlockedExchange(&page.index, -1);
                (void)page.index;
                page.next = nullptr;
            }
        }
    }
};

template<int Count, PageTable* (*GetPages)(), void (*Setup)(void*, int, int, int, int*)>
struct SmallBlockHeap
{
    byte lookup[1024];
    BlockPool<Count, GetPages> pools[34];
    PageTable* pages;

    FORCEINLINE SmallBlockHeap()
    {
        pages = GetPages();
        int index = 0;
        Setup(this, 1, 256, 16, &index);
        Setup(this, 257, 512, 32, &index);
        Setup(this, 513, 768, 64, &index);
        Setup(this, 769, 1024, 128, &index);
        Setup(this, 1025, 2048, 256, &index);
    }
};

static_assert(sizeof(BlockPool<512, FallbackPages_14045F1B0>) == 0x60, "Block pool stride");

struct MemoryAllocator
{
    void** methods;
    SmallBlockHeap<15360, FixedPages_14045F0E0, SetupFixed_14045FCB0> fixed;
    SmallBlockHeap<512, FallbackPages_14045F1B0, SetupFallback_14045F6B0> fallback;
    size_t (*handler)(size_t);
    size_t failedSize;
    CRITICAL_SECTION lock;
    bool reporting;
};
}

// @decomp va=0x140461980 symbol=ConstructAllocator status=cleaned name=ConstructAllocator subsys=engine_core
extern "C" DECOMP_NOINLINE MemoryAllocator* ConstructAllocator(MemoryAllocator* allocator)
{
    allocator->methods = g_MemoryMethods_14136A7D0;
    new (&allocator->fixed) decltype(allocator->fixed);
    new (&allocator->fallback) decltype(allocator->fallback);
    allocator->handler = DefaultHandler_1401E3990;
    allocator->failedSize = 0;
    InitializeCriticalSectionAndSpinCount(&allocator->lock, 4000);
    allocator->reporting = false;
    return allocator;
}
} // namespace src_u0

// --- Merged from ec3_free_debug_large.cpp ---
namespace src_u1 {
// Source Engine tier0: CStdMemAlloc::vfunc_4 (CStdMemAlloc_FreeDebug) implementation.

namespace
{
struct SBHPoolHeader_t;

struct SBHPoolEntry_t
{
    SBHPoolHeader_t* m_pPool;
    u8               m_pad08[0x38];
};

struct SBHHeap1_t
{
    u8             m_pad00[0x50];
    SBHPoolEntry_t m_Entries[0x3BFF];
    u8             m_padF0010[0x38];
    u8*            m_pBase; // +0xF0048
};

struct SBHHeap2_t
{
    u8             m_pad00[0x50];
    SBHPoolEntry_t m_Entries[0x1FF];
    u8             m_pad8010[0x38];
    u8*            m_pBase; // +0x8048
};

struct CStdMemAlloc
{
    void**      m_vtable;            // +0x0000
    u64         m_pad08;             // +0x0008
    u8          m_Heap1[0x10C0];     // +0x0010
    SBHHeap1_t* m_pHeap1Info;        // +0x10D0
    u64         m_pad10D8;           // +0x10D8
    u8          m_Heap2[0x10C0];     // +0x10E0
    SBHHeap2_t* m_pHeap2Info;        // +0x21A0
    u8          m_pad21A8[0x18];     // +0x21A8
    u8          m_CompactLock[0x28]; // +0x21C0
    bool        m_bInCompact;        // +0x21E8
};

}
extern "C" void SBH1_Free(void*, void*);
extern "C" void SBH2_Free(void*, void*);
extern "C" void CRT_Free(void*);

// @decomp va=0x1404620e0 symbol=CStdMemAlloc_FreeDebug status=cleaned name=CStdMemAlloc::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStdMemAlloc_FreeDebug(CStdMemAlloc* self, u8* pMem, const char*, int)
{
    if (!pMem)
        return;

    SBHHeap1_t* pH1 = self->m_pHeap1Info;
    u8* pBase1 = pH1->m_pBase;
    if (pMem >= pBase1 && (s64)(pMem - pBase1) < 0xF000000)
    {
        u64 idx = (u64)(pMem - pBase1) >> 14;
        if (idx < 0x3C00)
        {
            SBHPoolHeader_t* pPool = pH1->m_Entries[idx].m_pPool;
            if (pPool)
                SBH1_Free(pPool, pMem);
        }
        return;
    }

    SBHHeap2_t* pH2 = self->m_pHeap2Info;
    u8* pBase2 = pH2->m_pBase;
    if (pMem >= pBase2 && (s64)(pMem - pBase2) < 0x2000000)
    {
        u64 idx = (u64)(pMem - pBase2) >> 16;
        if (idx < 0x200)
        {
            SBHPoolHeader_t* pPool = pH2->m_Entries[idx].m_pPool;
            if (pPool)
                SBH2_Free(pPool, pMem);
        }
        return;
    }

    CRT_Free(pMem);
}
} // namespace src_u1

// --- Merged from ec3_glpi_cores_large.cpp ---
namespace src_u2 {
// Source Engine tier0: GlpiImpl::vfunc_3 (Glpi_CountCores) implementation.
#define WIN32_LEAN_AND_MEAN

namespace
{
struct GlpiImpl
{
    void** vtable;
    SYSTEM_LOGICAL_PROCESSOR_INFORMATION* records;
    DWORD count;
};
}

// @decomp va=0x140463d80 symbol=Glpi_CountCores status=cleaned name=GlpiImpl::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE unsigned Glpi_CountCores(const GlpiImpl* self)
{
    unsigned cores = 0;
    for (DWORD i = 0; i < self->count; ++i)
    {
        if (self->records[i].Relationship == RelationProcessorCore)
            ++cores;
    }
    return cores;
}
} // namespace src_u2

// --- Merged from ec3_locale_large.cpp ---
namespace src_u3 {
// Source Engine tier0: LanguageFromLocale implementation.

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

struct Language
{
    const char* name;
    byte data[24];
    int id;
    byte tail[12];
};
extern "C" Language g_Languages_14171BC98[];

FORCEINLINE const char* LanguageName(int id)
{
    const Language& language = g_Languages_14171BC98[id + 1];
    return language.id == id ? language.name : g_Languages_14171BC98[0].name;
}
}

// @decomp va=0x140464df0 symbol=LanguageFromLocale status=cleaned name=LanguageFromLocale subsys=engine_core
extern "C" DECOMP_NOINLINE const char* LanguageFromLocale(const char* locale)
{
    long long length = 0;
    if (!locale[length])
        return nullptr;
    do
    {
        if (++length >= 256)
            return nullptr;
    } while (locale[length]);

    if (!Compare_140466D30(locale, "zh_TW"))
        return LanguageName(9);
    if (!Compare_140466D30(locale, "zh_CN"))
        return LanguageName(7);
    if (!Compare_140466D30(locale, "en_US"))
        return LanguageName(0);
    if (!Compare_140466D30(locale, "fr_FR"))
        return LanguageName(2);
    if (!Compare_140466D30(locale, "de_DE"))
        return LanguageName(1);
    if (!Compare_140466D30(locale, "it_IT"))
        return LanguageName(3);
    if (!Compare_140466D30(locale, "ja_JP"))
        return LanguageName(13);
    if (!Compare_140466D30(locale, "ko_KR"))
        return LanguageName(4);
    if (!Compare_140466D30(locale, "pl_PL"))
        return LanguageName(15);
    if (!Compare_140466D30(locale, "pt_BR"))
        return LanguageName(14);
    if (!Compare_140466D30(locale, "ru_RU"))
        return LanguageName(11);
    if (!Compare_140466D30(locale, "es_ES"))
        return LanguageName(5);
    if (!Compare_140466D30(locale, "es_MX"))
        return LanguageName(6);
    return nullptr;
}
} // namespace src_u3

// --- Merged from ec3_mallinfo_large.cpp ---
namespace src_u4 {
// Source Engine tier0: Heap_MallInfo implementation.

namespace
{
struct MallInfo
{
    size_t arena, ordblks, smblks, hblks, hblkhd;
    size_t usmblks, fsmblks, uordblks, fordblks, keepcost;
};

struct Chunk
{
    size_t prevFoot;
    size_t head;
};

struct Segment
{
    byte* base;
    size_t size;
    Segment* next;
};

struct Heap
{
    byte pad0[16];
    size_t topSize;
    byte pad1[16];
    Chunk* top;
    byte bins[0x328];
    size_t footprint;
    size_t maxFootprint;
    unsigned flags;
    alignas(8) byte lock[24];
    Segment first;
};
static_assert(offsetof(Heap, first) == 0x388, "Heap segment offset");
extern "C" size_t g_Magic_167F4F518;
extern "C" int InitParams_1404696E0();
extern "C" void Lock_1401E2FB0(void*);
extern "C" void Unlock_1401E30A0(void*);
}

// @decomp va=0x1404697f0 symbol=Heap_MallInfo status=cleaned name=Heap_MallInfo subsys=engine_core
extern "C" DECOMP_NOINLINE MallInfo Heap_MallInfo(Heap* heap)
{
    MallInfo result = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    if ((!g_Magic_167F4F518 && InitParams_1404696E0()) || (heap->flags & 2))
        Lock_1401E2FB0(heap->lock);
    if (heap->top)
    {
        size_t count = 1;
        size_t available = heap->topSize + 80;
        size_t total = available;
        for (Segment* seg = &heap->first; seg; seg = seg->next)
        {
            size_t offset = reinterpret_cast<size_t>(seg->base) & 15;
            byte* p = seg->base + (offset == 0 ? 0 : (16 - offset) & 15);
            while (p >= seg->base && p < seg->base + seg->size)
            {
                Chunk* chunk = reinterpret_cast<Chunk*>(p);
                if (chunk == heap->top || chunk->head == 11)
                    break;
                size_t size = chunk->head & ~size_t(7);
                total += size;
                if (!(chunk->head & 2))
                {
                    ++count;
                    available += size;
                }
                p += size;
            }
        }
        result.arena = total;
        result.ordblks = count;
        result.hblkhd = heap->footprint - total;
        result.usmblks = heap->maxFootprint;
        result.uordblks = heap->footprint - available;
        result.fordblks = available;
        result.keepcost = heap->topSize;
    }
    if (heap->flags & 2)
        Unlock_1401E30A0(heap->lock);
    return result;
}
} // namespace src_u4

// --- Merged from ec3_processor_topology_large.cpp ---
namespace src_u5 {
// Source Engine tier0: CreateProcessorTopology implementation.
#define WIN32_LEAN_AND_MEAN

namespace
{
struct Topology
{
    void (**vtable)(Topology*, unsigned);
};

struct LogicalProcessors : Topology
{
    SYSTEM_LOGICAL_PROCESSOR_INFORMATION* entries;
    unsigned count;
};

using Query = BOOL (WINAPI*)(SYSTEM_LOGICAL_PROCESSOR_INFORMATION*, DWORD*);
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t size) = 0;
};

extern "C"
{
    Query GetQuery_140463FB0();
    int IsVendor_140464240(const char*);
    Topology* InitLegacy_1404642F0(void*);
    extern Allocator* g_MemAlloc_14D40B538;
    Allocator* GetAllocator_140462930();
    extern void (*g_LogicalMethods_14136B480[])(Topology*, unsigned);
    extern void (*g_DefaultMethods_14136B450[])(Topology*, unsigned);
}

FORCEINLINE void* Allocate(size_t size)
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = GetAllocator_140462930();
    return g_MemAlloc_14D40B538->Alloc(size);
}

FORCEINLINE bool CanSetAffinity()
{
    DWORD_PTR processMask, systemMask;
    HANDLE process = GetCurrentProcess();
    BOOL ok = GetProcessAffinityMask(process, &processMask, &systemMask);
    if (!ok)
        return false;
    if (processMask != systemMask)
    {
        if (!SetProcessAffinityMask(process, systemMask))
            return false;
        ok = SetProcessAffinityMask(process, processMask);
    }
    if (ok && systemMask > 1)
    {
        HANDLE thread = GetCurrentThread();
        DWORD_PTR previous = SetThreadAffinityMask(thread, processMask);
        if (!previous)
            return false;
        ok = SetThreadAffinityMask(thread, previous) != 0;
    }
    return ok != 0;
}
}

// @decomp va=0x140464a00 symbol=CreateProcessorTopology status=cleaned name=CreateProcessorTopology subsys=engine_core
extern "C" DECOMP_NOINLINE void CreateProcessorTopology(Topology** current, DWORD bytes)
{
    if (*current)
        (*current)->vtable[0](*current, 1);
    *current = nullptr;
    if (GetQuery_140463FB0())
    {
        auto* topology = static_cast<LogicalProcessors*>(Allocate(sizeof(LogicalProcessors)));
        if (topology)
        {
            topology->vtable = g_LogicalMethods_14136B480;
            topology->entries = nullptr;
            topology->count = 0;
            Query query = GetQuery_140463FB0();
            bytes = 0;
            query(nullptr, &bytes);
            topology->entries = static_cast<SYSTEM_LOGICAL_PROCESSOR_INFORMATION*>(Allocate(bytes));
            query(topology->entries, &bytes);
            topology->count = unsigned(bytes / sizeof(*topology->entries));
        }
        else
        {
            topology = nullptr;
        }
        *current = topology;
        return;
    }

    if ((IsVendor_140464240("GenuineIntel") || IsVendor_140464240("AuthenticAMD")) && CanSetAffinity())
    {
        void* memory = Allocate(0x58);
        *current = memory ? InitLegacy_1404642F0(memory) : nullptr;
        return;
    }
    auto* topology = static_cast<Topology*>(Allocate(sizeof(Topology)));
    if (topology)
        topology->vtable = g_DefaultMethods_14136B450;
    else
        topology = nullptr;
    *current = topology;
}
} // namespace src_u5

// --- Merged from ec3_purge_buffers_large.cpp ---
namespace src_u6 {
// Source Engine tier0: PurgeBuffers implementation.

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
static Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Storage
{
    void* memory;
    s64 capacity;
    s64 growSize;
    s64 count;

    FORCEINLINE void Purge()
    {
        count = 0;
        if (growSize < 0)
            return;
        if (memory)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(memory);
            memory = nullptr;
        }
        capacity = 0;
    }
};
}

// @decomp va=0x14044f540 symbol=PurgeBuffers_14044F540 status=cleaned name=PurgeBuffers subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeBuffers_14044F540(Storage* buffers)
{
    buffers[1].Purge();
    buffers[0].Purge();
}
} // namespace src_u6
