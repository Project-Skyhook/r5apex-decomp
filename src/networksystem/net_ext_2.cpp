// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from nt1_record_spatial_trace_hit_large.cpp ---
namespace src_u0 {
// Source Engine networksystem: RecordSpatialTraceHit implementation.

namespace
{
struct HitRecord
{
    byte kind;
    byte flags;
    u16 reserved;
    float fraction;
    float normal[3];
    u32 material;
    const void* surface;
};

struct TraceResult
{
    byte reserved[0x50];
    float direction[4];
    byte pad[0x40];
    HitRecord hit;
};

struct Trace
{
    byte reserved[0x24];
    u32 flags;
    byte pad[0x2b0];
    TraceResult* result;
};

template<int Lane>
FORCEINLINE __m128 Broadcast(__m128 x)
{
    return _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(x), Lane * 0x55));
}
}

// @decomp va=0x1402def90 symbol=RecordSpatialTraceHit_1402DEF90 status=cleaned name=RecordSpatialTraceHit subsys=network
extern "C" DECOMP_NOINLINE void RecordSpatialTraceHit_1402DEF90(
    Trace* trace, const void* surface, const float* fraction, const float* normal)
{
    if (trace->flags & 0x10)
    {
        const __m128 product = _mm_mul_ps(_mm_loadu_ps(trace->result->direction), _mm_load_ps(normal));
        const __m128 x = Broadcast<0>(product);
        const __m128 y = Broadcast<1>(product);
        const __m128 z = Broadcast<2>(product);
        const __m128 dot = _mm_add_ps(_mm_add_ps(y, x), z);
        if (_mm_movemask_ps(_mm_cmple_ps(_mm_setzero_ps(), dot)))
            return;
    }

    HitRecord& hit = trace->result->hit;
    hit.kind = 1;
    hit.flags = 0x86;
    const __m128i normalBits = _mm_loadu_si128(reinterpret_cast<const __m128i*>(normal));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(hit.normal), normalBits);
    const __m128 z = _mm_castsi128_ps(_mm_shuffle_epi32(
        _mm_load_si128(reinterpret_cast<const __m128i*>(normal)), 0xfa));
    _ReadWriteBarrier();
    const __m128 frac = _mm_loadu_ps(fraction);
    hit.normal[2] = _mm_cvtss_f32(z);
    hit.fraction = _mm_cvtss_f32(frac);
    hit.material = 0;
    hit.surface = surface;
}
} // namespace src_u0

// --- Merged from nt1_release_shared_buffer_large.cpp ---
namespace src_u1 {
// Source Engine networksystem: ReleaseSharedBuffer and ReleaseBufferStorage implementations.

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

struct Resource
{
    struct Methods
    {
        void* reserved[15];
        void (*Release)(Resource*);
    }* methods;
};

struct BufferPool
{
    struct Methods
    {
        void* reserved[11];
        void (*Release)(BufferPool*, u16);
    }* methods;
};

struct Buffer
{
    union
    {
        void* storage;
        u64 storageBits;
        u16 poolIndex;
    };
    Resource* resource;
    volatile int hasHeapStorage;
    long lock;
    u32 flags;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" BufferPool* g_BufferPool;

static FORCEINLINE void FreeHeapStorage(Buffer* buffer)
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    allocator->methods->Free(allocator, buffer->storage);
}
}

// @decomp va=0x1403412b0 symbol=ReleaseSharedBuffer_1403412B0 status=cleaned name=ReleaseSharedBuffer subsys=network
extern "C" DECOMP_NOINLINE void ReleaseSharedBuffer_1403412B0(Buffer* buffer)
{
    while (_InterlockedCompareExchange(&buffer->lock, 1, 0) != 0)
    {
    }

    FreeHeapStorage(buffer);
    buffer->storage = nullptr;
    if (buffer->flags & 2)
    {
        buffer->resource->methods->Release(buffer->resource);
        buffer->flags &= ~2u;
        buffer->resource = nullptr;
    }

    _InterlockedExchange(&buffer->lock, 0);
}

// @decomp va=0x1403410e0 symbol=ReleaseBufferStorage_1403410E0 status=cleaned name=ReleaseBufferStorage subsys=network
extern "C" DECOMP_NOINLINE void ReleaseBufferStorage_1403410E0(Buffer* buffer)
{
    while (_InterlockedCompareExchange(&buffer->lock, 1, 0) != 0)
    {
    }

    if (buffer->storageBits)
    {
        if (buffer->hasHeapStorage)
            FreeHeapStorage(buffer);
        else
            g_BufferPool->methods->Release(g_BufferPool, buffer->poolIndex - 1);
        buffer->storage = nullptr;
    }

    _InterlockedExchange(&buffer->lock, 0);
}
} // namespace src_u1

// --- Merged from nt1_remove_spatial_node_large.cpp ---
namespace src_u2 {
// Source Engine networksystem: RemoveSpatialNode implementation.

namespace
{
struct Node
{
    byte bounds[0x20];
    u64 data;
    byte pad[6];
    u16 parent;
    byte childData[6];
    u16 branch;
    byte remainder[8];
};

struct Branch
{
    byte bounds[0x6c];
    long children;
    byte remainder[0x10];
};

struct Tree
{
    byte reserved[0x20];
    Node* nodes;
    Branch* branches;
    byte pad[0x18];
    u16 root;
};

extern "C" u16 DetachSpatialNode_1402EE8C0(Tree*, u16);
extern "C" void FreeSlot_140436450(Tree*, u16);
}

// @decomp va=0x1402ee9d0 symbol=RemoveSpatialNode_1402EE9D0 status=cleaned name=RemoveSpatialNode subsys=network
extern "C" DECOMP_NOINLINE void RemoveSpatialNode_1402EE9D0(Tree* tree, u16 index)
{
    Node& node = tree->nodes[index];
    if (node.data)
    {
        size_t branch = node.branch;
        tree->branches[branch >> 2].children &= ~(1u << (branch & 3));
        if (node.parent)
            FreeSlot_140436450(tree, DetachSpatialNode_1402EE8C0(tree, index));
        else
            tree->root = 0;
    }
    FreeSlot_140436450(tree, index);
}
} // namespace src_u2

// --- Merged from nt1_reset_snapshot_job_large.cpp ---
namespace src_u3 {
// Source Engine networksystem: ResetSnapshotJob implementation.

namespace
{
struct SnapshotState
{
    int first;
    int second;
};

struct SnapshotEntry
{
    byte reserved[8];
    SnapshotState* state;
};

struct SnapshotJob
{
    int second;
    int first;
    int start;
    int end;
    SnapshotEntry* entry;
    void* context;
};

struct SnapshotDispatcher
{
    struct Methods
    {
        void* reserved[13];
        void (*Dispatch)(SnapshotDispatcher*, SnapshotEntry*, void*, int, int, bool);
    }* methods;
};

extern "C" SnapshotJob g_SnapshotJobs_1670F9EC0[];
extern "C" SnapshotDispatcher* g_SnapshotDispatcher_14B37DE78;
extern "C" void SnapshotEntry_Clear(SnapshotEntry*);
}

// @decomp va=0x14030abd0 symbol=ResetSnapshotJob_14030ABD0 status=cleaned name=ResetSnapshotJob subsys=network
extern "C" DECOMP_NOINLINE void ResetSnapshotJob_14030ABD0(size_t index)
{
    SnapshotJob& job = g_SnapshotJobs_1670F9EC0[index];
    SnapshotEntry_Clear(job.entry);
    job.entry->state->second = job.second;
    job.entry->state->first = job.first;

    auto* dispatcher = g_SnapshotDispatcher_14B37DE78;
    dispatcher->methods->Dispatch(dispatcher, job.entry, job.context, job.start, job.end, true);
}
} // namespace src_u3

// --- Merged from nt1_rson_apply_text_values_large.cpp ---
namespace src_u4 {
// Source Engine networksystem: RSON_TxtNextValue implementation.

namespace
{
struct RsonValue
{
    const char* key;
    int kind;
    int reserved;
    union
    {
        const char* text;
        u64 unsignedInteger;
        s64 signedInteger;
        double number;
    };
    const RsonValue* next;
};

struct CvarValue
{
    struct Methods
    {
        void* reserved[3];
        void (*SetString)(CvarValue*, const char*);
    }* methods;
};

struct Cvar
{
    byte reserved[0x40];
    CvarValue value;
};

struct CommandRegistry
{
    struct Methods
    {
        void* reserved[16];
        Cvar* (*Find)(CommandRegistry*, const char*);
    }* methods;
};

extern "C" CommandRegistry* g_Cvar_14D40B348;
extern "C" const char* FormatTemporary_140437C30(const char*, ...);
}

// @decomp va=0x140327dc0 symbol=RSON_TxtNextValue status=cleaned name=RSON_TxtNextValue subsys=network
extern "C" DECOMP_NOINLINE void RSON_TxtNextValue(const RsonValue* value)
{
    for (; value; value = value->next)
    {
        const char* key = value->key;
        const char* text;
        switch (value->kind)
        {
        case 1: text = FormatTemporary_140437C30("(null)"); break;
        case 2: text = FormatTemporary_140437C30("%s", value->text); break;
        case 8: text = FormatTemporary_140437C30("(object)"); break;
        case 16: text = FormatTemporary_140437C30(value->unsignedInteger ? "true" : "false"); break;
        case 32:
        case 128: text = FormatTemporary_140437C30("%llu", value->unsignedInteger); break;
        case 64: text = FormatTemporary_140437C30("%lli", value->signedInteger); break;
        case 256: text = FormatTemporary_140437C30("%lf", value->number); break;
        case 0x1001: text = FormatTemporary_140437C30("(null array)"); break;
        case 0x1004: text = FormatTemporary_140437C30("(value array)"); break;
        case 0x1002: text = FormatTemporary_140437C30("(string array)"); break;
        case 0x1008: text = FormatTemporary_140437C30("(object array)"); break;
        case 0x1010: text = FormatTemporary_140437C30("(bool array)"); break;
        case 0x1080: text = FormatTemporary_140437C30("(u64 array)"); break;
        case 0x1020: text = FormatTemporary_140437C30("(int array)"); break;
        case 0x1040: text = FormatTemporary_140437C30("(i64 array)"); break;
        case 0x1100: text = FormatTemporary_140437C30("(float array)"); break;
        default: text = FormatTemporary_140437C30("(!!!ERROR!!!)"); break;
        }
        if (text)
        {
            auto* var = g_Cvar_14D40B348->methods->Find(g_Cvar_14D40B348, key);
            if (var)
                var->value.methods->SetString(&var->value, text);
        }
    }
}
} // namespace src_u4

// --- Merged from nt1_run_prediction_large.cpp ---
namespace src_u5 {
// Source Engine networksystem: CL_RunPrediction implementation.

namespace
{
struct EngineState
{
    struct Methods
    {
        void* slots[37];
        bool (*IsPaused)(EngineState*);
    }* methods;
};

struct CommandFrame
{
    byte reserved[0x40];
    int command;
};

struct Prediction
{
    struct Methods
    {
        void* slots[3];
        void (*Update)(Prediction*, bool, int, bool, int, int, int);
        void* reserved[17];
        void (*SkipToCommand)(Prediction*, int);
    }* methods;
};

extern "C" EngineState g_EngineState_141741310;
extern "C" Prediction* g_Prediction;
extern "C" int g_SignonState;
extern "C" bool g_SnapshotPending;
extern "C" bool g_ClientInitialized;
extern "C" int g_DeltaTick;
extern "C" CommandFrame* g_CurrentCommand;
extern "C" CommandFrame* g_PreviousCommand;
extern "C" bool g_SkipPrediction;
extern "C" bool g_HasCommandHistory;
extern "C" float g_ServerTime;
extern "C" float g_PredictionTime;
extern "C" int g_LastAcknowledged;
extern "C" bool g_UpdatePending;
}

// @decomp va=0x1402c3100 symbol=CL_RunPrediction_1402C3100 status=cleaned name=CL_RunPrediction subsys=network
extern "C" DECOMP_NOINLINE void CL_RunPrediction_1402C3100()
{
    if (g_SignonState != 8 || g_SnapshotPending || !g_ClientInitialized ||
        g_EngineState_141741310.methods->IsPaused(&g_EngineState_141741310))
        return;

    const int deltaTick = g_DeltaTick;
    if (deltaTick <= 0)
        return;
    const auto* command = g_CurrentCommand;
    if (!command)
        return;

    if (g_SkipPrediction)
    {
        g_Prediction->methods->SkipToCommand(g_Prediction, command->command);
        return;
    }

    if (!g_HasCommandHistory)
    {
        g_PredictionTime = g_ServerTime;
        return;
    }

    g_Prediction->methods->Update(g_Prediction, g_UpdatePending, deltaTick, true,
        command->command, g_PreviousCommand->command, g_LastAcknowledged);
    g_UpdatePending = false;
}
} // namespace src_u5

// --- Merged from nt1_set_model_group_value_large.cpp ---
namespace src_u6 {
// Source Engine networksystem: SetModelGroupValue implementation.

namespace
{
struct Model;
struct ChildModel
{
    u16 handle;
    byte reserved[0xee];
};

struct ModelGroup
{
    int firstChild;
    byte reserved[0x64];
    const ChildModel* children;
    byte pad[0x10];
    int childCount;
};

struct ModelCache
{
    struct Methods
    {
        void* reserved[13];
        Model* (*GetModel)(ModelCache*, u16, int);
        void* pad[24];
        ModelGroup* (*GetGroup)(ModelCache*, Model*, u16);
    }* methods;
};

struct Model
{
    byte reserved[0xc8];
    int value;
    byte pad[0x8c];
    int hasGroup;
    byte pad2[4];
    u16 group;
};

extern "C" ModelCache* g_ModelCache_14D40B328;
}

// @decomp va=0x14033d790 symbol=SetModelGroupValue_14033D790 status=cleaned name=SetModelGroupValue subsys=network
extern "C" DECOMP_NOINLINE void SetModelGroupValue_14033D790(Model* model, int value)
{
    const int hasGroup = model->hasGroup;
    model->value = value;
    if (!hasGroup)
        return;

    auto* cache = g_ModelCache_14D40B328;
    const auto* group = cache->methods->GetGroup(cache, model, model->group);
    for (int i = group->firstChild; i < group->childCount; ++i)
    {
        const u16 handle = group->children[i].handle;
        auto* cache = g_ModelCache_14D40B328;
        SetModelGroupValue_14033D790(cache->methods->GetModel(cache, handle, 0), value);
    }
}
} // namespace src_u6

// --- Merged from nt1_snapshot_range_large.cpp ---
namespace src_u7 {
// Source Engine networksystem: UpdateSnapshotRange and UpdateSnapshotEntity implementations.

namespace
{
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
struct ClientClass
{
    byte reserved[0x28];
    int id;
};
struct Handle
{
    byte reserved[10];
    u16 serial;
};
struct Entity
{
    struct Methods
    {
        void* slot0;
        Handle* (*GetHandle)(Entity*);
        void* slot2;
        ClientClass* (*GetClass)(Entity*);
    }* methods;
};
struct EntityList
{
    struct Methods
    {
        void* slot0;
        Entity* (*GetEntity)(EntityList*, int);
    }* methods;
};

extern "C" ConVar* g_BatchSize_1418401D8;
extern "C" volatile int g_Count_1670A250C;
extern "C" volatile int g_Tick_1670A2624;
extern "C" void* g_Snapshot_1670A2770;
extern "C" EntityList* g_Entities_14B37BCA8;
extern "C" u16 g_Entries_1670A2780[];
extern "C" volatile bool g_Seen_1670AA780[];
extern "C" int g_State_14B393750[];
extern "C" int g_LastTick_14B3B3760[];
extern "C" int UpdateSnapshot_1402BCE20(void*, int, int, int, bool);
}

// @decomp va=0x1402d7f90 symbol=UpdateSnapshotRange_1402D7F90 status=cleaned name=UpdateSnapshotRange subsys=network
extern "C" DECOMP_NOINLINE void UpdateSnapshotRange_1402D7F90(int start)
{
    int end = start + g_BatchSize_1418401D8->value;
    if (g_Count_1670A250C < end)
        end = g_Count_1670A250C;
    void* snapshot = g_Snapshot_1670A2770;
    for (int i = start; i < end; ++i)
    {
        int tick = g_Tick_1670A2624;
        int index = g_Entries_1670A2780[i];
        Entity* ent = g_Entities_14B37BCA8->methods->GetEntity(g_Entities_14B37BCA8, index);
        if (!ent)
            continue;
        int id = ent->methods->GetClass(ent)->id;
        int serial = ent->methods->GetHandle(ent)->serial;
        if (UpdateSnapshot_1402BCE20(snapshot, index, id, serial, !g_Seen_1670AA780[index]))
        {
            g_Seen_1670AA780[index] = 1;
            if (!g_State_14B393750[index])
                g_State_14B393750[index] = 2;
            g_LastTick_14B3B3760[index] = tick;
        }
    }
}

// @decomp va=0x1402d7ed0 symbol=UpdateSnapshotEntity_1402D7ED0 status=cleaned name=UpdateSnapshotEntity subsys=network
extern "C" DECOMP_NOINLINE void UpdateSnapshotEntity_1402D7ED0(void* snapshot, int index, int tick)
{
    auto* list = g_Entities_14B37BCA8;
    auto* entity = list->methods->GetEntity(list, index);
    if (!entity)
        return;

    const int id = entity->methods->GetClass(entity)->id;
    const int serial = entity->methods->GetHandle(entity)->serial;
    if (UpdateSnapshot_1402BCE20(snapshot, index, id, serial, !g_Seen_1670AA780[index]))
    {
        g_Seen_1670AA780[index] = true;
        if (!g_State_14B393750[index])
            g_State_14B393750[index] = 2;
        g_LastTick_14B3B3760[index] = tick;
    }
}
} // namespace src_u7

// --- Merged from nt1_string_table_callbacks_large.cpp ---
namespace src_u8 {
// Source Engine networksystem: InstallStringTableCallbacks implementation.

namespace
{
struct Table;
using Callback = void (*)(void*, Table*, int, const char*, const void*);

struct Table
{
    struct Methods
    {
        void* reserved;
        const char* (*GetName)(Table*);
        void* pad;
        int (*Count)(Table*);
        void* pad2[6];
        const char* (*GetString)(Table*, int);
        void* pad3[4];
        const void* (*GetUserData)(Table*, int, int*);
        void* pad4[3];
        Callback (*GetCallback)(Table*);
        void* pad5[8];
        void (*SetCallback)(Table*, void*, Callback);
    }* methods;
};

struct Container
{
    struct Methods
    {
        void* reserved[3];
        Table* (*FindTable)(Container*, const char*);
        Table* (*GetTable)(Container*, int);
        int (*Count)(Container*);
    }* methods;
};

struct ClientDll
{
    struct Methods
    {
        void* reserved[48];
        void (*HookStringTable)(ClientDll*, const char*);
    }* methods;
};

struct ClientState
{
    struct Methods
    {
        void* reserved[11];
        void (*SetStringTableContext)(ClientState*, int, void*);
    }* methods;
};

extern "C" Container* g_ClientStringTables;
extern "C" ClientState g_ClientState;
extern "C" ClientDll* g_ClientDLL_14B37C3C0;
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
extern "C" void OnModelPrecache_1402C23D0(void*, Table*, int, const char*, const void*);
extern "C" void OnInstanceBaseline_1401B3280(void*, Table*, int, const char*, const void*);
}

// @decomp va=0x1402c2410 symbol=InstallStringTableCallbacks_1402C2410 status=cleaned name=InstallStringTableCallbacks subsys=network
extern "C" DECOMP_NOINLINE void InstallStringTableCallbacks_1402C2410()
{
    const int tableCount = g_ClientStringTables->methods->Count(g_ClientStringTables);
    for (int i = 0; i < tableCount; ++i)
    {
        auto* table = g_ClientStringTables->methods->GetTable(g_ClientStringTables, i);
        if (!table)
            continue;

        const auto previous = table->methods->GetCallback(table);
        const char* name = table->methods->GetName(table);
        auto* existing = g_ClientStringTables ? g_ClientStringTables->methods->FindTable(g_ClientStringTables, name) : nullptr;
        if (existing)
        {
            if (!Compare_140466D30(name, "modelprecache"))
                existing->methods->SetCallback(existing, nullptr, OnModelPrecache_1402C23D0);
            else if (!Compare_140466D30(name, "instancebaseline"))
                existing->methods->SetCallback(existing, nullptr, OnInstanceBaseline_1401B3280);
            else if (Compare_140466D30(name, "lightstyles") &&
                     Compare_140466D30(name, "userinfo") &&
                     Compare_140466D30(name, "server_query_info"))
                g_ClientDLL_14B37C3C0->methods->HookStringTable(g_ClientDLL_14B37C3C0, name);
        }
        else
        {
            g_ClientDLL_14B37C3C0->methods->HookStringTable(g_ClientDLL_14B37C3C0, name);
        }

        const auto callback = table->methods->GetCallback(table);
        if (!callback || callback == previous)
            continue;

        for (int index = 0; index < table->methods->Count(table); ++index)
        {
            g_ClientState.methods->SetStringTableContext(&g_ClientState, -1, nullptr);
            int size;
            const void* data = table->methods->GetUserData(table, index, &size);
            const char* value = table->methods->GetString(table, index);
            callback(nullptr, table, index, value, data);
        }
    }
}
} // namespace src_u8

// --- Merged from nt1_tile_view_constructor_large.cpp ---
namespace src_u9 {
// Source Engine networksystem: TileViewPanelEx_Construct implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* pad000[38];
        void (*SetVisible)(Panel*, bool);
        void* pad138[15];
        void (*AddActionSignalTarget)(Panel*, Panel*);
    }* methods;
    byte reserved008[0x2a0];
    Panel* scrollBar;
    unsigned selection;
};

using Factory = const char* (*)();

struct MessageMap
{
    byte reserved[0x28];
    MessageMap* base;
    Factory factory;
};

struct AnimationMap
{
    byte reserved[0x20];
    AnimationMap* base;
    Factory factory;
};

struct VariableMap
{
    byte reserved[0x28];
    VariableMap* base;
    byte padding[0x40];
    Factory factory;
};

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        Panel* (*Allocate)(Allocator*, size_t);
    }* methods;
};

static bool g_MessageMapRegistered_1696A9E0B;
static bool g_AnimationMapRegistered_1696A9E19;
static bool g_VariableMapRegistered_1696A9E1B;
static bool g_ScrollMessageRegistered_1696A9E0A;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Panel::Methods g_TileViewPanelVTable_1413403B8;
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);
extern "C" Panel* ScrollBar_Init_1404E39A0(Panel*, Panel*, const char*, bool);
extern "C" const char* sub_1402c3570();
extern "C" void* GetMessages_1404D4770();
extern "C" MessageMap* FindMessages_1404D4190(void*, const char*);
extern "C" void* GetAnimations_140489E10();
extern "C" AnimationMap* FindAnimations_140489AF0(void*, const char*);
extern "C" void* GetVariables_1404D4800();
extern "C" VariableMap* FindVariables_1404D4540(void*, const char*);
extern "C" void ScrollBarSliderMoved_1402CF9D0();
extern "C" void AddMessage_1402227B0(MessageMap*, PanelMessage*);
extern "C" Allocator* GetAllocator_140462930();
}

// @decomp va=0x1402c3580 symbol=TileViewPanelEx_Construct_1402C3580 status=cleaned name=TileViewPanelEx_Construct subsys=network
extern "C" DECOMP_NOINLINE Panel* TileViewPanelEx_Construct_1402C3580(Panel* self, Panel* parent)
{
    Panel_Init_1404C1920(self, parent, "View Panel");
    self->methods = &g_TileViewPanelVTable_1413403B8;

    if (!g_MessageMapRegistered_1696A9E0B)
    {
        g_MessageMapRegistered_1696A9E0B = true;
        auto* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "TileViewPanelEx");
        entry->factory = sub_1402c3570;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }
    if (!g_AnimationMapRegistered_1696A9E19)
    {
        g_AnimationMapRegistered_1696A9E19 = true;
        auto* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "TileViewPanelEx");
        entry->factory = sub_1402c3570;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }
    if (!g_VariableMapRegistered_1696A9E1B)
    {
        g_VariableMapRegistered_1696A9E1B = true;
        auto* entry = FindVariables_1404D4540(GetVariables_1404D4800(), "TileViewPanelEx");
        entry->factory = sub_1402c3570;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }
    if (!g_ScrollMessageRegistered_1696A9E0A)
    {
        g_ScrollMessageRegistered_1696A9E0A = true;
        PanelMethod method{ScrollBarSliderMoved_1402CF9D0, 0, 0, 0};
        auto* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "TileViewPanelEx");
        PanelMessage message;
        message.name = "ScrollBarSliderMoved";
        message.method = method;
        message.count = 0;
        message.type1 = 0;
        message.key1 = nullptr;
        message.type2 = 0;
        message.key2 = nullptr;
        message.index1 = 0;
        message.index2 = 0;
        message.flags = 0;
        AddMessage_1402227B0(entry, &message);
    }

    auto* allocator = g_Allocator_14D40B538;
    self->scrollBar = nullptr;
    self->selection = 0;
    if (!allocator)
    {
        allocator = GetAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    auto* storage = allocator->methods->Allocate(allocator, 0x2c8);
    auto* scrollBar = storage ? ScrollBar_Init_1404E39A0(storage, self, "VerticalScrollBar", true) : nullptr;
    self->scrollBar = scrollBar;
    scrollBar->methods->AddActionSignalTarget(scrollBar, self);
    scrollBar = self->scrollBar;
    scrollBar->methods->SetVisible(scrollBar, true);
    return self;
}
} // namespace src_u9

// --- Merged from nt1_unload_common_map_large.cpp ---
namespace src_u10 {
// Source Engine networksystem: UnloadCommonMap implementation.

namespace
{
struct FileSystem
{
    struct Methods
    {
        void* reserved[83];
        void (*Release)(FileSystem*, void*);
        void* pad[9];
        void (*Unload)(FileSystem*, const char*);
    }* methods;
};

extern "C" void* g_CommonMapHandle;
extern "C" FileSystem* g_FileSystem;
extern "C" float g_MapTransform[12];
extern "C" float g_MapOrigin[4];
extern "C" void* g_MapState;
extern "C" bool g_MapReady;
extern "C" void (*g_ResetMapState)();
extern "C" void FlushMapWork_1403420B0(int);
}

// @decomp va=0x140341650 symbol=UnloadCommonMap_140341650 status=cleaned name=UnloadCommonMap subsys=network
extern "C" DECOMP_NOINLINE void UnloadCommonMap_140341650()
{
    if (!g_CommonMapHandle)
        return;

    g_FileSystem->methods->Release(g_FileSystem, g_CommonMapHandle);
    FlushMapWork_1403420B0(0);
    _mm_storeu_ps(g_MapTransform, _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f));
    _mm_storeu_ps(g_MapTransform + 4, _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
    _mm_storeu_ps(g_MapTransform + 8, _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f));
    _mm_storeu_ps(g_MapTransform + 12, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f));
    _ReadWriteBarrier();
    g_MapState = nullptr;
    g_MapReady = false;
    g_ResetMapState();
    g_FileSystem->methods->Unload(g_FileSystem, "vpk/client_mp_common.bsp");
    FlushMapWork_1403420B0(0);
    g_CommonMapHandle = nullptr;
}
} // namespace src_u10

// --- Merged from nt1_update_profile_large.cpp ---
namespace src_u11 {
// Source Engine networksystem: UpdateProfile implementation.

namespace
{
struct Profile
{
    byte reserved[16];
    u64 uid;
    byte pad[0x44];
    char name[64];
    byte tail[0xec];
};
static_assert(sizeof(Profile) == 0x188, "Profile size");

struct Record
{
    int state;
    bool active;
    Profile profile;
    float lastUpdate;
    byte pad[12];
};
struct Lock { void* value; };

extern "C" bool ParseProfile_140320580(Profile*, void*);
extern "C" int FindSlot_14031C730(Profile*, u64, const char*);
extern "C" double Time_140466C00();
extern "C" Record g_Records_14184CFE8[];
extern "C" Lock g_Lock_14C063640;
extern "C" bool g_Changed_141845E65;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(Lock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(Lock*);
}

// @decomp va=0x140320d90 symbol=UpdateProfile_140320D90 status=cleaned name=UpdateProfile subsys=network
extern "C" DECOMP_NOINLINE void UpdateProfile_140320D90(void* source)
{
    Profile profile;
    if (ParseProfile_140320580(&profile, source))
    {
        int index = FindSlot_14031C730(&profile, profile.uid, profile.name);
        Record& record = g_Records_14184CFE8[index];
        memset(&record.profile, 0, sizeof(profile));
        record.state = 2;
        record.profile = profile;
        record.lastUpdate = float(Time_140466C00());
        record.active = true;
        AcquireSRWLockExclusive(&g_Lock_14C063640);
        g_Changed_141845E65 = true;
        ReleaseSRWLockExclusive(&g_Lock_14C063640);
    }
}
} // namespace src_u11

// --- Merged from nt1_update_snapshot_entities_large.cpp ---
namespace src_u12 {
// Source Engine networksystem: ActivateSnapshotEntities and UpdateSnapshotEntities implementations.

namespace
{
struct SnapshotEntity
{
    struct Methods
    {
        void* reserved[12];
        void (*Activate)(SnapshotEntity*);
        void (*Update)(SnapshotEntity*);
    }* methods;
};

struct EntityList
{
    struct Methods
    {
        void* reserved;
        SnapshotEntity* (*GetEntity)(EntityList*, unsigned);
    }* methods;
};

struct UpdateScope
{
    struct Methods
    {
        void* reserved[51];
        void (*Begin)(UpdateScope*);
        void (*End)(UpdateScope*);
    }* methods;
};

struct UpdateSettings
{
    byte reserved[0x6c];
    unsigned rangeLength;
};

extern "C" UpdateSettings* g_UpdateSettings_141747858;
extern "C" UpdateScope* g_UpdateScope_14B37C3C0;
extern "C" EntityList* g_EntityList_14B37BCA8;
extern "C" int g_State_14B393750[];
extern "C" byte g_Activated_14B38F750[];
}

// @decomp va=0x1402bb5b0 symbol=ActivateSnapshotEntities_1402BB5B0 status=cleaned name=ActivateSnapshotEntities subsys=network
extern "C" DECOMP_NOINLINE void ActivateSnapshotEntities_1402BB5B0()
{
    auto* scope = g_UpdateScope_14B37C3C0;
    scope->methods->Begin(scope);
    for (int index = 0; index < 0x4000; ++index)
    {
        if (g_State_14B393750[index] == 1 && !g_Activated_14B38F750[index])
        {
            auto* list = g_EntityList_14B37BCA8;
            auto* entity = list->methods->GetEntity(list, index);
            entity->methods->Activate(entity);
            g_Activated_14B38F750[index] = 1;
        }
    }
    scope = g_UpdateScope_14B37C3C0;
    scope->methods->End(scope);
}

// @decomp va=0x1402bb640 symbol=UpdateSnapshotEntities_1402BB640 status=cleaned name=UpdateSnapshotEntities subsys=network
extern "C" DECOMP_NOINLINE void UpdateSnapshotEntities_1402BB640(size_t first)
{
    unsigned start = static_cast<unsigned>(first);
    unsigned end = g_UpdateSettings_141747858->rangeLength + start;
    if (end > 0x3fff)
        end = 0x3fff;

    if (start < end)
    {
        auto* state = &g_State_14B393750[start];
        auto index = static_cast<unsigned>(first);
        do
        {
            if (*state)
            {
                auto* list = g_EntityList_14B37BCA8;
                auto* entity = list->methods->GetEntity(list, index);
                entity->methods->Update(entity);
            }
            ++index;
            ++state;
        } while (index < end);
    }
}
} // namespace src_u12
