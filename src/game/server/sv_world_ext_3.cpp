// Consolidated Source Engine decompilation unit.
#include "vscript/script_numeric.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <algorithm>
#include <random>
#include "vscript/script_instance.h"

// --- Merged from sw2_highlight_140D161E0_large.cpp ---
namespace src_u0 {
// Server script get highlight.

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_HighlightError_141433EF0[];

// @decomp va=0x140d161e0 symbol=Script_GetHighlight_140D161E0 status=cleaned name=Script_GetHighlight subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_GetHighlight_140D161E0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (unsigned(index) <= 7)
        value = ((reinterpret_cast<volatile unsigned*>(static_cast<u8*>(entity) + 0x1e0)[index] >> 8) & 255);
    else
    {
        ScriptError_1408DDB70(g_HighlightError_141433EF0, 8, index);
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}
} // namespace src_u0

// --- Merged from sw2_highlight_140D162D0_large.cpp ---
namespace src_u1 {
// Server script get highlight.

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_HighlightError_141433EF0[];

// @decomp va=0x140d162d0 symbol=Script_GetHighlight_140D162D0 status=cleaned name=Script_GetHighlight subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_GetHighlight_140D162D0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (unsigned(index) <= 7)
        value = (reinterpret_cast<unsigned*>(static_cast<u8*>(entity) + 0x1e0)[index] & 255);
    else
    {
        ScriptError_1408DDB70(g_HighlightError_141433EF0, 8, index);
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}
} // namespace src_u1

// --- Merged from sw2_highlight_vector_large.cpp ---
namespace src_u2 {
// Server script get highlight.

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_HighlightError_141433EF0[];

// @decomp va=0x140d15fb0 symbol=Script_GetHighlight_140D15FB0 status=cleaned name=Script_GetHighlight subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_GetHighlight_140D15FB0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& param = vm->args[2];
    int slot = param.type == 0x05000002 ? param.integer : int(param.number);
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    struct Vector { float x, y, z; };
    Vector value;
    if (unsigned(index) <= 7)
        value = reinterpret_cast<Vector*>(static_cast<u8*>(entity) + 0x120)[index * 2 + slot];
    else
    {
        ScriptError_1408DDB70(g_HighlightError_141433EF0, 8, index);
        value.y = value.x = value.z = 0.0f;
    }
    Value result;
    result.type = 0x40000;
    float* data = reinterpret_cast<float*>(&result);
    data[1] = value.x;
    data[2] = value.y;
    data[3] = value.z;
    return Push(vm, result);
}
} // namespace src_u2

// --- Merged from sw2_index_insert_large.cpp ---
namespace src_u3 {
// Server insert server index.

namespace ServerIndexTree
{
struct Node
{
    u16 left, right, parent, color;
    u64 item;
};
struct Tree
{
    bool (*less)(const u64&, const u64&);
    Node* nodes;
    byte capacity;
    byte pad[15];
    u16 root, count, free, last;
};
extern Node* At_140D280E0(Tree*, u16);
extern u16 Allocate_1402242E0(Tree*);
extern void Balance_140D28FF0(Tree*, u16);
}
using namespace ServerIndexTree;

// @decomp va=0x140d10620 symbol=InsertServerIndex_140D10620 status=cleaned name=InsertServerIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 InsertServerIndex_140D10620(Tree* self, const u64& key)
{
    u16 parent = 0xffff;
    u16 i = self->root;
    bool left = false;
    while (i != 0xffff)
    {
        parent = i;
        if (self->less(key, self->nodes[i].item))
        {
            i = At_140D280E0(self, i)->left;
            left = true;
        }
        else
        {
            i = At_140D280E0(self, i)->right;
            left = false;
        }
    }
    i = Allocate_1402242E0(self);
    auto& node = self->nodes[i];
    node.parent = parent;
    node.left = node.right = 0xffff;
    node.color = 0;
    if (parent != 0xffff)
    {
        if (left)
            self->nodes[parent].left = i;
        else
            self->nodes[parent].right = i;
    }
    else
        self->root = i;
    Balance_140D28FF0(self, i);
    ++self->count;
    self->nodes[i].item = key;
    return i;
}
} // namespace src_u3

// --- Merged from sw2_link_entities_large.cpp ---
namespace src_u4 {
// Server link entities.

namespace
{
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* g_Globals_14D4EC368;

struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0xac0 - 0x5a];
    unsigned outgoing, incoming;

    FORCEINLINE void Changed()
    {
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
    }
    FORCEINLINE int Id() const { return index != -1 ? index : 0; }
};
extern "C" bool IsLinked_140B61670(Entity*, Entity*);
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" unsigned AllocateLink_140D0AD70();
extern "C" void SetNext_140D0B070(unsigned, unsigned);
extern "C" void SetTarget_140D0B0F0(unsigned, Entity*);

static FORCEINLINE void Append(unsigned& first, Entity* target)
{
    unsigned handle = AllocateLink_140D0AD70();
    SetNext_140D0B070(handle, first);
    SetTarget_140D0B0F0(handle, target);
    first = handle;
}
}

// @decomp va=0x140d0a240 symbol=LinkEntities_140D0A240 status=cleaned name=LinkEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE void LinkEntities_140D0A240(Entity* self, Entity* other)
{
    if (IsLinked_140B61670(self, other))
    {
        Report_1408DDB70("Entity %d is trying to link to an entity %d, which it is already linked to.\n", self->Id(), other->Id());
        return;
    }
    self->Changed();
    Append(self->outgoing, other);
    other->Changed();
    Append(other->incoming, self);
}
} // namespace src_u4

// --- Merged from sw2_node_data_slots_large.cpp ---
namespace src_u5 {
// Server script node data slots.

namespace
{
using namespace ScriptNumeric;
struct Node
{
    float x, y, z;
    u32 bits[2];
};
struct Network
{
    byte pad[0x1048];
    Node* nodes;
    int count;
};
extern Network* network_14D4ECF30;
extern void Error_1408DDB70(const char*, ...);
extern void NewArray_141062040(VM*, int);
extern void PushInt_141061C70(VM*, int);
extern void Append_1410621F0(VM*, int);

static FORCEINLINE int ReadInt(const Value& arg)
{
    int value;
    if (arg.type & 0x04000000)
        value = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return value;
}
}

// @decomp va=0x140cb5690 symbol=ScriptNodeDataSlots_140CB5690 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptNodeDataSlots_140CB5690(VM* vm)
{
    if (!network_14D4ECF30)
    {
        Error_1408DDB70("AIN is not loaded yet");
        return 0;
    }
    if (vm->top - *reinterpret_cast<int*>(vm->pad + 0x54) != 4)
    {
        Error_1408DDB70("Expected 3 parameter");
        return 0;
    }
    int index = ReadInt(vm->args[1]);
    if (index < 0 || index >= network_14D4ECF30->count)
    {
        Error_1408DDB70("%d is not a valid index into the array of AI Script Nodes. Must be in interval [ 0, %d )",
                       index, network_14D4ECF30->count);
        return 0;
    }
    Node& node = network_14D4ECF30->nodes[index];
    int start = ReadInt(vm->args[2]);
    int count = ReadInt(vm->args[3]);
    int end = start + count;
    if (unsigned(start) <= 63)
    {
        if (unsigned(end) <= 64)
        {
            NewArray_141062040(vm, 0);
            for (int i = start; i < end; ++i)
            {
                if (node.bits[i >> 5] & (1u << (i & 31)))
                {
                    PushInt_141061C70(vm, i);
                    Append_1410621F0(vm, -2);
                }
            }
            return 1;
        }
        Error_1408DDB70("dataSlotsCount(%d) out of valid range from dataSlotsStart(%d). Must be in interval [ 0, %d )",
                       count, start, 64);
        return 0;
    }
    Error_1408DDB70("dataSlotStart(%d) is not a valid index. Must be in interval [ 0, %d )", start, 64);
    return 0;
}
} // namespace src_u5

// --- Merged from sw2_query_140D1E280_large.cpp ---
namespace src_u6 {
// Server server query.

using namespace ScriptNumeric;
extern "C" int Query_140CDFB00(void*, const void*);

// @decomp va=0x140d1e280 symbol=Server_Query_140D1E280 status=cleaned name=Server_Query subsys=server_and_world
extern "C" DECOMP_NOINLINE int Server_Query_140D1E280(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto arg = reinterpret_cast<u8*>(&vm->args[1]) + 4;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = Query_140CDFB00(receiver, arg);
    return Push(vm, result);
}
} // namespace src_u6

// --- Merged from sw2_query_140D23DE0_large.cpp ---
namespace src_u7 {
// Server server query.

using namespace ScriptNumeric;
extern "C" int Query_140B4F7B0(void*, int, const char*);

// @decomp va=0x140d23de0 symbol=Server_Query_140D23DE0 status=cleaned name=Server_Query subsys=server_and_world
extern "C" DECOMP_NOINLINE int Server_Query_140D23DE0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const char* key = vm->args[2].stringObject + 0x40;
    Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = Query_140B4F7B0(receiver, index, key);
    return Push(vm, result);
}
} // namespace src_u7

// --- Merged from sw2_query_140D24A50_large.cpp ---
namespace src_u8 {
// Server server query.

using namespace ScriptNumeric;
struct Methods { void* pad[54]; int (*query)(void*, const char*); };

// @decomp va=0x140d24a50 symbol=Server_Query_140D24A50 status=cleaned name=Server_Query subsys=server_and_world
extern "C" DECOMP_NOINLINE int Server_Query_140D24A50(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto arg = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = (*static_cast<Methods**>(receiver))->query(receiver, arg);
    return Push(vm, result);
}
} // namespace src_u8

// --- Merged from sw2_queue_animated_large.cpp ---
namespace src_u9 {
// Server queue animating.

namespace
{
struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();
static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool growFirst>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            if (growFirst)
                _addcarry_u64(0, nGrowSize - (nNewSize - 1) % nGrowSize, nNewSize - 1, &result);
            else
            {
                s64 base = nNewSize - 1;
                _addcarry_u64(0, base - _mm_cvtsi128_si64(_mm_cvtsi64_si128(base)) % nGrowSize, nGrowSize, &result);
            }
            nAllocationCount = result;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    template<bool growFirst>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        u64 requested;
        _addcarry_u64(0, m_nAllocCount, _mm_cvtsi128_si64(_mm_cvtsi64_si128(nAllocationRequested)), &requested);
        nAllocationRequested = requested;
        s64 nNew = CalcNewAllocCount<growFirst>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity<growFirst>(nAllocationRequested - m_nAllocCount);
        m_nSize += num;
    }

};

struct Animating { byte pad[0xb10]; byte queued; byte processed; };
extern "C" CUtlVector<Animating*> g_Queue_1423A2F20;
}

// @decomp va=0x140cccca0 symbol=QueueAnimating_140CCCCA0 status=cleaned name=QueueAnimating subsys=server_and_world
extern "C" DECOMP_NOINLINE void QueueAnimating_140CCCCA0(Animating* self)
{
    if (!self->queued)
    {
        int index = g_Queue_1423A2F20.m_nSize;
        g_Queue_1423A2F20.GrowVector<false>();
        g_Queue_1423A2F20.m_pMemory[index] = self;
        self->queued = true;
        self->processed = false;
    }
}
} // namespace src_u9

// --- Merged from sw2_random_candidates_large.cpp ---
namespace src_u10 {
// Server collect random entities.

namespace ScriptEntityList
{
using namespace ScriptBinding;
struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};

extern "C" EntityList g_candidates_165C4EBD0;

struct RandomStream
{
    struct Methods
    {
        void* reserved[3];
        int (*RandomInt)(RandomStream*, int, int);
    }* methods;
};
extern "C" RandomStream g_random_14241D000;
struct AscendingB10
{
    AscendingB10() {}
    bool operator()(const u8* a, const u8* b) const
    {
        return *reinterpret_cast<const float*>(a + 0xb10) < *reinterpret_cast<const float*>(b + 0xb10);
    }
};

extern "C" void Sort_140D27910(u8**, u8**, ptrdiff_t, AscendingB10);
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Append(VM* vm, u8* entity)
{
    Value* instance = GetInstance_140B5EB70(entity);
    if (!instance)
        return;
    Value value = *instance;
    RefCounted* object = value.object;
    u32 refs = value.type & 0x08000000;
    if (refs)
        ++object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    if (refs)
        ++object->refs;
    ReplaceSlot(*reinterpret_cast<Value*>(address), value);
    if (refs)
    {
        _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
        if (!object->refs)
            object->Release();
    }
    Append_1410621F0(vm, -2);
}
}
using namespace ScriptEntityList;

// @decomp va=0x140cb8130 symbol=CollectRandomEntities_140CB8130 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int CollectRandomEntities_140CB8130(VM* vm)
{
    {
        u8** first = g_candidates_165C4EBD0.items;
        int count = g_candidates_165C4EBD0.count;
        Sort_140D27910(first, first + count, count, AscendingB10{});
        int limit = int(count / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(float(
            g_random_14241D000.methods->RandomInt(&g_random_14241D000, 1, count))))));
        std::shuffle(first, first + limit, std::mt19937(std::random_device{}()));
    }

    NewArray_141062040(vm, 0);
    int total = g_candidates_165C4EBD0.count;
    for (int i = 0; i < total; ++i)
    {
        u8* entity = g_candidates_165C4EBD0.items[i];
        if (!entity[0xb14])
            Append(vm, entity);
    }
    return 1;
}
} // namespace src_u10

// --- Merged from sw2_release_entry_large.cpp ---
namespace src_u11 {
// Server release entry.

namespace
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
static IMemAlloc* g_pMemAlloc;
}
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

struct Entry
{
    byte pad[0x308];
    void* first;
    void* second;
    byte gap[8];
    int index;
    byte tail[12];
};
extern Entry* g_Entries_14D4EBF50[];
extern "C" void Delete_14117FCF0(Entry*, size_t);

static FORCEINLINE void Release(void* ptr)
{
    MemAlloc()->Free(ptr);
}

// @decomp va=0x140cbe870 symbol=ReleaseEntry_140CBE870 status=cleaned name=ReleaseEntry subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReleaseEntry_140CBE870(Entry* self)
{
    Release(self->first);
    self->first = nullptr;
    Release(self->second);
    self->second = nullptr;
    int index = self->index;
    Delete_14117FCF0(self, sizeof(*self));
    g_Entries_14D4EBF50[index] = nullptr;
}
} // namespace src_u11

// --- Merged from sw2_remove_listener_large.cpp ---
namespace src_u12 {
// Server CEntityListSystem helper: remove entity listener.

namespace
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
static IMemAlloc* g_pMemAlloc;
}
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

namespace
{
template<class T>
struct Vector
{
    T* data;
    s64 capacity;
    s64 grow;
    int count;
};
struct Listener
{
    void* vtable;
    Vector<void*> entities;
};
extern "C" Listener g_Listener_1423C9FD8;
extern "C" Vector<Listener*> g_Listeners_14279F208;
extern "C" void* Move_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140d38230 symbol=RemoveEntityListener_140D38230 status=cleaned name=CEntityListSystem::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RemoveEntityListener_140D38230(void*)
{
    auto& list = g_Listeners_14279F208;
    int found = -1;
    for (int i = 0; i < list.count; ++i)
    {
        if (list.data[i] == &g_Listener_1423C9FD8)
        {
            found = i;
            break;
        }
    }
    if (found != -1)
    {
        s64 tail = list.count - found - 1;
        if (tail > 0)
            Move_14119E100(list.data + found, list.data + (found + 1), tail * sizeof(Listener*));
        --list.count;
    }
    auto& entities = g_Listener_1423C9FD8.entities;
    entities.count = 0;
    if (entities.grow >= 0)
    {
        if (entities.data)
        {
            MemAlloc()->Free(entities.data);
            entities.data = nullptr;
        }
        entities.capacity = 0;
    }
}
} // namespace src_u12

// --- Merged from sw2_reset_list_large.cpp ---
namespace src_u13 {
// Server CEntityListSystem helper: reset entity list.

namespace
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
static IMemAlloc* g_pMemAlloc;
}
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

namespace
{
template<class T>
struct Vector
{
    T* data;
    s64 capacity;
    s64 grow;
    int count;
};
struct Listener
{
    void* vtable;
    Vector<void*> entities;
};
extern "C" Listener g_Listener_14239EB78;
extern "C" Vector<Listener*> g_Listeners_14279F208;
extern "C" void* Move_14119E100(void*, const void*, size_t);
}


struct ResetHook
{
    virtual void Reserved() = 0;
    virtual void Reset() = 0;
    ResetHook* next;
};
extern "C" ResetHook* g_Head_14D4ECC08;
extern "C" Vector<void*> g_Entities_165C56230;
extern "C" Listener g_Listener_1423A8840;
extern "C" void Reset_140D36900();

static FORCEINLINE void RemoveListener(Listener* listener)
{
    auto& list = g_Listeners_14279F208;
    int found = -1;
    for (int i = 0; i < list.count; ++i)
    {
        if (list.data[i] == listener)
        {
            found = i;
            break;
        }
    }
    if (found != -1)
    {
        s64 tail = list.count - found - 1;
        if (tail > 0)
            Move_14119E100(list.data + found, list.data + (found + 1), tail * sizeof(Listener*));
        --list.count;
    }
}

static FORCEINLINE void Purge(Vector<void*>& entities)
{
    entities.count = 0;
    if (entities.grow >= 0)
    {
        if (entities.data)
        {
            MemAlloc()->Free(entities.data);
            entities.data = nullptr;
        }
        entities.capacity = 0;
    }
}

// @decomp va=0x140d38310 symbol=ResetEntityList_140D38310 status=cleaned name=CEntityListSystem::vfunc_7 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetEntityList_140D38310(void*)
{
    RemoveListener(&g_Listener_14239EB78);
    Purge(g_Listener_14239EB78.entities);
    Purge(g_Entities_165C56230);
    RemoveListener(&g_Listener_1423A8840);
    Reset_140D36900();
    for (auto hook = g_Head_14D4ECC08; hook; hook = hook->next)
        hook->Reset();
}
} // namespace src_u13

// --- Merged from sw2_restore_sequence_large.cpp ---
namespace src_u14 {
// Server restore sequence.

namespace
{
struct Sequence { void* reserved; void* data; void* extra; };
struct VirtualModel { void* reserved; Sequence* sequences; byte pad[0x10]; int count; };
struct Header { byte pad[0xc0]; int count; };
struct Studio { void* reserved; Header* header; VirtualModel* model; };
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Target { byte pad[0x328]; int id; };
struct Entity
{
    struct Methods
    {
        void* reserved[0x910 / 8];
        void (*Refresh)(Entity*);
    } *methods;
    byte pad[0x58 - 8];
    short index;
    byte gap[0xde - 0x5a];
    short model;
    byte pad2[0x55c - 0xe0];
    int state;
    byte pad3[0xcdc - 0x560];
    int saved;
    byte pad4[0xdd0 - 0xce0];
    Target* target;
    int targetId;
    byte pad5[0xfd8 - 0xddc];
    Studio* studio;
    int sequence;
    int unused;
    int sequenceModel;
};
struct Changes { byte pad[0x40]; volatile short flags[1]; };
struct Globals { byte pad[0x78]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
extern "C" ModelInfo* g_models_14D4EC360;
extern "C" Target* g_targets_14D4EBF50[];
extern "C" void BaseRefresh_140CF9FD0(Entity*);
extern "C" void* GetModel_140B38A40(Entity*);
extern "C" void LockStudio_140B4F170(Entity*);
extern "C" void Invalidate_140B5DFD0(Entity*, int);

static FORCEINLINE bool Valid(Studio* studio, int sequence)
{
    if (!studio || !studio->header || sequence < 0)
        return false;
    VirtualModel* model = studio->model;
    if (!model)
        return sequence < studio->header->count;
    if (sequence >= model->count)
        return false;
    return model->sequences[sequence].data != nullptr;
}

static FORCEINLINE void Assign(Entity* self, int& field, int value)
{
    if (field != value)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
        field = value;
    }
}

static FORCEINLINE int FindTarget(int id)
{
    for (int i = 0; i < 128; ++i)
        if (g_targets_14D4EBF50[i] && g_targets_14D4EBF50[i]->id == id)
            return i;
    return -1;
}
}

// @decomp va=0x140cc5200 symbol=RestoreSequence_140CC5200 status=cleaned name=RestoreSequence subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreSequence_140CC5200(Entity* self)
{
    BaseRefresh_140CF9FD0(self);
    int sequence = self->sequence;
    if (sequence != -1 && GetModel_140B38A40(self))
    {
        if (!self->studio && g_models_14D4EC360->GetModel(self->model))
            LockStudio_140B4F170(self);
        if (!Valid(self->studio, sequence))
        {
            Invalidate_140B5DFD0(self, 32);
            Assign(self, self->sequence, 0);
            Assign(self, self->sequenceModel, self->model);
        }
    }
    self->saved = self->state;
    self->methods->Refresh(self);
    if (self->targetId)
    {
        int index = FindTarget(self->targetId);
        self->target = index < 0 ? nullptr : g_targets_14D4EBF50[index];
    }
}
} // namespace src_u14

// --- Merged from sw2_script_give_weapon_large.cpp ---
namespace src_u15 {
// Server script give weapon.

namespace
{
using namespace ScriptBinding;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE const char* Name(VM* vm, int index)
{
    const char* result = nullptr;
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
    }
    else
        result = arg.stringObject + 0x40;
    return result;
}
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

struct Server { byte pad[0x18]; int type; };
struct Weapon;
struct WeaponInfo;
struct Entity;
extern Server* server_14D4EA680;
extern WeaponInfo* Lookup_140C72F60(const char*);
extern bool Mods_140C77A30(VM*, int, WeaponInfo*, unsigned*);
extern Weapon* Give_140CD9740(Entity*, void*, byte, const char*, bool, bool, bool, unsigned);
extern Value* Instance_140B5EB70(Weapon*);
extern void Push_141065150(VM*, const Value*);

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<int*>(vm->pad + 0x54);
}
}

// @decomp va=0x140cd94d0 symbol=ScriptGiveWeapon_140CD94D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE Weapon* ScriptGiveWeapon_140CD94D0(Entity* self, VM* vm, void* context)
{
    const char* name = Name(vm, 1);
    WeaponInfo* info = Lookup_140C72F60(name);
    if (!info)
    {
        Error_1408DDB70("Couldn't find weapon info for classname '%s'.", name);
        return nullptr;
    }
    int index = -1;
    const Value& arg = vm->args[2];
    if (arg.type & 0x04000000)
        index = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    if (index != -2 && unsigned(index) >= 9)
    {
        Error_1408DDB70("Invalid weapon inventory slot index '%d' for weapon %s.", index, name);
        return nullptr;
    }
    unsigned mods = 0;
    if (Count(vm) >= 4)
    {
        if (vm->args[3].type != 0x08000040)
        {
            Error_1408DDB70("Argument must be array of mod names.");
            return nullptr;
        }
        if (!Mods_140C77A30(vm, 4, info, &mods))
            Error_1408DDB70("Error calculating bitfield for mods on weapon '%s'. See console log for details.", name);
    }

    int active = 1;
    if (Count(vm) >= 5 && vm->args[4].type == 0x01000008)
        active = vm->args[4].integer;
    Weapon* weapon = Give_140CD9740(self, context, byte(index), name, false, false, active != 0, mods);
    if (!weapon && server_14D4EA680->type == 0x01000001)
        Error_1408DDB70("Couldn't give weapon named '%s'", name);
    Value* instance = weapon ? Instance_140B5EB70(weapon) : nullptr;
    if (instance)
    {
        alignas(16) Value copy = *instance;
        Push_141065150(vm, &copy);
    }
    else
        PushNull(vm);
    return weapon;
}
} // namespace src_u15

// --- Merged from sw2_studio_140D23990_large.cpp ---
namespace src_u16 {
// Server VScript binding for studio query.

namespace ServerStudio
{
using namespace ScriptNumeric;
struct Header
{
    u8 pad[0x9c];
    int flags;
    u8 reserved[0x44];
    int count;
};
struct Studio
{
    void* methods;
    Header* hdr;
};
struct Entity
{
    u8 pad[0xde];
    short modelIndex;
    u8 base[0xfd8 - 0xe0];
    Studio* studio;
};
struct ModelInfo
{
    virtual void Unused() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" void LoadStudio_140B4F170(Entity*);
extern "C" void PushBool_141061CD0(VM*, int);
}
using namespace ServerStudio;

// @decomp va=0x140d23990 symbol=SQ_StudioQuery_140D23990 status=cleaned name=SQ_StudioQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_StudioQuery_140D23990(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Entity* entity = static_cast<Entity*>(receiver);
    if (!entity->studio && g_ModelInfo_14D4EC360->GetModel(entity->modelIndex))
        LoadStudio_140B4F170(entity);
    Studio* studio = entity->studio;
    int count = 1;
    PushBool_141061CD0(vm, studio && studio->hdr && (studio->hdr->flags & 8));
    SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        SQ_HandleError_141055B50(shared->errorHandler, vm);
        count = -1;
    }
    return count;
}
} // namespace src_u16

// --- Merged from sw2_switching_large.cpp ---
namespace src_u17 {
// Server script query.

using namespace ScriptNumeric;
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" void ReportError_1408DDB70(const char*, ...);
struct WeaponState { byte pad[0x16d8]; byte pending[2]; };

// @decomp va=0x140d20400 symbol=ScriptQuery_140D20400 status=cleaned name=ScriptQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptQuery_140D20400(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto& arg = vm->args[1];
    int slot = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int status = 1;
    int result;
    if (unsigned(slot) >= 3)
    {
        ReportError_1408DDB70("IsSwitching: Invalid weapon slot specified: %d", slot);
        result = 0;
    }
    else if (unsigned(slot) < 2 && static_cast<WeaponState*>(receiver)->pending[slot] != 0xff)
        result = status;
    else
        result = 0;
    PushBool_141061CD0(vm, result);
    SharedState* shared = vm->shared;
    if (shared->hasError)
    {
        SQ_HandleError_141055B50(shared->errorHandler, vm);
        status = -1;
    }
    return status;
}
} // namespace src_u17

// --- Merged from sw2_toggle_overlays_large.cpp ---
namespace src_u18 {
// Server toggle entity overlays.

namespace
{
struct Point { float x, y, z; };
struct Entity
{
    void* methods;
    int handle;
    byte pad[0x230 - 12];
    unsigned flags;
    byte gap[0x450 - 0x234];
    Point origin;
    byte gap2[0x5e0 - 0x45c];
    int overlays;
    byte gap3[0x6300 - 0x5e4];
    int state;
};
struct Command { int reserved, count; byte gap[0x410 - 8]; const char* args[64]; };
extern int client_14D4ECBF4;
extern void CalcPosition_140D00790(Entity*);

struct Entry
{
    Entity* entity;
    byte reserved[16];
    Entry* next;
    byte pad[16];
};
struct Slots { byte pad[0x3c040]; Entity* items[1]; };
struct Globals { byte pad[0x34]; int maxClients; byte gap[0x78 - 0x38]; Slots* slots; };
struct Context { byte pad[0x6c]; int index; };
extern "C" Context* g_context_1423A0E98;
extern "C" Globals* g_server_14D4EC368;
extern "C" Entry g_Entries_14241F1A8[];
extern "C" Entry* g_First_14271F1A8;
extern "C" int ParseInt_1411ADD80(const char*);

static FORCEINLINE Entity* Next(Entity* previous)
{
    Entry* entry;
    if (!previous)
        entry = g_First_14271F1A8;
    else
    {
        unsigned index = previous->handle == -1 ? 0xffffu : previous->handle & 0xffffu;
        entry = &g_Entries_14241F1A8[index];
        if (!entry)
            return nullptr;
        entry = entry->next;
    }
    return entry ? entry->entity : nullptr;
}

static FORCEINLINE Entity* Player(int index)
{
    Entity* current = nullptr;
    if (index > 0 && index <= g_server_14D4EC368->maxClients)
    {
        if (short(index) != -1)
            current = g_server_14D4EC368->slots->items[short(index)];
        if (!current || current->state == 2)
            current = nullptr;
    }
    return current;
}

static FORCEINLINE const Point& Origin(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcPosition_140D00790(entity);
    return entity->origin;
}
}

// @decomp va=0x140cfde40 symbol=ToggleEntityOverlays_140CFDE40 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ToggleEntityOverlays_140CFDE40(const Command& args)
{
    Point center = Origin(Player(client_14D4ECBF4 + 1));
    int radius = g_context_1423A0E98->index;
    int limit = radius * radius;
    const char* value = args.count > 1 ? args.args[1] : "";
    if (value)
    {
        int requested = ParseInt_1411ADD80(value);
        if (requested)
            limit = requested * requested;
    }
    Entity* entity = nullptr;
    while ((entity = Next(entity)) != nullptr)
    {
        const Point& pos = Origin(entity);
        float dx = pos.x - center.x;
        float dy = pos.y - center.y;
        float dz = pos.z - center.z;
        if (dx * dx + dy * dy + dz * dz > limit)
            continue;
        entity->overlays ^= 1;
    }
}
} // namespace src_u18

// --- Merged from sw2_unlink_entities_large.cpp ---
namespace src_u19 {
// Server unlink entities.

namespace
{
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* g_Globals_14D4EC368;

struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0xac0 - 0x5a];
    unsigned outgoing, incoming;

    FORCEINLINE void Changed()
    {
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
    }
    FORCEINLINE int Id() const { return index != -1 ? index : 0; }
};
extern "C" bool IsLinked_140B61670(Entity*, Entity*);
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" bool Remove_140D0B180(unsigned*, Entity*);
}

// @decomp va=0x140d0a340 symbol=UnlinkEntities_140D0A340 status=cleaned name=UnlinkEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE void UnlinkEntities_140D0A340(Entity* self, Entity* other)
{
    if (IsLinked_140B61670(self, other))
    {
        auto* outgoing = &self->outgoing;
        self->Changed();
        Remove_140D0B180(outgoing, other);
        auto* incoming = &other->incoming;
        other->Changed();
        Remove_140D0B180(incoming, self);
    }
    else
    {
        Report_1408DDB70("Entity %d is trying to unlink from entity %d, but no link exists.\n", self->Id(), other->Id());
    }
}
} // namespace src_u19

// --- Merged from sw2_weapon_state_large.cpp ---
namespace src_u20 {
// Server reset weapon state.

namespace
{
struct Weapon
{
    byte pad[0x58];
    short index;
    byte reserved[0x1224 - 0x5a];
    int clip, stockpile, state;
    byte reserved2[0x1ac8 - 0x1230];
    int initialClip, initialStockpile;
    byte reserved3[0x1b08 - 0x1ad0];
    int initialState;

    FORCEINLINE void Changed();
};

struct Slot
{
    Weapon* weapon;
    unsigned serial;
    byte reserved[36];
};

struct Globals
{
    byte reserved[0x78];
    short* flags;
};

struct Character
{
    byte reserved[0x1690];
    unsigned weapons[9];
    unsigned offhands[6];
};

extern "C" Globals* g_Globals_14D4EC368;
extern "C" Slot g_Entities_14241F1A8[];

FORCEINLINE void Weapon::Changed()
{
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

static FORCEINLINE void Reset(unsigned handle)
{
    if (handle == 0xffffffff)
        return;
    Slot& slot = g_Entities_14241F1A8[static_cast<u16>(handle)];
    if (slot.serial != handle >> 16)
        return;
    Weapon* w = slot.weapon;
    if (!w)
        return;
    int stockpile = w->initialStockpile <= 0 ? 0 : w->initialStockpile;
    if (w->stockpile != stockpile)
    {
        w->Changed();
        w->stockpile = stockpile;
    }
    int clip = w->initialClip > 0 ? w->initialClip : 0;
    if (w->clip != clip)
    {
        w->Changed();
        w->clip = clip;
    }
    if (w->state != w->initialState)
    {
        w->Changed();
        w->state = w->initialState;
    }
}
}

// @decomp va=0x140cdba20 symbol=ResetWeaponState_140CDBA20 status=cleaned name=ResetWeaponState subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetWeaponState_140CDBA20(Character* player)
{
    for (int i = 0; i < 9; ++i)
        Reset(player->weapons[i]);
    for (int i = 0; i < 6; ++i)
        Reset(player->offhands[i]);
}
} // namespace src_u20

// --- Merged from sw2_windowpane_spawn_large.cpp ---
namespace src_u21 {
// Server CWindowPane window pane spawn.

namespace
{
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* g_Globals_14D4EC368;

struct WindowPane;
struct Methods
{
    void* slots[24];
    void (*precache)(WindowPane*);
    void* gap[0x6f8 / 8 - 25];
    void (*changed)(WindowPane*, unsigned*);
};
struct WindowPane
{
    Methods* methods;
    byte pad[0x58 - 8];
    short index;
    byte gap[0x234 - 0x5a];
    unsigned flags;
    byte base[0x328 - 0x238];
    byte collision[0x3a4 - 0x328];
    int group;
    byte reserved[0x4a4 - 0x3a8];
    byte state;
    byte reserved2[3];
    int field;

    template<class T>
    FORCEINLINE void Set(T& target, const T& value)
    {
        if (target != value)
        {
            if (index != -1)
                _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
            target = value;
        }
    }
};
extern "C" void SetSolid_140B72690(void*, int);
extern "C" void SetMoveType_140CFA4A0(WindowPane*, int, int);
extern "C" void SetModel_140B61AB0(WindowPane*, const char*);
}

// @decomp va=0x140d4d9a0 symbol=WindowPaneSpawn_140D4D9A0 status=cleaned name=CWindowPane::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void WindowPaneSpawn_140D4D9A0(WindowPane* self)
{
    self->methods->precache(self);
    SetSolid_140B72690(self->collision, 0);
    SetMoveType_140CFA4A0(self, 5, 0);
    self->Set(self->state, byte(2));
    unsigned flags = self->flags | 0x800;
    if (self->flags != flags)
    {
        self->methods->changed(self, &self->flags);
        self->flags = flags;
    }
    self->Set(self->field, 0);
    self->Set(self->group, 7);
    SetModel_140B61AB0(self, "models/gibs/glass_shard01.mdl");
}
} // namespace src_u21

// --- Merged from sw3_activate_large.cpp ---
namespace src_u22 {
// Server activate player.
namespace PlayerActivation
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x5c]; int mode; int unused; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Engine
{
    struct Methods
    {
        void* pad[26];
        void (*Command)(Engine*, int, const char*);
        void* gap[35];
        bool (*Check)(Engine*, int);
    };
    Methods* methods;
};
struct Player
{
    char pad[0x38];
    void (*think)(Player*);
    char gap[0x18];
    short index;
    char gap2[0x6bdc - 0x5a];
    float start, last;
    char gap3[0x6c20 - 0x6be4];
    __int64 state;
    bool pending;
    float time;
    char gap4[0x6e39 - 0x6c30];
    bool active;
    char gap5[0x7224 - 0x6e3a];
    float activation;
    char gap6[0x7a78 - 0x7228];
    __int64 extra;
};
struct Argument { void* object; unsigned unused, type; };
extern Engine* engine_14D4EC388;
extern void Think_140DD86E0(Player*);
extern void SetNextThink_140B5CEC0(Player*, float, const char*);
extern int Format_14047CBE0(char*, int, const char*, ...);
extern void Activate_140E43750(Globals*, Player*);
extern void* g_Single_141729788;
extern void* g_Multi_1417294C8;
extern void* g_VM_14D4EA680;
extern void* GetInstance_140B5EB70(Player*);
extern void Run_141055BF0(void*, void*, Argument*, int, void*, void*);
extern void Finish_140D640E0();
inline bool Check(Player* self)
{
    return engine_14D4EC388->methods->Check(engine_14D4EC388, self->index - 1);
}
inline void Run(void*& script, Player* self)
{
    if (script)
    {
        Argument arg;
        arg.object = GetInstance_140B5EB70(self);
        arg.type = 0x230000;
        Run_141055BF0(g_VM_14D4EA680, script, &arg, 1, nullptr, nullptr);
    }
}
}
using namespace PlayerActivation;

// @decomp va=0x140dd81c0 symbol=ActivatePlayer status=cleaned name=ActivatePlayer subsys=server_and_world
extern "C" void ActivatePlayer(Player* self, bool stopVideos)
{
    if (self->state)
    {
        if (self->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[self->index], 0x200);
        self->state = 0;
    }
    Engine* engine = engine_14D4EC388;
    self->pending = false;
    engine->methods->Check(engine, self->index - 1);
    if (!stopVideos)
    {
        if (!Check(self))
        {
            self->think = Think_140DD86E0;
            SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->time + 1, nullptr);
        }
    }
    else
    {
        char cmd[256];
        Format_14047CBE0(cmd, sizeof(cmd), "%s %f\n", "stopvideos_fadeout", 1.5);
        engine_14D4EC388->methods->Command(engine_14D4EC388, self->index, cmd);
    }
    Globals* globals = gpGlobals_14D4EC368;
    self->active = true;
    self->time = globals->time;
    self->extra = 0;
    self->last = self->start = globals->time;
    Activate_140E43750(globals, self);
    globals = gpGlobals_14D4EC368;
    self->activation = globals->time;
    if (globals->mode == 1)
        Run(g_Single_141729788, self);
    else
        Run(g_Multi_1417294C8, self);
    Finish_140D640E0();
    Check(self);
}
} // namespace src_u22

// --- Merged from sw3_add_effects_large.cpp ---
namespace src_u23 {
// Server add player effects.
namespace AddedEffects
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct Player
{
    struct Methods { void* pad[223]; void (*Changed)(Player*, unsigned*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0xc8 - 0x5a];
    unsigned effects;
    char gap2[0xd8 - 0xcc];
    unsigned state;
    char gap3[0x234 - 0xdc];
    unsigned flags;
    char gap4[0x328 - 0x238];
    Collision collision;
    char gap5[0x4a8 - 0x354];
    unsigned count;
    void Set(unsigned& field, unsigned value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            field = value;
        }
    }
};
extern void SetSolidFlags_140B72A90(Collision*, unsigned);
extern void AddEffects_140B59DB0(Player*, int);
inline void AddSolidFlags(Collision* collision, unsigned flags)
{
    SetSolidFlags_140B72A90(collision, collision->flags | flags);
}
}
using namespace AddedEffects;

// @decomp va=0x140dc64e0 symbol=AddPlayerEffects status=cleaned name=AddPlayerEffects subsys=server_and_world
extern "C" void AddPlayerEffects(Player* self)
{
    AddSolidFlags(&self->collision, 4);
    AddEffects_140B59DB0(self, 32);
    AddEffects_140B59DB0(self, 4);
    self->Set(self->count, self->count + 1);
    unsigned flags = self->flags | 0x8000u;
    if (self->flags != flags)
    {
        self->methods->Changed(self, &self->flags);
        self->flags = flags;
    }
    self->Set(self->state, self->state | 0x100u);
}
} // namespace src_u23
