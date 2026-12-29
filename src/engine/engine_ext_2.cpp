// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from ec1_tracked_allocation.cpp ---
namespace src_u0 {
// Source Engine engine: AllocateTrackedBlock implementation.

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Allocate(size_t) = 0;
};

struct LumpAllocation
{
    void* memory;
    size_t size;
    size_t alignment;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* MemAlloc_Aligned_1401cb0b0(size_t, size_t);
extern "C" u32 g_AllocationCount_16705B9E8;
extern "C" LumpAllocation g_Allocations_167043860[];
}

// @decomp va=0x14020fb50 symbol=AllocateTrackedBlock_14020FB50 status=cleaned name=AllocateTrackedBlock subsys=engine_core
extern "C" DECOMP_NOINLINE void* AllocateTrackedBlock_14020FB50(void*, size_t size, ptrdiff_t alignment)
{
    const u32 index = g_AllocationCount_16705B9E8++;
    void* memory;
    if (alignment <= 16)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        memory = g_Allocator_14D40B538->Allocate(size);
    }
    else
    {
        memory = MemAlloc_Aligned_1401cb0b0(size, size_t(alignment));
    }
    auto& record = g_Allocations_167043860[index];
    record.alignment = alignment;
    record.size = size;
    record.memory = memory;
    return memory;
}
} // namespace src_u0

// --- Merged from ec1_write_json_u32.cpp ---
namespace src_u1 {
// Source Engine engine: WriteU32 implementation.

extern "C" const char g_DigitPairs_141325FA0[200];

// @decomp va=0x1401f3490 symbol=WriteU32_1401F3490 status=cleaned name=WriteU32 subsys=engine_core
extern "C" DECOMP_NOINLINE char* WriteU32_1401F3490(u32 value, char* buffer)
{
    const char* digits = g_DigitPairs_141325FA0;
    if (value < 10000)
    {
        const u32 pair1 = (value / 100) * 2;
        const u32 pair2 = (value % 100) * 2;
        if (value >= 1000)
            *buffer++ = digits[pair1];
        if (value >= 100)
            *buffer++ = digits[pair1 + 1];
        if (value >= 10)
            *buffer++ = digits[pair2];
        *buffer++ = digits[pair2 + 1];
    }
    else if (value < 100000000)
    {
        const u32 first = value / 10000;
        const u32 last = value % 10000;
        const u32 pair1 = (first / 100) * 2;
        const u32 pair2 = (first % 100) * 2;
        const u32 pair3 = (last / 100) * 2;
        const u32 pair4 = (last % 100) * 2;
        if (value >= 10000000)
            *buffer++ = digits[pair1];
        if (value >= 1000000)
            *buffer++ = digits[pair1 + 1];
        if (value >= 100000)
            *buffer++ = digits[pair2];
        *buffer++ = digits[pair2 + 1];
        *buffer++ = digits[pair3];
        *buffer++ = digits[pair3 + 1];
        *buffer++ = digits[pair4];
        *buffer++ = digits[pair4 + 1];
    }
    else
    {
        const u32 leading = value / 100000000;
        value %= 100000000;
        if (leading >= 10)
        {
            const u32 index = leading * 2;
            *buffer++ = digits[index];
            *buffer++ = digits[index + 1];
        }
        else
        {
            *buffer++ = char('0' + leading);
        }

        const u32 first = value / 10000;
        const u32 last = value % 10000;
        const u32 pair1 = (first / 100) * 2;
        const u32 pair2 = (first % 100) * 2;
        const u32 pair3 = (last / 100) * 2;
        const u32 pair4 = (last % 100) * 2;
        *buffer++ = digits[pair1];
        *buffer++ = digits[pair1 + 1];
        *buffer++ = digits[pair2];
        *buffer++ = digits[pair2 + 1];
        *buffer++ = digits[pair3];
        *buffer++ = digits[pair3 + 1];
        *buffer++ = digits[pair4];
        *buffer++ = digits[pair4 + 1];
    }
    return buffer;
}
} // namespace src_u1

// --- Merged from ec1_write_tga_to_buffer.cpp ---
namespace src_u2 {
// Source Engine engine: WriteTgaToBuffer implementation.

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
};
struct PixelFormat
{
    const char* name;
    u8 bytesPerPixel;
    u8 reserved[6];
    u8 flags;
};
extern "C" PixelFormat g_PixelFormats_141716900[];
extern "C" void Tabs_1401C7E70(Buffer*);
extern "C" void PutChar_1401C8240(Buffer*, byte);
extern "C" void PutShort_1401C7F70(u16, Buffer*);
extern "C" void ConvertExternalBuffer_140269550(Buffer*, ptrdiff_t);
extern "C" void EnsureByteCapacity_1401C78E0(Buffer*, ptrdiff_t);
extern "C" bool ConvertPixels_1401B7510(const void*, int, void*, int, int, int, u32, u32);
extern "C" void AddNullTermination_14047F070(Buffer*, ptrdiff_t);

static FORCEINLINE void PutHeaderByte(Buffer* buffer, byte value)
{
    if ((buffer->flags & 1) && buffer->put &&
        (buffer->data - buffer->offset)[buffer->put - 1] == '\n')
    {
        Tabs_1401C7E70(buffer);
    }
    PutChar_1401C8240(buffer, value);
}
}

// @decomp va=0x1401c7ff0 symbol=WriteTgaToBuffer_1401C7FF0 status=cleaned name=WriteTgaToBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE bool WriteTgaToBuffer_1401C7FF0(const void* pixels, Buffer* buffer, int width, int height, int inputFormat)
{
    constexpr int BGR888 = 3;
    PutHeaderByte(buffer, 0);
    PutHeaderByte(buffer, 0);
    PutHeaderByte(buffer, 2);
    PutShort_1401C7F70(0, buffer);
    PutShort_1401C7F70(0, buffer);
    PutHeaderByte(buffer, 0);
    PutShort_1401C7F70(0, buffer);
    PutShort_1401C7F70(0, buffer);
    PutShort_1401C7F70(u16(width), buffer);
    PutShort_1401C7F70(u16(height), buffer);
    PutHeaderByte(buffer, 24);
    PutHeaderByte(buffer, 32);

    const auto& format = g_PixelFormats_141716900[BGR888 + 1];
    const int bytesPerPixel = format.flags & 1 ? 0 : format.bytesPerPixel;
    const ptrdiff_t bytes = bytesPerPixel * width * height;
    const ptrdiff_t dataEnd = buffer->put + bytes;
    ptrdiff_t required = dataEnd + 1;
    if (buffer->grow < 0)
    {
        if ((buffer->flags & 2) && buffer->capacity < required)
            ConvertExternalBuffer_140269550(buffer, 0);
        else
            required = dataEnd;
    }
    EnsureByteCapacity_1401C78E0(buffer, required);
    byte* output = buffer->data - buffer->offset + buffer->put;
    if (!ConvertPixels_1401B7510(pixels, inputFormat, output, BGR888, width, height, 0, 0))
        return false;
    const ptrdiff_t end = buffer->put + bytes;
    buffer->putOverflow(buffer, ~end);
    buffer->put = end;
    AddNullTermination_14047F070(buffer, end);
    return true;
}
} // namespace src_u2

// --- Merged from ec2_cached_model_data.cpp ---
namespace src_u3 {
// Source Engine engine: CModelInfoClient::GetCachedModelData implementation.

namespace
{
struct Model;
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        Model* (*GetModel)(ModelInfo*, int);
    }* methods;
};
struct ModelCache
{
    struct Methods
    {
        void* slots[21];
        const void* (*GetModelData)(ModelCache*, u16);
    }* methods;
};
struct Model
{
    byte reserved[0x140];
    u16 handle;
};
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" double g_ModelLookupTime_14B37D088;
extern "C" double Plat_FloatTime_140466C00();
}

// @decomp va=0x140258740 symbol=GetCachedModelData_140258740 status=cleaned name=CModelInfoClient::GetCachedModelData subsys=engine_core
extern "C" DECOMP_NOINLINE const void* GetCachedModelData_140258740(ModelInfo* info, int index)
{
    if (index > 0)
    {
        const Model* model = info->methods->GetModel(info, index);
        if (model)
        {
            double start = Plat_FloatTime_140466C00();
            const void* data = g_ModelCache_14D40B328->methods->GetModelData(g_ModelCache_14D40B328, model->handle);
            g_ModelLookupTime_14B37D088 += Plat_FloatTime_140466C00() - start;
            return data;
        }
    }
    return nullptr;
}
} // namespace src_u3

// --- Merged from ec2_cached_studio_header.cpp ---
namespace src_u4 {
// Source Engine engine: CModelInfoClient::GetCachedStudioHeader implementation.

namespace
{
struct StudioModelInfo
{
    struct Methods
    {
        void* reserved0[6];
        const void* (*GetStudioHeader)(StudioModelInfo*, const void*);
        void* reserved1;
        const void* (*FindModel)(StudioModelInfo*, const char*);
    }* methods;
};
extern "C" StudioModelInfo g_ModelInfo_14173B210;
}

// @decomp va=0x1402581a0 symbol=GetCachedStudioHeader_1402581A0 status=cleaned name=CModelInfoClient::GetCachedStudioHeader subsys=engine_core
extern "C" DECOMP_NOINLINE const void* GetCachedStudioHeader_1402581A0(void*, void*, const void** model, const char* name)
{
    const void* cached = *model;
    if (!cached)
        *model = cached = g_ModelInfo_14173B210.methods->FindModel(&g_ModelInfo_14173B210, name);
    return g_ModelInfo_14173B210.methods->GetStudioHeader(&g_ModelInfo_14173B210, cached);
}
} // namespace src_u4

// --- Merged from ec2_clear_lump_vector.cpp ---
namespace src_u5 {
// Source Engine engine: ClearLumpPointerVector implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct PointerVector
{
    void** entries;
    byte reserved[16];
    int count;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x1402248b0 symbol=ClearLumpPointerVector_1402248B0 status=cleaned name=ClearLumpPointerVector subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearLumpPointerVector_1402248B0(PointerVector* vector)
{
    ptrdiff_t index = vector->count - 1;
    if (index >= 0)
    {
        do
        {
            void* data = vector->entries[index];
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
        } while (--index >= 0);
    }
    vector->count = 0;
}
} // namespace src_u5

// --- Merged from ec2_clear_lumps_large.cpp ---
namespace src_u6 {
// Source Engine engine: ClearLumps implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots0[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Storage
{
    void* data;
    size_t capacity;
    ptrdiff_t grow;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Part
{
    byte reserved[0x30];
    void* data;
    void* indices;
    void* lookup;
    byte padding[0x40];
};
struct Lump
{
    Part* parts;
    int count;
    byte reserved[0x4ac];
    void* name;
    byte padding[0x50];
    Storage storage;
    int size;
};
static_assert(sizeof(Lump) == 0x530, "Lump layout");
struct Node
{
    Lump* lump;
    u16 prev, next;
    unsigned flags;
};
struct LumpList
{
    Storage storage;
    u16 head, tail, firstFree, allocated;
    u16 count, last;
    Node* elements;
};
extern "C" LumpList g_Lumps_141730E50;
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void ClearLumpPointerVector_1402248B0(Storage*);
extern "C" void RemoveAllMapLumps_140223A70();

static FORCEINLINE void Free(void* data)
{
    u64 allocationAddress;
    _addcarry_u64(0, reinterpret_cast<u64>(data), 0, &allocationAddress);
    data = reinterpret_cast<void*>(allocationAddress);
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
}

template<bool IsGlobal>
static FORCEINLINE void Purge(Storage& memory)
{
    if (memory.grow < 0)
        return;
    void* data = memory.data;
    if (data)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            if (!IsGlobal)
                data = memory.data;
            g_Allocator_14D40B538 = allocator;
            if (IsGlobal)
                data = memory.data;
        }
        allocator->methods->Free(allocator, data);
        memory.data = nullptr;
    }
    memory.capacity = 0;
}
static FORCEINLINE void Release(Lump* lump)
{
    Delete_14117FCF0(lump->name, 1);
    for (int j = 0; j < lump->count; ++j)
    {
        Free(lump->parts[j].lookup);
        Free(lump->parts[j].data);
        Free(lump->parts[j].indices);
    }
    Free(lump->parts);
    ClearLumpPointerVector_1402248B0(&lump->storage);
    Purge<false>(lump->storage);
    Purge<false>(lump->storage);
}
}

// @decomp va=0x1402231c0 symbol=ClearLumps_1402231C0 status=cleaned name=ClearLumps subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearLumps_1402231C0()
{
    LumpList& list = g_Lumps_141730E50;
    u16 i = list.head;
    while (i != 0xffff)
    {
        Lump* lump = static_cast<Node*>(list.storage.data)[i].lump;
        i = static_cast<Node*>(list.storage.data)[i].next;
        if (lump)
        {
            Release(lump);
            Delete_14117FCF0(lump, sizeof(Lump));
        }
    }
    RemoveAllMapLumps_140223A70();
    Purge<true>(list.storage);
    list.firstFree = 0xffff;
    list.count = 0;
    list.last = 0xffff;
    list.elements = static_cast<Node*>(list.storage.data);
}
} // namespace src_u6

// --- Merged from ec2_clear_network_tables.cpp ---
namespace src_u7 {
// Source Engine engine: CNetworkStringTableContainer::RemoveAllTables implementation.

namespace
{
struct StringTable
{
    struct Methods
    {
        void (*Destroy)(StringTable*, unsigned);
    }* methods;
};
struct TableContainer
{
    byte reserved0[0x18];
    StringTable** tables;
    byte reserved1[0x10];
    int count;
};
}

// @decomp va=0x14025ee00 symbol=RemoveAllStringTables_14025EE00 status=cleaned name=CNetworkStringTableContainer::RemoveAllTables subsys=engine_core
extern "C" DECOMP_NOINLINE void RemoveAllStringTables_14025EE00(TableContainer* container)
{
    while (container->count > 0)
    {
        StringTable** tables = container->tables;
        ptrdiff_t remaining = container->count - 1;
        StringTable* table = tables[0];
        if (remaining > 0)
            memmove(tables, tables + 1, remaining * sizeof(StringTable*));
        --container->count;
        if (table)
            table->methods->Destroy(table, 1);
    }
}
} // namespace src_u7

// --- Merged from ec2_client_render_status.cpp ---
namespace src_u8 {
// Source Engine engine: CVRenderView::GetActiveClientStatus implementation.

namespace
{
struct ClientSlot
{
    struct Methods
    {
        void* reserved[5];
        int (*GetActiveSlot)(ClientSlot*);
    }* methods;
    byte reserved[0x169];
    bool enabled;
    byte state;
    int status;
    int clientId;
    byte tail[0x34a28 - 0x17c];
};
extern "C" ClientSlot g_ClientSlots_14180A080[];
}

// @decomp va=0x140286750 symbol=GetActiveClientStatus_140286750 status=cleaned name=CVRenderView::GetActiveClientStatus subsys=engine_core
extern "C" DECOMP_NOINLINE bool GetActiveClientStatus_140286750(void*, int* status)
{
    const s64 index = g_ClientSlots_14180A080->methods->GetActiveSlot(g_ClientSlots_14180A080);
    if (!g_ClientSlots_14180A080[index].enabled)
        return false;
    if (status)
        *status = g_ClientSlots_14180A080[index].status;
    return true;
}
} // namespace src_u8

// --- Merged from ec2_destroy_panel_storage.cpp ---
namespace src_u9 {
// Source Engine engine: DestroyEngineVGui implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct EngineVGui
{
    const void* methods;
    byte reserved[0xc0];
    void* data;
    size_t capacity;
    ptrdiff_t grow;
    int count;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" byte g_EngineVGuiMethods_14133BAB8[];
extern "C" byte g_IEngineVGuiMethods_14133A478[];

static FORCEINLINE void Purge(EngineVGui* engineVGui)
{
    if (engineVGui->grow < 0)
        return;
    if (engineVGui->data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, engineVGui->data);
        engineVGui->data = nullptr;
    }
    engineVGui->capacity = 0;
}
}

// @decomp va=0x140282200 symbol=DestroyEngineVGui_140282200 status=cleaned name=DestroyEngineVGui subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyEngineVGui_140282200(EngineVGui* engineVGui)
{
    engineVGui->methods = g_EngineVGuiMethods_14133BAB8;
    engineVGui = reinterpret_cast<EngineVGui*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(engineVGui))));
    engineVGui->count = 0;
    Purge(engineVGui);
    Purge(engineVGui);
    engineVGui->methods = g_IEngineVGuiMethods_14133A478;
}
} // namespace src_u9

// --- Merged from ec2_draw_queued_model_entries.cpp ---
namespace src_u10 {
// Source Engine engine: CModelRender::DrawQueuedModelEntries implementation.

namespace
{
struct ConVar
{
    byte reserved[0x68];
    float value;
};

struct RenderEntry
{
    byte reserved0[0x70];
    byte renderData[0x20];
    u64 duration;
    byte reserved1[0x200];
    void* handle;
    byte reserved2[0x200];
    byte drawData[0x10];
};

static_assert(sizeof(RenderEntry) == 0x4b0, "Render entry layout");

struct ModelRenderer
{
    struct Methods
    {
        void* reserved[21];
        void (*DrawEntry)(ModelRenderer*, void*, RenderEntry*, void*, void*, float, float, float);
    }* methods;
};

extern "C" ConVar* g_StartThreshold_141739658;
extern "C" ConVar* g_FullThreshold_141737628;
extern "C" RenderEntry* g_Entries_160676EA0;
extern "C" int g_EntryCount_160676EB8;
extern "C" double g_TimerScale_14D40BAC0;
}

// @decomp va=0x140244a60 symbol=DrawQueuedModelEntries_140244A60 status=cleaned name=CModelRender::DrawQueuedModelEntries subsys=engine_core
extern "C" DECOMP_NOINLINE void DrawQueuedModelEntries_140244A60(ModelRenderer* renderer, void* context)
{
    if (!g_EntryCount_160676EB8)
        return;

    const float start = g_StartThreshold_141739658->value;
    const float full = g_FullThreshold_141737628->value;
    const float inverse = 1.0f / (full - start);
    for (int i = 0; i < g_EntryCount_160676EB8; ++i)
    {
        const float time = static_cast<float>(g_Entries_160676EA0[i].duration * g_TimerScale_14D40BAC0);
        if (time > start)
        {
            float intensity;
            float remainder;
            if (time >= full)
            {
                intensity = 1.0f;
                remainder = 0.0f;
            }
            else
            {
                intensity = (time - start) * inverse;
                remainder = 1.0f - intensity;
            }
            RenderEntry& entry = g_Entries_160676EA0[i];
            renderer->methods->DrawEntry(renderer, context, &entry, entry.renderData, entry.drawData,
                                         intensity, remainder, 0.0f);
        }
    }

    for (int i = g_EntryCount_160676EB8 - 1; i >= 0; --i)
        g_Entries_160676EA0[i].handle = nullptr;
    g_EntryCount_160676EB8 = 0;
}
} // namespace src_u10

// --- Merged from ec2_entry_cache_large.cpp ---
namespace src_u11 {
// Source Engine engine: GetCache implementation.

namespace
{
struct Entry
{
    size_t key, value;
};
struct Cache
{
    unsigned count, capacity;
    Entry* entries;
    unsigned* buckets;
    unsigned first, second, third, fourth;
    unsigned mask;
};
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
struct Allocator
{
    void* (*Allocate)(Allocator*, size_t, unsigned);
};
extern "C" Allocator g_Allocator_14171C180;
extern "C" ConVar* g_Enabled_141744268;
static Cache* g_Cache_1696A9CE0;

static FORCEINLINE unsigned LeadingZeros(unsigned value)
{
    unsigned long index;
    return _BitScanReverse(&index, value) ? 31 - index : 32;
}

static FORCEINLINE void* Alloc(size_t size, unsigned alignment)
{
    return g_Allocator_14171C180.Allocate(&g_Allocator_14171C180, size, alignment);
}
}

// @decomp va=0x1402763c0 symbol=GetCache_1402763C0 status=cleaned name=GetCache subsys=engine_core
extern "C" DECOMP_NOINLINE Cache* GetCache_1402763C0()
{
    if (!g_Enabled_141744268->value)
        return nullptr;
    if (!g_Cache_1696A9CE0)
    {
        Cache* cache = g_Cache_1696A9CE0 = static_cast<Cache*>(Alloc(sizeof(Cache), 8));
        size_t size = size_t(0x80000000u) >> (LeadingZeros(125) - 1);
        Entry* entries = static_cast<Entry*>(Alloc(100 * sizeof(Entry), 8));
        unsigned* buckets = static_cast<unsigned*>(Alloc(size * sizeof(unsigned), 4));
        cache->count = 0;
        cache->capacity = 100;
        cache->entries = entries;
        cache->buckets = buckets;
        unsigned count = 0x80000000u >> (LeadingZeros(125) - 1);
        cache->mask = count - 1;
        memset(buckets, -1, count * sizeof(unsigned));
        cache->first = cache->second = 0;
        cache->third = cache->fourth = 0;
    }
    return g_Cache_1696A9CE0;
}
} // namespace src_u11

// --- Merged from ec2_flatten_entity_lump_large.cpp ---
namespace src_u12 {
// Source Engine engine: MapEntityLump_Flatten implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved0;
        char* (*Allocate)(Allocator*, size_t);
        void* reserved1;
        char* (*Reallocate)(Allocator*, char*, size_t);
    }* methods;
};
struct LumpAllocator
{
    void* reserved;
    void (*Free)(LumpAllocator*, char*);
};
struct Fragment
{
    int size;
    char* text;
};
struct EntityLump
{
    Fragment fragments[16];
    unsigned count;
    char* text;
    ptrdiff_t capacity, grow, size;
    bool isFlat;
};
static Allocator* g_Allocator_14D40B538;
extern "C" LumpAllocator g_LumpAllocator_14171C180;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ReportError_140464C60(const char*, ...);

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x1402222d0 symbol=FlattenMapEntityLump_1402222D0 status=cleaned name=MapEntityLump_Flatten subsys=engine_core
extern "C" DECOMP_NOINLINE void FlattenMapEntityLump_1402222D0(EntityLump* lump)
{
    if (lump->isFlat)
        return;
    ptrdiff_t capacity = 1;
    unsigned count = lump->count;
    if (count)
    {
        const Fragment* fragment = lump->fragments;
        size_t remaining = count;
        do
        {
            capacity += fragment->size;
            ++fragment;
        } while (--remaining != 0);
    }
    if (lump->capacity < capacity)
    {
        if (lump->grow < 0)
            ReportError_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", capacity, lump->capacity);
        char* data = lump->text;
        lump->capacity = capacity;
        if (data)
        {
            Allocator* allocator = GetAllocator();
            lump->text = allocator->methods->Reallocate(allocator, lump->text, lump->capacity);
        }
        else
        {
            Allocator* allocator = GetAllocator();
            lump->text = allocator->methods->Allocate(allocator, capacity);
        }
    }
    char* text = lump->text;
    ptrdiff_t position = 0;
    Fragment* current = lump->fragments;
    for (unsigned index = 0; index != lump->count; ++index, ++current)
    {
        Fragment& fragment = *current;
        ptrdiff_t length = fragment.size;
        memcpy(text + position, fragment.text, length);
        if (fragment.text)
            g_LumpAllocator_14171C180.Free(&g_LumpAllocator_14171C180, fragment.text);
        position += length;
        fragment.text = nullptr;
        if (position > 0)
        {
            do
            {
                if (text[position - 1] != 0)
                    break;
            } while (--position > 0);
        }
    }
    text[position] = 0;
    lump->size = position + 1;
    lump->isFlat = true;
}
} // namespace src_u12

// --- Merged from ec2_free_map_lumps.cpp ---
namespace src_u13 {
// Source Engine engine: FreeMapLumpAllocations implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct LumpAllocation
{
    void* data;
    size_t size;
    ptrdiff_t alignment;
};
extern "C" unsigned g_AllocationCount_16705B9E8;
extern "C" LumpAllocation g_Allocations_167043860[];

}

// @decomp va=0x140270210 symbol=FreeMapLumpAllocations_140270210 status=cleaned name=FreeMapLumpAllocations subsys=engine_core
extern "C" DECOMP_NOINLINE void FreeMapLumpAllocations_140270210()
{
    unsigned count = g_AllocationCount_16705B9E8;
    if (count)
    {
        LumpAllocation* entry = g_Allocations_167043860;
        size_t remaining = count;
        do
        {
            if (entry->alignment <= 16)
            {
                Allocator* allocator = GetAllocator();
                allocator->methods->Free(allocator, entry->data);
            }
            else if (entry->data)
            {
                const uintptr_t aligned = reinterpret_cast<uintptr_t>(entry->data) & ~uintptr_t(7);
                void* allocation = reinterpret_cast<void**>(aligned)[-1];
                Allocator* allocator = GetAllocator();
                allocator->methods->Free(allocator, allocation);
            }
            entry->data = nullptr;
            entry->size = 0;
            ++entry;
        } while (--remaining != 0);
    }
    g_AllocationCount_16705B9E8 = 0;
}
} // namespace src_u13

// --- Merged from ec2_host_change_level_large.cpp ---
namespace src_u14 {
// Source Engine engine: HostState_ChangeLevelMP implementation.

namespace
{
struct State
{
    int next;
    byte reserved[24];
    char level[64];
    char landmark[256];
};
struct ClientState
{
    byte reserved[0x108ac0];
    unsigned job;
};
struct Engine
{
    struct Methods
    {
        void* reserved[80];
        bool (*IsDedicated)(Engine*);
    }* methods;
};
struct Game
{
    struct Methods
    {
        void* reserved[125];
        void (*LevelShutdown)(Game*, bool);
    }* methods;
};
struct Loader
{
    struct Methods
    {
        void* reserved;
        int (*IsValid)(Loader*, const char*);
    }* methods;
};
struct ConVar
{
    byte reserved[0x58];
    const char* text;
};
extern "C" unsigned g_PendingJob_14C05F538;
extern "C" ClientState* g_Client_1634DE408;
extern "C" Engine* g_Engine_14D40B390;
extern "C" Loader g_Loader_141732B48;
extern "C" Game* g_Game_14B37C3C0;
extern "C" State g_State_141736124;
extern "C" bool g_LevelLocked_14B37C844;
extern "C" unsigned g_LevelFlags_141737578;
extern "C" ConVar* g_Level_141737588;
extern "C" void Wait_14045BF20(unsigned, int, size_t);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void WaitForJob(unsigned& job)
{
    if (job)
    {
        Wait_14045BF20(job, 0, size_t(-1));
        job = 0;
    }
}
static FORCEINLINE const char* Level()
{
    if (g_LevelFlags_141737578 & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    const char* text = g_Level_141737588->text;
    return text ? text : "";
}
}

// @decomp va=0x14023e680 symbol=ChangeLevelMP_14023E680 status=cleaned name=HostState_ChangeLevelMP subsys=engine_core
extern "C" DECOMP_NOINLINE void ChangeLevelMP_14023E680(const char* level, const char* landmark)
{
    WaitForJob(g_PendingJob_14C05F538);
    WaitForJob(g_Client_1634DE408->job);
    if (!g_Engine_14D40B390->methods->IsDedicated(g_Engine_14D40B390) &&
        !g_Loader_141732B48.methods->IsValid(&g_Loader_141732B48, level))
        return;
    if (g_LevelLocked_14B37C844 && strcmp(Level(), level))
        return;
    Copy_1411BD6D0(g_State_141736124.level, level, 64);
    g_State_141736124.level[63] = 0;
    Copy_1411BD6D0(g_State_141736124.landmark, landmark, 256);
    g_State_141736124.landmark[255] = 0;
    if (g_Game_14B37C3C0)
        g_Game_14B37C3C0->methods->LevelShutdown(g_Game_14B37C3C0, true);
    g_State_141736124.next = 3;
}
} // namespace src_u14

// --- Merged from ec2_host_memory_report_large.cpp ---
namespace src_u15 {
// Source Engine engine: Host_MemoryReport implementation.

namespace
{
struct Report
{
    void* file;
    bool console;
    bool verbose;
};
struct FileSystem
{
    struct Methods
    {
        void* slots[15];
        void (*Flush)(FileSystem*, int, int);
    }* methods;
};
extern "C" FileSystem* g_FileSystem_14D40B368;
extern "C" s64 Time_1411BBD44(s64*);
extern "C" const char* ReportPath_140436340();
extern "C" void Format_140362950(char*, const char*, ...);
extern "C" void* Open_1411B2A54(const char*, const char*);
extern "C" int Close_1411B2AE4(void*);
extern "C" void Print_14045E9A0(Report*, const char*, ...);
extern "C" void MemoryReport_14045EBD0(Report*);
extern "C" int HunkUsed_1402702D0();

static FORCEINLINE void BeginReport(Report* report, const char* map)
{
    report->console = report->verbose = true;
    if (map)
    {
        char name[260];
        Format_140362950(name, "%smem_%s_%08x.txt", ReportPath_140436340(), map, unsigned(Time_1411BBD44(nullptr)));
        report->file = Open_1411B2A54(name, "w");
        Print_14045E9A0(report, !report->file ? "Sys_Mem_Report_Begin: Couldn't open \"%s\" for write!\n"
            : "Sys_Mem_Report_Begin: Also writing report to \"%s\"\n", name);
    }
    else
        report->file = nullptr;
}
}

// @decomp va=0x14023d010 symbol=Host_MemoryReport_14023D010 status=cleaned name=Host_MemoryReport subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_MemoryReport_14023D010(const char* map)
{
    if (!map || !*map)
        map = "nomap";
    Report report;
    BeginReport(&report, map);
    MemoryReport_14045EBD0(&report);
    Print_14045E9A0(&report, "\nHunk Memory Used: %d\n", HunkUsed_1402702D0());
    if (report.file)
    {
        Close_1411B2AE4(report.file);
        report.file = nullptr;
    }
    g_FileSystem_14D40B368->methods->Flush(g_FileSystem_14D40B368, 0, 0);
}
} // namespace src_u15

// --- Merged from ec2_host_print_client_large.cpp ---
namespace src_u16 {
// Source Engine engine: Host_Status_PrintClient implementation.

namespace
{
struct Channel
{
    byte reserved[0xe0];
    double connected;
    int rate;
    byte data[0x110];
    float latency;
    byte flow[0xc3c];
    float loss;
    byte stats[0xc70];
    byte address[32];
};
struct Client
{
    byte reserved[16];
    int slot;
    u16 id;
    char name[0x38a];
    Channel* channel;
    size_t data;
    int state;
};
using Print = void (*)(const char*, ...);
extern "C" double g_Time_14B37C838;
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" const char* Address_140479A80(const void*, bool);

static FORCEINLINE const char* FormatTime(int seconds)
{
    static char text_16992CA30[64];
    int minutes = seconds / 60;
    int hours = 0;
    if (minutes > 0)
    {
        seconds -= minutes * 60;
        hours = minutes / 60;
    }
    if (hours > 0)
    {
        unsigned reduced;
        _addcarry_u32(0, minutes, hours * -60, &reduced);
        minutes = reduced;
        Format_14047CBE0(text_16992CA30, sizeof(text_16992CA30), "%2i:%02i:%02i", hours, minutes, seconds);
    }
    else
        Format_14047CBE0(text_16992CA30, sizeof(text_16992CA30), "%02i:%02i", minutes, seconds);
    return text_16992CA30;
}
}

// @decomp va=0x14023b760 symbol=HostStatusPrintClient_14023B760 status=cleaned name=Host_Status_PrintClient subsys=engine_core
extern "C" DECOMP_NOINLINE void HostStatusPrintClient_14023B760(Client* client, bool showAddress, Print print)
{
    Channel* channel = client->channel;
    const char* status = "challenging";
    if (client->state == 8)
        status = "active";
    else if (client->state >= 3)
        status = "spawning";
    else if (client->state >= 2)
        status = "connecting";

    if (channel)
    {
        float elapsed = float(g_Time_14B37C838 - channel->connected);
        int rate = channel->rate;
        float loss = channel->loss;
        float latency = channel->latency;
        print("# %i \"%s\" %s %i %i %s %d", client->slot + 1, client->name,
            FormatTime(int(elapsed > 0 ? elapsed : 0)), int(latency * 1000.0f),
            int(loss * 100.0f), status, rate);
        if (showAddress)
            print(" %s", Address_140479A80(channel->address, false));
    }
    else
        print("#%2i \"%s\" %s", client->slot + 1, client->name, status);
    print("\n");
}
} // namespace src_u16

// --- Merged from ec2_host_should_run.cpp ---
namespace src_u17 {
// Source Engine engine: Host_ShouldRun implementation.

namespace
{
struct Setting
{
    struct Methods
    {
        void* reserved[16];
        void (*Set)(Setting*, int);
    }* methods;
    byte reserved[0x64];
    int value;
};
extern "C" Setting* g_FrameControl_14173E938;
extern "C" Setting* g_StepFrame_14173C018;
extern "C" int g_HostFrame_14B37D06C;
extern "C" int g_LastHostFrame_1427D7C8C;
}

// @decomp va=0x140230f50 symbol=HostShouldRun_140230F50 status=cleaned name=Host_ShouldRun subsys=engine_core
extern "C" DECOMP_NOINLINE bool HostShouldRun_140230F50()
{
    if (!g_FrameControl_14173E938->value)
        return true;
    Setting* step = g_StepFrame_14173C018;
    int current = g_HostFrame_14B37D06C;
    if (step->value)
    {
        if (g_LastHostFrame_1427D7C8C == current - 1)
            return true;
        step->methods->Set(step, 0);
    }
    else
        g_LastHostFrame_1427D7C8C = current;
    return false;
}
} // namespace src_u17

// --- Merged from ec2_launch_options_large.cpp ---
namespace src_u18 {
// Source Engine engine: SetLaunchOptions implementation.

namespace
{
struct KeyValues
{
    unsigned symbol : 24;
    unsigned low : 8;
    char* text;
    wchar_t* wide;
    s64 value;
    size_t reserved;
    union
    {
        unsigned flags;
        struct
        {
            byte type, options;
            u16 high;
        };
    };
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    size_t extra;
};
static_assert(sizeof(KeyValues) == 80, "KeyValues layout");
struct KeySystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Alloc)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* slots[7];
        int (*GetSymbol)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_Keys_141F105C0;
extern "C" void Destroy_140473210(KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

static FORCEINLINE KeyValues* NewKey(const char* name)
{
    KeyValues* key = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (key)
    {
        key->symbol = 0;
        reinterpret_cast<byte*>(key)[3] = 0;
        key->flags = 0;
        key->child = nullptr;
        key->peer = nullptr;
        key->chain = nullptr;
        key->text = nullptr;
        key->wide = nullptr;
        key->value = 0;
        int symbol = -1;
        int code = g_Keys_141F105C0.methods->GetSymbol(&g_Keys_141F105C0, &symbol, name, true);
        key->symbol = symbol;
        reinterpret_cast<byte*>(key)[3] = byte(code);
        key->high = u16(code >> 8);
    }
    else
        key = nullptr;
    return key;
}

struct Command
{
    int reserved, count;
    byte storage[0x408];
    const char* args[64];
};
static KeyValues* g_LaunchOptions_14B37CA68;
extern "C" const char* Format_140210860(const char*, ...);
}

// @decomp va=0x14023b600 symbol=SetLaunchOptions_14023B600 status=cleaned name=SetLaunchOptions subsys=engine_core
extern "C" DECOMP_NOINLINE void SetLaunchOptions_14023B600(const Command* __restrict cmd)
{
    KeyValues* old = g_LaunchOptions_14B37CA68;
    if (old)
    {
        Destroy_140473210(old);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, old);
    }
    g_LaunchOptions_14B37CA68 = NewKey("LaunchOptions");
    for (int i = 0; i < cmd->count; ++i)
    {
        const char* arg = i >= 0 && i < cmd->count ? cmd->args[i] : "";
        const char* name = Format_140210860("Arg%d", i);
        KeyValues* key = FindKey_1404744E0(g_LaunchOptions_14B37CA68, name, true);
        if (key)
            SetString_140474FD0(key, arg);
    }
}
} // namespace src_u18

// --- Merged from ec2_loadscreen_pak.cpp ---
namespace src_u19 {
// Source Engine engine: Mod_LoadLoadscreenPakForLevel implementation.

namespace
{
extern "C" bool g_OverrideLoadscreen_14D475220;
extern "C" char g_LoadscreenOverride_14D475233[];
extern "C" char g_LoadedLoadscreen_1666ECF20[];
extern "C" int g_LoadscreenPak_141717BB8;
extern "C" byte g_PakAlloc_14171C180[];
extern "C" int FormatPath_1401DBD00(char*, const char*, ...);
extern "C" void ClearLevelLoadscreen_14023BDD0();
extern "C" void UnloadPak_1404418A0(int);
extern "C" int LoadPak_140441C60(const char*, void*, int, bool);
extern "C" void LoadscreenPakCallback_1401B3280();
extern "C" bool WaitForPak_140441520(int, void(*)());
}

// @decomp va=0x14023be30 symbol=LoadLoadscreenPakForLevel_14023BE30 status=cleaned name=Mod_LoadLoadscreenPakForLevel subsys=engine_core
extern "C" DECOMP_NOINLINE void LoadLoadscreenPakForLevel_14023BE30(const char* level)
{
    char path[260];
    const char* name = !g_OverrideLoadscreen_14D475220 ? level : g_LoadscreenOverride_14D475233;
    const char* format = !g_OverrideLoadscreen_14D475220 ? "%s_loadscreen.rpak" : "%s.rpak";
    FormatPath_1401DBD00(path, format, name);
    if (strcmp(g_LoadedLoadscreen_1666ECF20, path))
    {
        strcpy(g_LoadedLoadscreen_1666ECF20, path);
        ClearLevelLoadscreen_14023BDD0();
        if (g_LoadscreenPak_141717BB8 != -1)
            UnloadPak_1404418A0(g_LoadscreenPak_141717BB8);
        int pak = LoadPak_140441C60(path, g_PakAlloc_14171C180, 8, false);
        if (pak != -1 && !WaitForPak_140441520(pak, LoadscreenPakCallback_1401B3280))
            pak = -1;
        g_LoadscreenPak_141717BB8 = pak;
    }
}
} // namespace src_u19

// --- Merged from ec2_lump_list_cleanup.cpp ---
namespace src_u20 {
// Source Engine engine: RemoveAllMapLumps implementation.

namespace
{
struct LumpNode
{
    void* lump;
    u16 preceding, following;
    unsigned flags;
};
struct LumpList
{
    LumpNode* elements;
    byte reserved[16];
    union
    {
        unsigned endpoints;
        struct
        {
            u16 head, tail;
        };
    };
    u16 firstFree, allocated, count, last;
};
extern "C" LumpList g_Lumps_141730E50;
}

// @decomp va=0x140223a70 symbol=RemoveAllMapLumps_140223A70 status=cleaned name=RemoveAllMapLumps subsys=engine_core
extern "C" DECOMP_NOINLINE void RemoveAllMapLumps_140223A70()
{
    if (g_Lumps_141730E50.last == 0xffff)
        return;
    u16 current = g_Lumps_141730E50.head;
    if (current != 0xffff)
    {
        do
        {
            LumpNode& node = g_Lumps_141730E50.elements[current];
            u16 next = node.following;
            node.preceding = current;
            current = next;
            node.following = next == 0xffff ? g_Lumps_141730E50.firstFree : next;
        } while (current != 0xffff);
        current = g_Lumps_141730E50.head;
    }
    const u16 firstFree = *reinterpret_cast<const volatile u16*>(&g_Lumps_141730E50.firstFree);
    g_Lumps_141730E50.endpoints = 0xffffffff;
    g_Lumps_141730E50.firstFree = current != 0xffff ? current : firstFree;
    g_Lumps_141730E50.allocated = 0;
}
} // namespace src_u20

// --- Merged from ec2_map_load_helper_large.cpp ---
namespace src_u21 {
// Source Engine engine: CMapLoadHelper__CMapLoadHelper implementation.

namespace
{
struct MapLump
{
    int fileOffset, size, version, reserved;
};
struct MapLoadHelper
{
    int size, fileOffset, version;
    char* ownedBuffer;
    const void* data;
    void* reserved;
    int readSize;
    bool loaded, external, externalValid;
    int index;
};
struct VGui
{
    struct Methods
    {
        void* reserved[11];
        void (*Flush)(VGui*, int, int);
    }* methods;
};
struct SourceEntry
{
    const void* data;
    byte reserved[8];
    volatile int status;
};
struct SourceResult
{
    byte reserved[0x10];
    const SourceEntry* entry;
};
struct MapSource
{
    struct Methods
    {
        void* reserved[76];
        bool (*Find)(MapSource*, const char*, SourceResult*);
    }* methods;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        char* (*Allocate)(Allocator*, size_t);
    }* methods;
};
struct BaseFileSystem
{
    struct Methods
    {
        void* reserved[4];
        void (*Seek)(BaseFileSystem*, void*, ptrdiff_t, int);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved[60];
        void (*Read)(FileSystem*, char*, size_t, size_t, void*);
    }* methods;
    BaseFileSystem base;
};
extern "C" VGui g_EngineVGui_141741310;
extern "C" unsigned g_LastMapLump_1666EC6CC;
extern "C" MapLump g_MapLumps_1666EC6D0[];
extern "C" char g_MapPath_1666ED300[];
extern "C" void* g_MapFile_14B37CA58;
extern "C" MapSource* g_MapSource_14D40B390;
extern "C" FileSystem* g_FileSystem_14171A598;
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void HostError_140295820(const char*, ...);
extern "C" bool UseExternalLump_140257CF0(int);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
}

// @decomp va=0x14024c4a0 symbol=InitMapLoadHelper_14024C4A0 status=cleaned name=CMapLoadHelper__CMapLoadHelper subsys=engine_core
extern "C" DECOMP_NOINLINE MapLoadHelper* InitMapLoadHelper_14024C4A0(MapLoadHelper* helper, int index)
{
    g_EngineVGui_141741310.methods->Flush(&g_EngineVGui_141741310, -1, 0);
    if (unsigned(index) > 127)
        HostError_140295820("Can't load lump %i, range is 0 to %i!!!", index, 127);

    helper->index = index;
    helper->size = 0;
    helper->data = nullptr;
    helper->ownedBuffer = nullptr;
    helper->reserved = nullptr;
    helper->readSize = 0;
    helper->loaded = false;
    helper->external = false;
    helper->externalValid = false;
    helper->fileOffset = -1;

    if (unsigned(index) > g_LastMapLump_1666EC6CC)
        goto missingLump;
    {
        const MapLump* lump = &g_MapLumps_1666EC6D0[index];
        if (!lump)
            goto missingLump;
        int size = lump->size;
        helper->size = size;
        helper->fileOffset = lump->fileOffset;
        const int version = lump->version;
        void* file = g_MapFile_14B37CA58;
        helper->version = version;
        if (!size)
            return helper;
        if (!file)
        {
            HostError_140295820("Can't load map from invalid handle!!!");
            size = helper->size;
        }
        helper->readSize = size;
        size_t allocation = size ? size : 1;
        if (UseExternalLump_140257CF0(index))
        {
            char path[260];
            Format_14047CBE0(path, sizeof(path), "%s.%.4X.bsp_lump", g_MapPath_1666ED300, index);
            SourceResult source;
            source.entry = nullptr;
            if (g_MapSource_14D40B390->methods->Find(g_MapSource_14D40B390, path, &source))
            {
                helper->ownedBuffer = nullptr;
                helper->data = source.entry->data;
                helper->external = true;
                helper->externalValid = source.entry->status == 0;
                return helper;
            }
        }
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        helper->ownedBuffer = g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, allocation);
        if (helper->size)
        {
            g_FileSystem_14171A598->base.methods->Seek(&g_FileSystem_14171A598->base, file, helper->fileOffset, 0);
            g_FileSystem_14171A598->methods->Read(g_FileSystem_14171A598, helper->ownedBuffer, allocation, allocation, file);
            helper->data = helper->ownedBuffer;
        }
        return helper;
    }

missingLump:
    helper->size = 0;
    helper->fileOffset = 0;
    helper->version = 0;
    return helper;
}
} // namespace src_u21

// --- Merged from ec2_matchmaking_player_info_large.cpp ---
namespace src_u22 {
// Source Engine engine: FillInMatchmakingPlayerInfoWithClient implementation.

namespace
{
struct KeyValues
{
    byte reserved[0x28];
    byte type;
};
struct Client
{
    byte reserved0[0x16];
    char name[256];
    byte reserved1[0x206];
    byte state;
    byte reserved2[0x43];
    KeyValues* userInfo;
    byte reserved3[0x74];
    char platformName[64];
    byte reserved4[0x14];
    int userId;
    byte reserved5[0x16c];
    bool fakePlayer;
    byte reserved6[2];
    bool localPlayer;
    byte reserved7[0x10];
    int team;
    int squad;
    byte reserved8[0x481c4];
    u64 accountId;
    byte platform;
};
struct PlayerInfo
{
    bool present, fakePlayer;
    byte state, platform;
    char name[256];
    int team;
    u64 accountId;
    u64 otherId;
    byte reserved[4];
    int squad;
    byte padding[0x20];
    char platformName[64];
    char datacenter[64];
    int userId;
};
extern "C" const char g_MatchDatacenterKey_141328D08[];
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE void CopyPlayerText(char* out, const char* text, size_t length)
{
    CopyText_1411BD6D0(out, text, length);
    out[length - 1] = 0;
}
}

// @decomp va=0x140247d60 symbol=FillInMatchmakingPlayerInfoWithClient_140247D60 status=cleaned name=FillInMatchmakingPlayerInfoWithClient subsys=engine_core
extern "C" DECOMP_NOINLINE void FillInMatchmakingPlayerInfoWithClient_140247D60(PlayerInfo* info, const Client* client)
{
    info->present = true;
    info->fakePlayer = client->fakePlayer;
    CopyPlayerText(info->name, client->name, sizeof(info->name));
    CopyPlayerText(info->platformName, client->platformName, sizeof(info->platformName));
    const char* datacenter;
    if (client->userInfo && *g_MatchDatacenterKey_141328D08)
    {
        datacenter = "";
        const char* value = GetString_140474AE0(client->userInfo, g_MatchDatacenterKey_141328D08, datacenter);
        if (!*value)
        {
            KeyValues* key = FindKey_1404744E0(client->userInfo, g_MatchDatacenterKey_141328D08, false);
            if ((key && key->type != 0) || client->fakePlayer || client->localPlayer)
                datacenter = value;
        }
        else
            datacenter = value;
        datacenter = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(datacenter))));
    }
    else
        datacenter = "";
    CopyPlayerText(info->datacenter, datacenter, sizeof(info->datacenter));
    info->platform = client->platform;
    info->state = client->state;
    info->otherId = 0;
    info->accountId = client->accountId;
    info->team = client->team;
    info->squad = client->squad;
    info->userId = client->userId;
}
} // namespace src_u22

// --- Merged from ec2_model_lighting_batch.cpp ---
namespace src_u23 {
// Source Engine engine: CModelRender::BuildModelLightingBatch implementation.

namespace
{
struct ModelRender;
struct LightingState
{
    byte data[80];
};
struct LightingInput
{
    byte reserved[12];
    unsigned index;
    int unused;
    float scale, blend;
};
extern "C" void SetupLighting_140243250(ModelRender*, LightingInput*, unsigned, float, LightingState*, u16*);
extern "C" void BlendLighting_1402434E0(LightingInput*, float, LightingState*, int, int);
}

// @decomp va=0x140243e90 symbol=BuildModelLightingBatch_140243E90 status=cleaned name=CModelRender::BuildModelLightingBatch subsys=engine_core
extern "C" DECOMP_NOINLINE void BuildModelLightingBatch_140243E90(ModelRender* render, int count, byte* input, unsigned stride, LightingState* states, u16* handles)
{
    for (int index = 0; index < count; ++index)
    {
        auto* lighting = reinterpret_cast<LightingInput*>(input + unsigned(index) * stride);
        LightingState* state = states + index;
        state = reinterpret_cast<LightingState*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(state))));
        SetupLighting_140243250(render, lighting, lighting->index, lighting->scale, state, handles + index);
        BlendLighting_1402434E0(lighting, lighting->blend, state, 0, 30);
    }
}
} // namespace src_u23
