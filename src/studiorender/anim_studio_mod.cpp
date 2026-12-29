// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "decomp_types.h"
#include "game/shared/script_class_registration.h"
#include "vscript/script_numeric.h"

// --- Merged from zq2r_name_entry.cpp ---
namespace src_m0 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* slot0;
        void* (*Alloc)(Allocator*, size_t);
        void* slot2;
        void* (*Realloc)(Allocator*, void*, size_t);
    }* methods;
};

// Global allocator cache at 0x14D40B538.
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct alignas(8) Handle { int id; };
struct State
{
    union
    {
        u64 value;
        struct { bool enabled; byte pad[3]; int flags; };
    };
    void* item;
};

struct Entry
{
    u64 reserved[2];
    Handle handle;
    const char* name;
    State state;
};
static_assert(sizeof(Entry) == 0x30, "Animation name entry size");

struct Table
{
    byte pad[0x788];
    Entry* data;
    s64 capacity, grow;
    int count;
};
extern "C" int FindNameIndex_7d6f10(Table*, const char*);
extern "C" byte g_StringPool_1647CCF48[];
extern "C" const char* Intern_14047BDA0(void*, const char*);
}

// @decomp va=0x1407d6fa0 symbol=AddNameEntry_1407D6FA0 status=cleaned name=AddNameEntry subsys=animation
extern "C" DECOMP_NOINLINE int AddNameEntry_1407D6FA0(Table* self, const char* name)
{
    int existing = FindNameIndex_7d6f10(self, name);
    if (existing != -1)
        return existing;

    // Copy the entry in three 16-byte blocks, with the handle staged separately.
    struct Scratch
    {
        u64 reserved[2];
        Handle handle;
        byte gap[16];
        Handle copy;
        const char* name;
        State state;
    } tmp;
    tmp.state.value = 0;
    tmp.handle.id = -1;
    tmp.state.enabled = false;
    _mm_store_sd(reinterpret_cast<double*>(&tmp.copy), _mm_load_sd(reinterpret_cast<double*>(&tmp.handle)));
    tmp.state.flags = 0;
    _ReadWriteBarrier();
    *reinterpret_cast<const char* volatile*>(&tmp.name) = nullptr;
    tmp.state.item = nullptr;
    tmp.reserved[0] = 0;
    tmp.reserved[1] = 0;
    tmp.name = name && *name ? Intern_14047BDA0(g_StringPool_1647CCF48, name) : nullptr;

    Table& list = *self;
    int index = list.count;
    s64 required = index + 1;
    s64 capacity = list.capacity;
    if (required - capacity > 0 && list.grow >= 0)
    {
        if (list.grow != 0)
            capacity = (1 + (required - 1) / list.grow) * list.grow;
        else
        {
            if (!capacity)
                capacity = 1;
            while (capacity < required)
                capacity *= 2;
        }
        if (_mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity)) < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                do { capacity = (capacity + required) / 2; } while (capacity < required);
        }
        _ReadWriteBarrier();
        auto* cached = g_Allocator_14D40B538;
        new (&list.capacity) s64(capacity);
        if (list.data)
        {
            auto* mem = cached ? cached : Memory();
            list.data = static_cast<Entry*>(mem->methods->Realloc(mem, list.data, list.capacity * sizeof(Entry)));
        }
        else
        {
            size_t bytes = list.capacity * sizeof(Entry);
            auto* mem = cached ? cached : Memory();
            list.data = static_cast<Entry*>(mem->methods->Alloc(mem, bytes));
        }
    }
    ++self->count;
    auto* entries = self->data;
    __m128 v0 = _mm_loadu_ps(reinterpret_cast<const float*>(&tmp.reserved));
    __m128 v1 = _mm_loadu_ps(reinterpret_cast<const float*>(&tmp.copy));
    __m128 v2 = _mm_loadu_ps(reinterpret_cast<const float*>(&tmp.state));
    _mm_storeu_ps(reinterpret_cast<float*>(&entries[index].reserved), v0);
    _mm_storeu_ps(reinterpret_cast<float*>(&entries[index].handle), v1);
    _mm_storeu_ps(reinterpret_cast<float*>(&entries[index].state), v2);
    return index;
}
} // namespace src_m0

// --- Merged from zqan_attached.cpp ---
namespace src_m1 {
namespace
{
struct Slot { void* ptr; u32 serial; byte pad[20]; };
extern "C" Slot g_Slots_141F33F58[];
struct Entity { void (**methods)(Entity*); byte pad[0x1780]; u32 handle; };
}

// @decomp va=0x1407d1e50 symbol=TakeAttachedEntity_1407D1E50 status=cleaned name=TakeAttachedEntity subsys=animation
extern "C" DECOMP_NOINLINE void* TakeAttachedEntity_1407D1E50(Entity* self)
{
    u32 h = self->handle;
    void* result;
    if (h != 0xffffffffu && g_Slots_141F33F58[u16(h)].serial == (h >> 16))
    {
        result = g_Slots_141F33F58[u16(h)].ptr;
    }
    else
        result = nullptr;
    self->methods[0x4c0 / 8](self);
    return result;
}
} // namespace src_m1

// --- Merged from zqan_attachment_array.cpp ---
namespace src_m2 {
// Animation: pushes entity attachment entries into a Squirrel array.

namespace
{
struct SQRefObj
{
    void** vtable;
    u32 m_nRefCount;
    u32 _pad0c;
};

struct SQObj
{
    u32 m_nType;
    u32 m_nPad04;
    union {
        s32 m_nInt;
        f32 m_flVal;
        u64 m_uVal;
        SQRefObj* m_pRef;
    };
};

struct SQObjPtr
{
    SQObj obj;
    FORCEINLINE SQObjPtr() {}
    FORCEINLINE SQObjPtr(const SQObj& o)
    {
        obj = o;
        if (obj.m_nType & 0x08000000u)
            ++obj.m_pRef->m_nRefCount;
    }
    FORCEINLINE SQObjPtr(const SQObjPtr& o)
    {
        obj = o.obj;
        if (obj.m_nType & 0x08000000u)
            ++obj.m_pRef->m_nRefCount;
    }
    FORCEINLINE ~SQObjPtr()
    {
        if (obj.m_nType & 0x08000000u)
        {
            if (--obj.m_pRef->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObj*)>(obj.m_pRef->vtable[1])(obj.m_pRef);
        }
    }
};

struct SQVM
{
    u8 _pad00[0x58];
    SQObj* m_pStackBase;
    u8 _pad60[0x18];
    s32 m_nTop;
    s32 _pad7c;
    u8 _pad80[0x08];
    SQObj* m_pStack;
    void GrowStack(s32 n);
};

extern "C" SQObj* EntGetObj_1407d9330(void* pEnt);

static FORCEINLINE void AssignObj(SQObj& dst, const SQObj& src)
{
    if (src.m_nType & 0x8000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x8000000u)
    {
        SQRefObj* pOld = dst.m_pRef;
        dst = src;
        if (--pOld->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObj*)>(pOld->vtable[1])(pOld);
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE void PushObj(SQVM* v, const SQObj& src)
{
    u32 nTop = v->m_nTop;
    v->m_nTop = nTop + 1;
    AssignObj(v->m_pStack[nTop], src);
}

static FORCEINLINE void PushObjVal(SQVM* v, SQObjPtr src)
{
    PushObj(v, src.obj);
}


struct Entry { void* entity; u32 serial; byte reserved[20]; };
extern "C" Entry g_Entities_141F33F58[];
extern "C" void NewArray_141062040(SQVM*, int);
extern "C" void Append_1410621F0(SQVM*, int);
static FORCEINLINE void* Resolve(u32 h)
{
    if (h != ~0u)
    {
        Entry& entry = g_Entities_141F33F58[h == ~0u ? 65535 : int(u16(h))];
        if (entry.serial == h >> 16)
            return entry.entity;
    }
    return nullptr;
}
struct State
{
    byte reserved[0x16b8];
    u32 first[9];
    u32 second[6];
};
}

// @decomp va=0x1407d03e0 symbol=GetAttachments_1407D03E0 status=cleaned name=GetAttachments_7D03E0 subsys=animation
extern "C" DECOMP_NOINLINE int GetAttachments_1407D03E0(State* self, SQVM* vm)
{
    NewArray_141062040(vm, 0);
    for (int i = 0; i < 9; ++i)
    {
        if (unsigned(i) >= 9)
            continue;
        u32 h = self->first[i];
        void* entity = Resolve(h);
        if (!entity)
            continue;
        if (SQObj* obj = EntGetObj_1407d9330(entity))
        {
            PushObjVal(vm, SQObjPtr(*obj));
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}

// @decomp va=0x1407d0590 symbol=GetAttachments_1407D0590 status=cleaned name=GetAttachments_7D0590 subsys=animation
extern "C" DECOMP_NOINLINE int GetAttachments_1407D0590(State* self, SQVM* vm)
{
    NewArray_141062040(vm, 0);
    for (int i = 0; i < 6; ++i)
    {
        if (unsigned(i) >= 6)
            continue;
        u32 h = self->second[i];
        void* entity = Resolve(h);
        if (!entity)
            continue;
        if (SQObj* obj = EntGetObj_1407d9330(entity))
        {
            PushObjVal(vm, SQObjPtr(*obj));
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
} // namespace src_m2

// --- Merged from zqan_build_transform.cpp ---
namespace src_m3 {
namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
struct Entity { void** methods; };
extern "C" bool GetTransform_1407C2BF0(Entity*, int, float, Vector*, Vector*, Matrix*);
extern "C" void AngleMatrix_14042CFC0(Vector*, Matrix*);

static FORCEINLINE __m128 LoadRow(const float* row)
{
    return _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i*>(row)));
}

__declspec(align(16)) static const u32 kTranslationMask[4] = {0, 0, 0, 0xffffffffu};

static FORCEINLINE __m128 MultiplyRow(__m128 row, __m128 a, __m128 b, __m128 c, __m128 mask)
{
    __m128 x = _mm_mul_ps(a, _mm_shuffle_ps(row, row, 0));
    __m128 y = _mm_mul_ps(b, _mm_shuffle_ps(row, row, 0x55));
    __m128 z = _mm_mul_ps(c, _mm_shuffle_ps(row, row, 0xaa));
    __m128 w = _mm_and_ps(row, mask);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(z, y), x), w);
}
}

// @decomp va=0x1407c24f0 symbol=BuildAttachmentTransform_1407C24F0 status=cleaned name=BuildAttachmentTransform subsys=animation
extern "C" DECOMP_NOINLINE void BuildAttachmentTransform_1407C24F0(Entity* self, int index, Vector* origin, Vector* angles, Matrix* output)
{
    using Check = bool (*)(Entity*);
    if (reinterpret_cast<Check>(self->methods[0x4b8 / 8])(self))
    {
        angles->x = 0;
        angles->z = 0;
    }

    Matrix local;
    if (!GetTransform_1407C2BF0(self, index, 0.f, nullptr, nullptr, &local))
    {
        memset(&local, 0, sizeof(local));
        local.rows[0][0] = 1;
        local.rows[1][1] = 1;
        local.rows[2][2] = 1;
    }

    Matrix world;
    AngleMatrix_14042CFC0(angles, &world);
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
    world.rows[0][3] = origin->x;
    world.rows[1][3] = origin->y;
    world.rows[2][3] = origin->z;

    __m128 a = LoadRow(local.rows[0]);
    __m128 b = LoadRow(local.rows[1]);
    __m128 c = LoadRow(local.rows[2]);
    __m128 i = LoadRow(world.rows[0]);
    __m128 k = LoadRow(world.rows[2]);
    __m128 j = LoadRow(world.rows[1]);
    _mm_storeu_ps(output->rows[0], MultiplyRow(i, a, b, c, mask));
    _mm_storeu_ps(output->rows[1], MultiplyRow(j, a, b, c, mask));
    _mm_storeu_ps(output->rows[2], MultiplyRow(k, a, b, c, mask));
}
} // namespace src_m3

// --- Merged from zqan_clienttarget.cpp ---
namespace src_m4 {
namespace StringPoolTree
{
struct Node
{
    u16 left, right, parent, color;
    const char* item;
};
struct Tree
{
    bool (*less)(const char* const&, const char* const&);
    Node* nodes;
    ptrdiff_t capacity, grow;
    u16 root, count, free, last;
    Node* elements;
    u16 invalid, reserved;
};
extern "C" Node* At_140481D30(Tree*, u16);
}
using namespace StringPoolTree;

extern "C" u16 Find_140480FF0(Tree*, const char* const&);

namespace
{
struct Collision
{
    byte pad[0x28];
    unsigned flags;
    byte gap[0x38 - 0x2c];
    byte disabled;
    byte gap2[5];
    u16 handle;
};
struct ReleaseInterface
{
    struct Table { void* pad[2]; void (*Release)(ReleaseInterface*); }* vt;
};
struct Renderable { void* vt; };
struct Data { const char *text,*current,*next; };
struct ClientTarget
{
    struct Table
    {
        void *pad[93];
        bool (*Init)(ClientTarget*,const char*,int);
    } *vt;
    void *handle;
    Renderable render;
    ReleaseInterface release;
    byte pad[0x458 - 0x20];
    Collision collision;
    byte gap[0x518 - 0x498];
    const char* name;
    byte reserved;
    char targetname[260];
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void *Alloc(u64) = 0;
};
extern "C"
{
    extern int g_Creating_14D4138EC;
    extern Allocator *g_Allocator_14D40B538;
    extern Tree g_StringPool_1647CCF48;
    extern const char g_InfoTargetClientside_1413AC1C8[];
    extern byte g_CollisionList_14C01BAA0[];
    Allocator *GetAllocator_140462930();
    ClientTarget *Construct_1407E8970(void*);
    void Parse_1407D57A0(ClientTarget*,Data*);
    const char *Token_14083B530(const char*,char*);
    void Copy_1411BD6D0(char*,const char*,size_t);
    void SolidChanged_1407F12F0(Collision*);
    void Disable_1407F15D0(Collision*, int);
    void Unlink_1402EE9D0(void*, u16);
    const char* Intern_14047BDA0(Tree*, const char*);
}
static FORCEINLINE void SetFlags(Collision& c, unsigned flags)
{
    if (flags != c.flags)
    {
        unsigned changed = c.flags ^ flags;
        c.flags = flags;
        if (changed & 0x80)
            SolidChanged_1407F12F0(&c);
    }
}

static FORCEINLINE const char* Lookup(Tree& pool, const char* name)
{
    u16 index = Find_140480FF0(&pool, name);
    if (index < u16(pool.capacity) && index <= pool.last && At_140481D30(&pool, index)->left != index)
    {
        return pool.nodes[index].item;
    }
    return nullptr;
}

static FORCEINLINE void ParseName(ClientTarget *self, const char *text)
{
    // Client target records require a targetname key.
    char token[2048], targetName[2048];
    while (text)
    {
        token[0] = 0;
        text = Token_14083B530(text,token);
        if (token[0] == '}')
            break;
        if (!strcmp(token,"targetname"))
        {
            token[0] = 0;
            if (text)
                Token_14083B530(text,token);
            Copy_1411BD6D0(targetName,token,2048);
            targetName[2047] = 0;
            break;
        }
        token[0] = 0;
        if (text)
            text = Token_14083B530(text,token);
    }
    char* target = self->targetname;
    Copy_1411BD6D0(target, targetName, sizeof(self->targetname));
    target[259] = 0;
}
}

// @decomp va=0x1407e89f0 symbol=SpawnClientTarget_1407E89F0 status=cleaned name=SpawnClientTarget subsys=animation
extern "C" DECOMP_NOINLINE const char* SpawnClientTarget_1407E89F0(Data* data)
{
    ++g_Creating_14D4138EC;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    void *memory = g_Allocator_14D40B538->Alloc(0xa00);
    memset(memory,0,0xa00);
    ClientTarget *self = memory ? Construct_1407E8970(memory) : nullptr;
    --g_Creating_14D4138EC;
    if (self)
    {
        Parse_1407D57A0(self, data);
        if (self->vt->Init(self, nullptr, 0))
        {
            Collision& c = self->collision;
            SetFlags(c, c.flags | 0x1000);
            SetFlags(c, c.flags | 0x4000);
            if (!c.disabled++ && c.handle)
                Disable_1407F15D0(&c, 0);
            if (c.handle)
            {
                Unlink_1402EE9D0(g_CollisionList_14C01BAA0, c.handle);
                c.handle = 0;
            }
            ParseName(self, data->text);
            const char* name = g_InfoTargetClientside_1413AC1C8;
            const char* value = Lookup(g_StringPool_1647CCF48, name);
            if (value)
            {
                self->name = value;
                _ReadWriteBarrier();
            }
            else
                self->name = *name ? Intern_14047BDA0(&g_StringPool_1647CCF48, name) : nullptr;
        }
        else
            self->release.vt->Release(&self->release);
    }
    return data->next;
}
} // namespace src_m4

// --- Merged from zqan_collision_job.cpp ---
namespace src_m5 {
namespace
{
struct Collision { byte pad[0x3e]; u16 handle; };
struct Bounds { float mins[4], maxs[4]; };
struct Update { Collision* collision; u64 reserved; Bounds bounds; };
struct Context
{
    Collision** list;
    Update* updates;
    int consumed;
    long produced;
};
extern "C" void* g_Lock_14D475648;
extern "C" byte g_Partition_14C01BAA0[];
extern "C" void GetBounds_1407F18B0(Collision*, Bounds*);
extern "C" void UpdatePartition_1402EEA50(byte*, u16, float*, float*);
extern "C" __declspec(dllimport) byte TryAcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
}

// @decomp va=0x1407ee270 symbol=UpdateCollisionJob_1407EE270 status=cleaned name=UpdateCollisionJob subsys=animation
extern "C" DECOMP_NOINLINE void UpdateCollisionJob_1407EE270(Context* ctx, u64 start, u64 count)
{
    for (u64 i = start; i < start + count; ++i)
    {
        int index = _InterlockedExchangeAdd(&ctx->produced, 1);
        GetBounds_1407F18B0(ctx->list[i], &ctx->updates[index].bounds);
        ctx->updates[index].collision = ctx->list[i];
    }
    if (TryAcquireSRWLockExclusive(&g_Lock_14D475648))
    {
        while (ctx->consumed < ctx->produced)
        {
            Update& job = ctx->updates[ctx->consumed];
            if (!job.collision)
                break;
            UpdatePartition_1402EEA50(g_Partition_14C01BAA0, job.collision->handle, job.bounds.mins, job.bounds.maxs);
            ++ctx->consumed;
        }
        ReleaseSRWLockExclusive(&g_Lock_14D475648);
    }
}
} // namespace src_m5

// --- Merged from zqan_datatable.cpp ---
namespace src_m6 {
// Animation: resolves a datatable asset key under the datatable/ prefix.

extern "C" void* FindAlignedAssetKey_14046CD60(const char*);
extern "C" void* FindUnalignedAssetKey_14046CD70(const char*);
extern "C" void* Pak_HashTableLookup(void*);

static DECOMP_FORCEINLINE bool HasTablePrefix(const char* a)
{
    const char* b = "datatable/";
    const uintptr_t offset = reinterpret_cast<uintptr_t>(a) - reinterpret_cast<uintptr_t>(b);
    size_t remaining = 10;
    while (remaining--)
    {
        int x = *reinterpret_cast<const char*>(offset + reinterpret_cast<uintptr_t>(b));
        int y = *b++;
        if (x != y)
        {
            if (unsigned(x - 'a') <= 25)
                x -= 32;
            if (unsigned(y - 'a') <= 25)
                y -= 32;
            if (x != y)
                return false;
        }
        if (!x)
            break;
    }
    return true;
}

// @decomp va=0x1407f1ee0 symbol=FindDataTable_1407F1EE0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void* FindDataTable_1407F1EE0(const char* name)
{
    if (HasTablePrefix(name))
    {
        auto findKey = (reinterpret_cast<uintptr_t>(name) & 3) ? FindUnalignedAssetKey_14046CD70 : FindAlignedAssetKey_14046CD60;
        if (void* key = findKey(name))
        {
            if (void* table = Pak_HashTableLookup(key))
                return table;
        }
    }
    return nullptr;
}
} // namespace src_m6

// --- Merged from zqan_deleteprop.cpp ---
namespace src_m7 {
// Animation prop deletion event.
namespace
{
struct PropEvent
{
    int type;
    char name[265];
    char pad[0x210 - 269];
    int index;
    char pad2[0x31c - 0x214];
};
struct Entity
{
    byte pad[0x38];
    int number;
    byte pad2[0xf2c - 0x3c];
    int sequence;
    byte pad3[0x1150 - 0xf30];
    PropEvent* events[16];
    int count;
};
struct Allocator
{
    struct Methods
    {
        void* slot0;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void SetUpdate_140623900(Entity*, int);
extern "C" const char* GetSequence_1407C87B0(Entity*, int);
extern "C" const char* GetModelName_1407DBD40(Entity*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void Format_140269CA0(char*,const char*,...);
extern "C" char* Copy_1411BD6D0(char*,const char*,size_t);
extern "C" PropEvent* Init_1407CB980(void*);
static FORCEINLINE void CopyIdentifier(char* output, const char* name)
{
    size_t i = 0;
    while ((output[i] = name[i]) != 0)
    {
        if (++i == 265)
        {
            output[i - 1] = 0;
            char* last = output + 263;
            u32 continuation = 0;
            while ((static_cast<u8>(last[-static_cast<size_t>(continuation)]) & 0xc0) == 0x80)
                ++continuation;
            char* lead = last - continuation;
            const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
            if (continuation != required)
                *lead = 0;
            break;
        }
    }
}
}

// @decomp va=0x1407cbf90 symbol=QueuePropDeletion_1407CBF90 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void QueuePropDeletion_1407CBF90(Entity* self,const char* options,bool append)
{
    if (!options || !strcmp(options,""))
    {
        ScriptError_1408DDB70("No Parameter specified for event AE_SV_CREATE_PROP. Trying to destroy prop on model '%s' with sequence '%s'\n",
            GetModelName_1407DBD40(self), GetSequence_1407C87B0(self,self->sequence));
        return;
    }
    char identifier[64], token[256];
    char* out = token;
    if (*options)
    {
        while (*options != ' ' && *options)
            *out++ = *options++;
        *out = 0;
        if (*token)
        {
            Copy_1411BD6D0(identifier,token,sizeof(identifier));
            identifier[63] = 0;
        }
    }
    else
        *out = 0;
    if (!strcmp(identifier,""))
    {
        ScriptError_1408DDB70("No string identifier specified for anim prop deletion. Trying to destroy prop on model '%s' with sequence '%s'\n",
            GetModelName_1407DBD40(self), GetSequence_1407C87B0(self,self->sequence));
        return;
    }
    if (append)
        Format_140269CA0(identifier,"%s_%d",identifier,self->number);
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* mem = g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538,sizeof(PropEvent));
    auto* event = mem ? Init_1407CB980(mem) : nullptr;
    event->index = -1;
    event->type = 1;
    CopyIdentifier(event->name,identifier);
    self->events[self->count] = event;
    ++self->count;
    SetUpdate_140623900(self,6);
}
} // namespace src_m7

// --- Merged from zqan_destroy.cpp ---
namespace src_m8 {
// Animation: tears down an animation object and releases its allocation.

namespace
{
struct Node
{
    byte* object;
    u16 prev, next;
};

struct AnimObjectList
{
    Node* nodes;
    u16 capacity;
    byte reserved[14];
    u16 head, tail, freeHead, count, allocated, last;
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void* g_AnimObjectTable_1414487B8[];
extern "C" void* g_Table_141448640[];
extern "C" void* g_Table_14144A730[];
extern "C" void* g_Table_141445B78[];
extern "C" void* g_Table_14144BED0[];
extern "C" AnimObjectList g_AnimObjects_1422E9FD8;
extern "C" void BaseEnt_DestroyVPhysics(byte*);
extern "C" void DestroyBase_1405EB920(byte*);
extern "C" void FreeSized_1401B3280(byte*, size_t);

static FORCEINLINE void Unlink(AnimObjectList& list, u16 index)
{
    bool linked;
    if (index < list.capacity && index <= list.last)
        linked = list.nodes[index].prev != index;
    else
        linked = false;
    if (!linked)
        return;
    Node& node = list.nodes[index];
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}
}

// @decomp va=0x1407ecd50 symbol=DestroyAnimObject_1407ECD50 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE byte* DestroyAnimObject_1407ECD50(byte* self, int flags)
{
    *reinterpret_cast<void***>(self) = g_AnimObjectTable_1414487B8;
    *reinterpret_cast<void***>(self + 0x10) = g_Table_141448640;
    *reinterpret_cast<void***>(self + 0x18) = g_Table_14144A730;
    *reinterpret_cast<void***>(self + 0x20) = g_Table_141445B78;
    *reinterpret_cast<void***>(self + 0x28) = g_Table_14144BED0;
    BaseEnt_DestroyVPhysics(self);
    AnimObjectList& list = g_AnimObjects_1422E9FD8;
    u16 index = list.head;
    while (index != 0xffff)
    {
        if (list.nodes[index].object == self)
            break;
        index = list.nodes[index].next;
    }
    if (index != 0xffff)
    {
        Unlink(list, index);
        list.nodes[index].next = list.freeHead;
        list.freeHead = index;
    }
    DestroyBase_1405EB920(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->methods->Free(g_pMemAlloc, self);
        }
        else
            FreeSized_1401B3280(self, 0x1340);
    }
    return self;
}
} // namespace src_m8

// --- Merged from zqan_door.cpp ---
namespace src_m9 {
// Squirrel class registration for C_PropDoor script methods.

namespace
{
using namespace ScriptClasses;
using Method = void (*)();

extern "C" Descriptor g_Class_1423035B0;
extern "C" Descriptor g_Class_141F1F350;
extern "C" bool g_Registered_16A2D8630;


extern "C" void Method_140849D50();
extern "C" void Method_140849CF0();
extern "C" void Method_140849C90();

static DECOMP_FORCEINLINE void InitializeEntry(Entry& initial)
{
    initial.storage = nullptr;
    initial.capacity = 0;
    initial.growSize = 0;
    initial.count = 0;
    initial.native = nullptr;
    initial.help = nullptr;
    initial.returnType = nullptr;
    initial.params = nullptr;
    initial.flags = 1;
    initial.optional = false;
    initial.type = 33;
    initial.signature = nullptr;
    initial.code = 0;
}

static DECOMP_FORCEINLINE int Append()
{
    Descriptor& desc = g_Class_1423035B0;
    int index = desc.count;
    s64 required = index + 1;
    s64 capacity = desc.capacity;
    if (required - capacity > 0 && desc.growSize >= 0)
    {
        s64 grow = desc.growSize;
        if (grow)
        {
            unsigned __int64 result;
            capacity = grow - (required - 1) % grow;
            _addcarry_u64(0, capacity, required - 1, &result);
            capacity = result;
        }
        else
        {
            if (!capacity)
                capacity = 1;
            if (capacity < required)
            {
                do { capacity *= 2; } while (capacity < required);
                _ReadWriteBarrier();
            }
        }

        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                    capacity = (capacity + required) / 2;
        }
        desc.capacity = capacity;
        if (desc.entries)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            desc.entries = static_cast<Entry*>(g_pMemAlloc->Realloc(desc.entries, desc.capacity * sizeof(Entry)));
        }
        else
        {
            size_t bytes = desc.capacity * sizeof(Entry);
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            desc.entries = static_cast<Entry*>(g_pMemAlloc->Alloc(bytes));
        }
    }

    ++desc.count;
    InitializeEntry(desc.entries[index]);
    return index;
}

static DECOMP_FORCEINLINE int AppendAlternate()
{
    Descriptor& desc = g_Class_1423035B0;
    int index = desc.count;
    s64 required = index + 1;
    s64 capacity = desc.capacity;
    if (required - capacity > 0 && desc.growSize >= 0)
    {
        s64 grow = desc.growSize;
        if (grow)
        {
            unsigned __int64 result;
            capacity = required - 1;
            capacity -= capacity % grow;
            _addcarry_u64(0, capacity, grow, &result);
            capacity = result;
        }
        else
        {
            if (!capacity)
                capacity = 1;
            if (capacity < required)
            {
                do { capacity *= 2; } while (capacity < required);
                _ReadWriteBarrier();
            }
        }

        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                    capacity = (capacity + required) / 2;
        }
        desc.capacity = capacity;
        if (desc.entries)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            desc.entries = static_cast<Entry*>(g_pMemAlloc->Realloc(desc.entries, desc.capacity * sizeof(Entry)));
        }
        else
        {
            size_t bytes = desc.capacity * sizeof(Entry);
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            desc.entries = static_cast<Entry*>(g_pMemAlloc->Alloc(bytes));
        }
    }

    ++desc.count;
    InitializeEntry(desc.entries[index]);
    return index;
}

template<bool AlignFromRemainder, int type, bool earlyReturn>
static DECOMP_FORCEINLINE void AddMethod(const char* methodName, const char* nativeName, const char* help,
                                         Method callback)
{
    Descriptor& desc = g_Class_1423035B0;
    int index = AlignFromRemainder ? Append() : AppendAlternate();
    Entry& binding = desc.entries[index];
    const char* returnType = type == 6 ? "bool" : "entity";
    if (earlyReturn)
        binding.returnType = returnType;
    binding.help = help;
    if (type == 13)
        binding.returnType = returnType;
    binding.name = methodName;
    binding.native = nativeName;
    binding.signature = nullptr;
    binding.code = 0;
    binding.optional = false;
    if (!earlyReturn && type != 13)
        binding.returnType = returnType;
    binding.params = "";
    binding.paramCount = 0;
    binding.type = type;
    binding.callback = reinterpret_cast<void*>(callback);
}
} // namespace

// @decomp va=0x1407f88f0 symbol=Register_C_PropDoor_1407F88F0 status=cleaned name=Register_C_PropDoor_1407F88F0 subsys=animation
extern "C" DECOMP_NOINLINE void Register_C_PropDoor_1407F88F0()
{
    bool& initialized = g_Registered_16A2D8630;
    Descriptor& desc = g_Class_1423035B0;
    Descriptor& parent = g_Class_141F1F350;
    Descriptor* next = nullptr;
    const char* className = "C_PropDoor";
    const char* description = "Code Door Entity";
    if (initialized)
        return;
    initialized = true;
    desc.description = description;
    desc.name = className;
    desc.native = className;
    desc.parent = &parent;
    desc.next = next;

    AddMethod<false, 6, false>("GetDoorIsLocked", "Script_GetDoorIsLocked", "", Method_140849D50);
    AddMethod<false, 6, true>("IsDoorOpen", "Script_IsDoorOpen", "", Method_140849CF0);
    AddMethod<true, 13, false>("GetOppositeDoor", "Script_GetOppositeDoor", "Get the attached door on a double door", Method_140849C90);
}
} // namespace src_m9

// --- Merged from zqan_finishoffhand.cpp ---
namespace src_m10 {
// Animation: finish an offhand action and restore the player's weapon state.
namespace
{
struct Player
{
    u8 pad[0x2c7c];
    bool active;
    int state;
    u8 gap[12];
    int mode;
    bool pending;
};
struct Entry { u8* entity; u32 serial; u8 pad[20]; };
extern "C" Entry g_Entries_141F33F58[];
extern "C" void Reset_1407CFC90(u8*,int);
extern "C" u8* Get_1407CF710(u8*,int);
extern "C" void Restore_1407CE9F0(u8*,int,u8*);
extern "C" void Lower_140A43B60(u8*,bool);
extern "C" void Raise_140A44520(u8*,int,bool);
extern "C" void Activate_1408700B0(u8*,int);
extern "C" void Clear_140868F80(u8*);
template<class T> T& field(u8* obj,int offset) { return *reinterpret_cast<T*>(obj+offset); }
using Check = bool(*)(u8*);
using Query = u8*(*)(u8*);
using Stop = void(*)(u8*,u8*,int,float);
using Play = void(*)(u8*,u8*,int,float,float,bool);
}
// @decomp va=0x1407cffd0 symbol=FinishOffhand_1407CFFD0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void FinishOffhand_1407CFFD0(u8* self,u8* weapon)
{
    if (self[0x1750])
    {
        auto* info = field<u8*>(weapon,0x16b8);
        if ((*reinterpret_cast<Check**>(self))[0x598/8](self))
        {
            if (info[0x275])
            {
                (*reinterpret_cast<Stop**>(self))[0x868/8](self,weapon,0x317,0.f);
                (*reinterpret_cast<Stop**>(self))[0x868/8](self,weapon,0x31a,0.f);
            }
            if (info[0x276])
                (*reinterpret_cast<Stop**>(self))[0x868/8](self,weapon,0x319,0.f);
        }
        if (info[0x275])
            (*reinterpret_cast<Play**>(self))[0x860/8](self,weapon,0x318,-1.f,-1.f,true);
        else if (info[0x274])
            (*reinterpret_cast<Stop**>(self))[0x868/8](self,weapon,0x31a,field<float>(weapon,0x1e3c));
    }
    const int slot = field<int>(weapon,0x29c0);
    Reset_1407CFC90(self,slot);
    auto* player = (*reinterpret_cast<Query**>(self))[0x550/8](self);
    if (auto* selected = Get_1407CF710(self,slot))
    {
        if (player)
        {
            Restore_1407CE9F0(player,slot,selected);
            (player+0x1700)[u32(slot)] = 0xff;
        }
        if (player && field<u32>(weapon,0x27e0)-4 <= 1 && !weapon[0x19f5])
            Raise_140A44520(selected,0,true);
        else
            Lower_140A43B60(selected,field<bool>(weapon,0x19f5));
    }
    else
    {
        auto* inventory = (*reinterpret_cast<Query**>(self))[0x848/8](self);
        const u32 handle = reinterpret_cast<u32*>(inventory+0x44)[u32(slot)];
        if (handle != ~0u)
        {
            auto& entry = g_Entries_141F33F58[handle & 65535];
            if (entry.serial == handle >> 16 && entry.entity && !weapon[0x19f5])
            {
                if (player && field<u32>(weapon,0x27e0)-4 <= 1)
                    Raise_140A44520(entry.entity,0,true);
                else if (weapon[0x19f6])
                    Lower_140A43B60(entry.entity,false);
                else
                    Raise_140A44520(entry.entity,0,false);
            }
        }
    }
    if (player)
    {
        const u32 flags = field<u32>(player,0x25bc);
        const int action = _mm_cvtsi128_si32(_mm_cvtsi32_si128(slot))+1;
        if (!(flags & (1u << ((action-1)&255))) &&
            reinterpret_cast<float*>(player+0x259c)[slot] <= 0.f)
            Activate_1408700B0(player,action);
        auto* p = reinterpret_cast<Player*>(player);
        if (p->active)
        {
            p->active = false;
            p->state = 0;
            p->pending = false;
            Clear_140868F80(player);
            p->mode = 0;
            player[0x1bdd] = false;
        }
    }
}
} // namespace src_m10

// --- Merged from zqan_flags.cpp ---
namespace src_m11 {
// Animation: sets and clears collision flag bits.

struct CollisionFlags_7D1EE0
{
    u8 pad[0x28];
    u32 flags;
};

extern "C" void SolidChanged_1407F12F0(CollisionFlags_7D1EE0*);

static DECOMP_FORCEINLINE void UpdateFlags(CollisionFlags_7D1EE0* collision, u32 flags)
{
    const u32 oldFlags = collision->flags;
    if (flags != oldFlags)
    {
        collision->flags = flags;
        if ((oldFlags ^ flags) & 0x80)
            SolidChanged_1407F12F0(collision);
    }
}

// @decomp va=0x1407d1ee0 symbol=Anim_SetCollisionFlag_7D1EE0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void Anim_SetCollisionFlag_7D1EE0(u8* self)
{
    auto* collision = reinterpret_cast<CollisionFlags_7D1EE0*>(self + 0x458);
    UpdateFlags(collision, collision->flags | 0x40000);
}

// @decomp va=0x1407d1f10 symbol=Anim_ClearCollisionFlag_7D1F10 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void Anim_ClearCollisionFlag_7D1F10(u8* self)
{
    auto* collision = reinterpret_cast<CollisionFlags_7D1EE0*>(self + 0x458);
    UpdateFlags(collision, collision->flags & ~0x40000);
}
} // namespace src_m11

// --- Merged from zqan_init_physics.cpp ---
namespace src_m12 {
namespace
{
struct Body;
struct World
{
    Body* first;
    void* reserved;
    int count;
    byte pad[0x48 - 0x14];
    int active;
};
struct Body
{
    World* world;
    Body* next;
    void* previous;
    void* owner;
    int tag;
    byte pad24[0x40 - 0x24];
    int flags;
    byte pad44[0xd0 - 0x44];
    void** shapes;
    unsigned count;
};
struct ShapeManager { void (**methods)(ShapeManager*, void*); };
struct Environment
{
    void* reserved;
    ShapeManager* first;
    World* world;
    ShapeManager* second;
};
struct PhysicsObject
{
    struct Methods
    {
        void* slots[32];
        int (*GetState)(PhysicsObject*);
        void (*SetState)(PhysicsObject*, int);
    }* methods;
    Body* body;
};
struct Entity
{
    struct Methods
    {
        void* slots[8];
        const void* (*GetOrigin)(Entity*);
        const void* (*GetAngles)(Entity*);
        void* pad[54];
        void (*DestroyPhysics)(Entity*);
    }* methods;
    byte pad[0xa8 - 8];
    s16 model;
    byte padAA[0x484 - 0xaa];
    byte solid;
    byte pad485[0x778 - 0x485];
    PhysicsObject* physics;
};
extern "C" Environment* g_Environment_1417242E8;
extern "C" PhysicsObject* CreatePhysics_140852EC0(Entity*, int, const void*, const void*, const void*);
extern "C" void ClearBodyLinks_140AA5E90(Body*);
extern "C" void UnlinkBody_140AA66A0(Body*);

static FORCEINLINE void LinkBody(Body* body)
{
    for (unsigned i = 0; i < body->count; ++i)
    {
        void* shape = body->shapes[i];
        ShapeManager* first = g_Environment_1417242E8->first;
        first->methods[5](first, shape);
        ShapeManager* second = g_Environment_1417242E8->second;
        second->methods[4](second, shape);
    }
    ClearBodyLinks_140AA5E90(body);
    World* world = g_Environment_1417242E8->world;
    body->world = world;
    body->next = nullptr;
    body->previous = nullptr;
    body->owner = nullptr;
    body->tag = 0;
    body->next = world->first;
    body->previous = world;
    if (world->first)
        world->first->previous = &body->next;
    world->first = body;
    _ReadWriteBarrier();
    ++world->count;
    if (!(body->flags & 4))
    {
        ++body->world->active;
        UnlinkBody_140AA66A0(body);
        World* current = reinterpret_cast<Body*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(body))))->world;
        --current->active;
    }
    body->flags |= 0x800;
}
}

// @decomp va=0x1407d7880 symbol=InitPhysicsBody_1407D7880 status=cleaned name=InitPhysicsBody subsys=animation
extern "C" DECOMP_NOINLINE PhysicsObject* InitPhysicsBody_1407D7880(Entity* self)
{
    self->methods->DestroyPhysics(self);
    byte solid = self->solid;
    if (solid)
    {
        _ReadWriteBarrier();
        if (solid != 8)
        {
            int model = self->model;
            PhysicsObject* obj = CreatePhysics_140852EC0(self, model, self->methods->GetOrigin(self), self->methods->GetAngles(self), nullptr);
            if (obj)
            {
                LinkBody(obj->body);
                self->physics = obj;
                if (!obj->methods->GetState(obj))
                    obj->methods->SetState(obj, 1);
            }
            return obj;
        }
    }
    return nullptr;
}
} // namespace src_m12

// --- Merged from zqan_kind.cpp ---
namespace src_m13 {
// @decomp va=0x1407f16f0 symbol=Collision_CheckKind_1407F16F0 status=cleaned name=sub_1407f16f0 subsys=animation
extern "C" DECOMP_NOINLINE bool Collision_CheckKind_1407F16F0(u8* pSelf)
{
    u8 nKind = pSelf[0x2c];
    if (nKind == 0 || nKind == 2 || nKind == 10 || nKind == 11)
    {
        u8* pEnt = *reinterpret_cast<u8**>(pSelf + 8);
        if (!reinterpret_cast<bool(*)(u8*)>((*reinterpret_cast<void***>(pEnt))[0x4b8 / 8])(pEnt))
        {
            u8* pEnt2 = *reinterpret_cast<u8**>(pSelf + 8);
            reinterpret_cast<bool(*)(u8*)>((*reinterpret_cast<void***>(pEnt2))[0x598 / 8])(pEnt2);
        }
        if (pSelf[0x2c] == 11)
        {
            u8* pEnt3 = *reinterpret_cast<u8**>(pSelf + 8);
            if (reinterpret_cast<void*(*)(u8*)>((*reinterpret_cast<void***>(pEnt3))[0x590 / 8])(pEnt3))
                return true;
        }
        return false;
    }
    return true;
}
} // namespace src_m13

// --- Merged from zqan_model.cpp ---
namespace src_m14 {
// Animation: returns the active model from the actor's active weapon.

namespace
{
struct Actor
{
    u8 pad[0x1434];
    int config;
    u8 gap[0x16B8 - 0x1438];
    u8* data;
    u8 pad2[0x173C - 0x16C0];
    int models[4];
    u8 pad3[0x2806 - 0x174C];
    u16 flags;
};

extern "C" Actor* GetActiveWeapon_1407D0870(Actor*);
extern "C" int GetWeaponModel_140A357D0(Actor*);
}

// @decomp va=0x1407d4390 symbol=GetActiveModel_1407D4390 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE int GetActiveModel_1407D4390(Actor* self)
{
    auto* weapon = GetActiveWeapon_1407D0870(self);
    if (weapon)
    {
        if ((weapon->config >= 0 && weapon->data[(s64(weapon->config) << 8) + 0x581D8]) || weapon->flags)
            return GetWeaponModel_140A357D0(weapon);
        const int model = self->models[*reinterpret_cast<int*>(weapon->data + 0x284)];
        if (model != -1)
            return model;
    }
    return self->models[0];
}
} // namespace src_m14

// --- Merged from zqan_offhand.cpp ---
namespace src_m15 {
// Animation: retrieves an actor's offhand entry.

namespace
{
struct Entry
{
    void* entity;
    u32 serial;
    u8 pad[20];
};
extern "C" Entry g_Entries_141F33F58[];
}

// @decomp va=0x1407cf7c0 symbol=Anim_GetOffhand_1407CF7C0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void* Anim_GetOffhand_1407CF7C0(u8* self, u32 index)
{
    const s8 slot = reinterpret_cast<s8*>(self + 0x1716)[index];
    if (slot == -1)
        return nullptr;
    using GetInventory = u8* (*)(u8*);
    auto* inventory = (*reinterpret_cast<GetInventory**>(self))[0x850 / 8](self);
    if (u8(slot) >= 6)
        return nullptr;
    const u32 handle = reinterpret_cast<u32*>(inventory + 0x2C)[slot];
    if (handle != ~0u)
    {
        const auto& entry = g_Entries_141F33F58[u16(handle)];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}
} // namespace src_m15

// --- Merged from zqan_parse_map.cpp ---
namespace src_m16 {
// Animation: parses map token data.

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[28];
        void (*Finish)(Entity*);
        void (*KeyValue)(Entity*, const char*, const char*);
    }* methods;
};
struct Data
{
    const char* start;
    void* reserved;
    const char* cursor;
};
extern "C" const char* ParseToken_14083B530(const char*, char*);
extern "C" void CopyString_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE const char* Next(const char* p, char* token)
{
    *token = 0;
    if (!p)
        return nullptr;
    return ParseToken_14083B530(p, token);
}

static FORCEINLINE bool ReadPair(Data* data, char* key, char* value)
{
    char token[2048];
    const char* saved = data->cursor;
    data->cursor = Next(saved, token);
    if (*token == '}')
    {
        data->cursor = saved;
        return false;
    }
    if (!data->cursor)
        return false;
    CopyString_1411BD6D0(key, token, 2048);
    key[2047] = 0;
    size_t len = strlen(key);
    while (len && key[len - 1] == ' ')
    {
        key[len - 1] = 0;
        --len;
    }
    data->cursor = Next(data->cursor, token);
    if (!data->cursor || *token == '}')
        return false;
    CopyString_1411BD6D0(value, token, 2048);
    value[2047] = 0;
    return true;
}
}

// @decomp va=0x1407d57a0 symbol=ParseMapData_1407D57A0 status=cleaned name=ParseMapData subsys=animation
extern "C" DECOMP_NOINLINE void ParseMapData_1407D57A0(Entity* self, Data* data)
{
    char key[2048], value[2048];
    data->cursor = data->start;
    if (ReadPair(data, key, value))
    do
    {
        self->methods->KeyValue(self, key, value);
    } while (ReadPair(data, key, value));
    self->methods->Finish(self);
}
} // namespace src_m16

// --- Merged from zqan_record.cpp ---
namespace src_m17 {
// Animation: formats and initializes a string record entry.

struct AnimStringRecord_7CB980
{
    int id;
    char path[265];
    char name[256];
    int index;
    char value[256];
    int flags;
    int count;

    AnimStringRecord_7CB980()
        : id(0), path(""), name(""), index(0), value(""), flags(0), count(0)
    {
    }
};

// @decomp va=0x1407cb980 symbol=Anim_InitStringRecord_7CB980 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE AnimStringRecord_7CB980* Anim_InitStringRecord_7CB980(AnimStringRecord_7CB980* record)
{
    return new (record) AnimStringRecord_7CB980;
}
} // namespace src_m17

// --- Merged from zqan_removeevent.cpp ---
namespace src_m18 {
// Release an animation script event.

using namespace ScriptNumeric;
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

namespace
{
struct ScriptVM { void* table; VM* vm; };
struct Event { byte pad[0x180]; Value object; };
struct Actor { byte pad[0x11d8]; Event* events[8]; int count; };
extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" Value* g_Callback_141722668;
extern "C" void Invoke_141055F90(ScriptVM*,int,bool);
extern "C" void Unlink_140B34440(void*,Value*);
extern "C" void Delete_14117FCF0(Event*,size_t);
static FORCEINLINE void PushObject(VM* vm,const Value& src)
{
    Value tmp = src;
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    ReplaceSlot(slot,tmp);
    if (tmp.type & 0x8000000)
    {
        auto* ref = tmp.object;
        _addcarry_u32(0,ref->refs,0xffffffffu,&ref->refs);
        if (!ref->refs)
            ref->Release();
    }
}
static FORCEINLINE void Pop(VM* vm)
{
    unsigned index = vm->top - 1;
    vm->top = index;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), u64(vm->stack), &address);
    Value& value = *reinterpret_cast<Value*>(address);
    u32 type = value.type;
    value.type = 0x1000001;
    reinterpret_cast<u32*>(&value)[1] = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto* ref = value.object;
        value.object = nullptr;
        _addcarry_u32(0,ref->refs,0xffffffffu,&ref->refs);
        if (!ref->refs)
            ref->Release();
    }
    else
        value.object = nullptr;
}
}
// @decomp va=0x1407cd5b0 symbol=RemoveScriptEvent_1407CD5B0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void RemoveScriptEvent_1407CD5B0(Actor* self,int index)
{
    auto* event = self->events[index];
    auto* vm = g_ScriptVM_14D4D9700->vm;
    PushObject(vm,*g_Callback_141722668);
    PushNull(vm);
    PushObject(vm,event->object);
    Invoke_141055F90(g_ScriptVM_14D4D9700,2,false);
    if (event->object.type & 0x8000000)
        Unlink_140B34440(reinterpret_cast<byte*>(vm->shared)+0x4050,&event->object);
    for (int remaining=1; remaining>0; --remaining)
        Pop(vm);
    Delete_14117FCF0(event,sizeof(Event));
    self->events[index] = self->events[--self->count];
    self->events[self->count] = nullptr;
}
} // namespace src_m18

// --- Merged from zqan_sample.cpp ---
namespace src_m19 {
// Animation: stores an animation sample value.

struct AnimSample_7D4970
{
    int first;
    int second;
    float fraction;
};

// @decomp va=0x1407d4970 symbol=Anim_StoreSample_7D4970 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void Anim_StoreSample_7D4970(u8* self, const AnimSample_7D4970* sample)
{
    auto& result = *reinterpret_cast<AnimSample_7D4970*>(self + 0x3BC);
    if (self[0x506])
    {
        const auto& current = *reinterpret_cast<const AnimSample_7D4970*>(self + 0x14C);
        result.first = current.first;
        result.second = current.second;
        result.fraction = current.fraction;
        return;
    }

    self[0x506] = 1;
    result.first = sample->first;
    result.second = sample->second;
    result.fraction = sample->fraction;
}
} // namespace src_m19

// --- Merged from zqan_script_links.cpp ---
namespace src_m20 {
// Animation: builds Squirrel arrays of linked script entities.

namespace
{
struct Entity;
struct Methods
{
    void* reserved[174];
    void* (*get)(Entity*);
};
struct Entity
{
    Methods* methods;
    u8 gap[0x9d8];
    u32 first, second;
    u8 reserved[0x1c];
    u32 next[256];
    u32 targets[256];
};
struct Entities
{
    u8 reserved[0xa94];
    u32 groups[64];
    u32 count;
};
struct Entry { Entity* entity; u32 serial; u8 reserved[20]; };
extern "C" Entry Entries_141F33F58[];
extern "C" Entities* Entities_168160A78;

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        Entry& entry = Entries_141F33F58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}


struct Variant
{
    void* object;
    unsigned data;
    unsigned short flags, type;
};
extern "C" bool g_LinksEnabled_14D41277E;
extern "C" void* g_ScriptVM_14D4D9700;
extern "C" void CreateArray_1410570A0(void*, Variant*, bool);
extern "C" void* GetScriptObject_1407D9330(Entity*);
extern "C" void Append_141056D80(void*, void*, const Variant*);

static FORCEINLINE void AddLinks(u32 link, Variant* out)
{
    while (link != 0x3fff)
    {
        u32 index = link >> 8;
        u32 slot;
        _addcarry_u32(0, u8(link), 0, &slot);
        if (index < Entities_168160A78->count)
        {
            Entity* group = Resolve(Entities_168160A78->groups[index]);
            if (group)
            {
                Entity* target = Resolve(group->targets[slot]);
                if (target)
                {
                    Variant value;
                    value.flags = 0;
                    value.type = 35;
                    value.object = GetScriptObject_1407D9330(target);
                    Append_141056D80(g_ScriptVM_14D4D9700, out->object, &value);
                }
            }
        }
        Entity* group = Resolve(Entities_168160A78->groups[size_t(link) >> 8]);
        if (!group)
            break;
        link = group->next[slot];
    }
    _ReadWriteBarrier();
}
}

// @decomp va=0x1407db6e0 symbol=GetLinks_1407DB6E0 status=cleaned name=GetLinks_7DB6E0 subsys=animation
extern "C" DECOMP_NOINLINE Variant* GetLinks_1407DB6E0(Entity* self, Variant* out)
{
    void* vm = g_ScriptVM_14D4D9700;
    out->type = 0;
    out->flags = 0;
    out->object = nullptr;
    CreateArray_1410570A0(vm, out, true);
    if (g_LinksEnabled_14D41277E)
        AddLinks(self->first, out);
    return out;
}

// @decomp va=0x1407db830 symbol=GetLinks_1407DB830 status=cleaned name=GetLinks_7DB830 subsys=animation
extern "C" DECOMP_NOINLINE Variant* GetLinks_1407DB830(Entity* self, Variant* out)
{
    void* vm = g_ScriptVM_14D4D9700;
    out->type = 0;
    out->flags = 0;
    out->object = nullptr;
    CreateArray_1410570A0(vm, out, true);
    if (g_LinksEnabled_14D41277E)
        AddLinks(self->second, out);
    return out;
}
} // namespace src_m20

// --- Merged from zqan_setkeyvalue.cpp ---
namespace src_m21 {
namespace
{
struct Vector { float x, y, z; };
struct Value
{
    union
    {
        const char* text;
        float scalar;
        int integer;
        bool boolean;
    };
    float third;
    short flags, type;
};
struct Entity
{
    struct Methods
    {
        void* prefix[0xe8 / 8];
        bool (*SetKeyValue)(Entity*, const char*, const char*);
    }* methods;
};
extern "C" int Strcmp_1411C3A50(const char*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" const char* TypeName_140716240(int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
}

// @decomp va=0x1407d6230 symbol=SetKeyValue_1407D6230 status=cleaned name=SetKeyValue subsys=animation
extern "C" DECOMP_NOINLINE bool SetKeyValue_1407D6230(Entity* self, const char* key, const Value& value)
{
    if (strcmp(key, "model") == 0)
    {
        Warning_1408DDB70("Use \"SetValueForModelKey( model )\" instead of \"kv.model = model\"\n");
        return false;
    }
    if (strcmp(key, "texture") == 0)
    {
        Warning_1408DDB70("Use \"SetValueForTextureKey( texture )\" instead of \"kv.texture = texture\"\n");
        return false;
    }
    if (Strcmp_1411C3A50(key, "effect_name") == 0)
    {
        Warning_1408DDB70("Use \"SetValueForEffectNameKey( effect_name )\" instead of \"kv.effect_name = effect_name\"\n");
        return false;
    }
    char buffer[256];

    switch (value.type)
    {
    case 1:
        Format_14047CBE0(buffer, sizeof(buffer), "%f", value.scalar);
        break;
    case 3:
    {
        Vector v = *reinterpret_cast<const Vector*>(&value);
        Format_14047CBE0(buffer, sizeof(buffer), "%f %f %f", v.x, v.y, v.z);
        break;
    }
    case 5:
        Format_14047CBE0(buffer, sizeof(buffer), "%d", value.integer);
        break;
    case 6:
        Format_14047CBE0(buffer, sizeof(buffer), value.boolean ? "1" : "0");
        break;
    case 34:
        return self->methods->SetKeyValue(self, key, value.text);
    default:
        Warning_1408DDB70("Tried to set field kv.%s to unsupported value type \"%s\"", key, TypeName_140716240(value.type));
        return false;
    }
    return self->methods->SetKeyValue(self, key, buffer);
}
} // namespace src_m21

// --- Merged from zqan_slotevent.cpp ---
namespace src_m22 {
namespace
{
struct Visual { byte pad[0x1300]; bool dirty; };
struct Target { byte pad[0x2a80]; Visual* visual; };
struct Entry { Target* entity; unsigned serial; byte pad[20]; };
struct Slots { byte pad[0x44]; unsigned handles[2]; };
struct Entity
{
    struct Methods
    {
        void* pad[0x848/8];
        Slots* (*SlotsFor)(Entity*);
    }* methods;
    byte pad[0xc8 - 8];
    unsigned handles[2];
    bool dirty[2];
};
struct Value { void* object; unsigned unused; u16 flags, type; };
extern "C" Entry g_Entities_141F33F58[];
extern "C" void* g_CallbackA_141723278;
extern "C" void* g_CallbackB_141723298;
extern "C" void* g_Script_14D4D9700;
extern "C" void* GetScriptObject_1407D9330(Entity*);
extern "C" void CallScript_141055BF0(void*, void*, Value*, int, void*, void*);
static FORCEINLINE void Invalidate(const unsigned& id)
{
    if (id == ~0u)
        return;
    Entry& entry = g_Entities_141F33F58[id & 0xffff];
    if (entry.serial == (id >> 16) && entry.entity && entry.entity->visual)
        entry.entity->visual->dirty = true;
}
}

// @decomp va=0x1407d44a0 symbol=HandleSlotEvent_1407D44A0 status=cleaned name=HandleSlotEvent subsys=animation
extern "C" DECOMP_NOINLINE void HandleSlotEvent_1407D44A0(Entity* self, int event)
{
    void* callback = nullptr;
    switch (event)
    {
    case 99:
    case 100:
    {
        unsigned i = event - 99;
        Invalidate(self->handles[i]);
        self->handles[i] = ~0u;
        return;
    }
    case 101:
    case 102:
    {
        unsigned i = event - 101;
        Invalidate(self->handles[i]);
        Invalidate(self->methods->SlotsFor(self)->handles[i]);
        self->handles[i] = ~0u;
        self->dirty[i] = true;
        return;
    }
    case 107:
        callback = g_CallbackA_141723278;
        break;
    case 108:
        callback = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(g_CallbackB_141723298))));
        break;
    default:
        return;
    }
    if (callback)
    {
        Value arg;
        void* object = GetScriptObject_1407D9330(self);
        arg.type = 35;
        arg.flags = 0;
        arg.object = object;
        CallScript_141055BF0(g_Script_14D4D9700, callback, &arg, 1, nullptr, nullptr);
    }
}
} // namespace src_m22

// --- Merged from zqan_storage.cpp ---
namespace src_m23 {
namespace AnimStorage
{
    struct IMemAlloc
    {
        virtual void v0() = 0;
        virtual void* Alloc(size_t sz) = 0;            // +0x08
        virtual void v2() = 0;
        virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
        virtual void v4() = 0;
        virtual void Free(void* p) = 0;                // +0x28
    };

    extern "C" IMemAlloc* g_pMemAlloc;
    extern "C" IMemAlloc* CreateGlobalMemAlloc();

    template<typename T>
    struct UtlMem
    {
        T* m_pMemory;           // +0x00
        s64 m_nAllocationCount; // +0x08
        s64 m_nGrowSize;        // +0x10

        FORCEINLINE void Purge()
        {
            if (m_nGrowSize >= 0)
            {
                if (m_pMemory)
                {
                    IMemAlloc* a = g_pMemAlloc;
                    if (!a)
                    {
                        a = CreateGlobalMemAlloc();
                        g_pMemAlloc = a;
                    }
                    a->Free(m_pMemory);
                    m_pMemory = nullptr;
                }
                m_nAllocationCount = 0;
            }
        }
    };

    extern "C" void Fn_1406b3190(void* p);
    extern "C" const char g_vtbl_1413EA028[];
    extern "C" void Fn_14083b410(void* p);
    struct Container
    {
        const char* vtbl;
        u8 pad08[0x10];
        UtlMem<u8> m_mem;
    };

}

using namespace AnimStorage;

// @decomp va=0x1407eccd0 symbol=AnimStorage_Destroy_1407ECCD0 status=cleaned name=sub_1407eccd0 subsys=animation
extern "C" DECOMP_NOINLINE void AnimStorage_Destroy_1407ECCD0(Container* __restrict self)
{
    Fn_1406b3190(&self->m_mem);
    self->m_mem.Purge();
    self->vtbl = g_vtbl_1413EA028;
    Fn_14083b410(&self->vtbl);
}
} // namespace src_m23
