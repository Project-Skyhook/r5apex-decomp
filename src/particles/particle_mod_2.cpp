// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include "mathlib/vector.h"
#include <cstring>
#include "vscript/script_instance.h"

// --- Merged from zqpt_arraytype.cpp ---
namespace src_m0 {
// Resolves inferred element/return types for native Squirrel array methods.

namespace
{
struct VM;
using Native = int (*)(VM*);
struct Type
{
    byte pad[12];
    int element;
};
struct Shared
{
    byte pad[0x4008];
    Type* integer;
    byte pad4010[0x1f8];
    byte* arena;
};
extern "C" int ArrayPop_140B1FCD0(VM*);
extern "C" int SQStack_ArrayTop(VM*);
extern "C" int RemoveScriptArrayEntry_140B1FF10(VM*);
extern "C" int ArrayRandom_140B20E30(VM*);
extern "C" int SQ_ArrayAppendNeg2GV(VM*);
extern "C" int ArrayContains_140B20EF0(VM*);
extern "C" int ArrayFind_140B20FD0(VM*);
extern "C" int ArrayExtend_140B1FB50(VM*);
extern "C" int SQVM_CheckArgTypeNX1(VM*);
extern "C" int SQVM_ArrayResizeGN2(VM*);
extern "C" int ArraySlice_140B209D0(VM*);
extern "C" int ArraySort_140B208F0(VM*);
extern "C" Type* MakeClosureType_140B354A0(Shared*, void*, Type**, int, int, bool);
}

// @decomp va=0x140b21560 symbol=ArrayNativeType_140B21560 status=cleaned name=ArrayNativeType subsys=particles
extern "C" DECOMP_NOINLINE Type* ArrayNativeType_140B21560(Shared* shared, Native function, void*,
    Type* __restrict array, Type** args, int* count, void*, bool* __restrict matched)
{
    *matched = true;
    Type* element = array + array->element;
    args[0] = array;
    *count = 1;
    if (function == ArrayPop_140B1FCD0 || function == SQStack_ArrayTop ||
        function == RemoveScriptArrayEntry_140B1FF10 || function == ArrayRandom_140B20E30)
        return element;
    if (function == SQ_ArrayAppendNeg2GV || function == ArrayContains_140B20EF0 ||
        function == ArrayFind_140B20FD0)
    {
        args[1] = element;
        *count = 2;
    }
    else if (function == ArrayExtend_140B1FB50)
    {
        args[1] = array;
        *count = 2;
    }
    else if (function == SQVM_CheckArgTypeNX1 || function == SQVM_ArrayResizeGN2)
    {
        args[1] = nullptr;
        args[2] = element;
        *count = 3;
    }
    else if (function == ArraySlice_140B209D0)
        return array;
    else if (function == ArraySort_140B208F0)
    {
        Type* comparator[3];
        comparator[0] = shared->integer;
        comparator[2] = element;
        comparator[1] = element;
        args[1] = MakeClosureType_140B354A0(shared, shared->arena + 0x3d3a0, comparator, 3, 0, false);
        *count = 2;
    }
    return nullptr;
}
} // namespace src_m0

// --- Merged from zqpt_attachment.cpp ---
namespace src_m1 {
// Particles: computes a world-space transform matrix for an entity attachment point.

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
struct Entity { void** methods; };
extern "C" bool GetTransform_140B45DD0(Entity*, int, float, Vector*, Vector*, Matrix*);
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

// @decomp va=0x140b45760 symbol=BuildAttachmentTransform_140B45760 status=cleaned name=BuildAttachmentTransform subsys=particles
extern "C" DECOMP_NOINLINE void BuildAttachmentTransform_140B45760(Entity* self, int index, Vector* origin, Vector* angles, Matrix* output)
{
    using Check = bool (*)(Entity*);
    if (reinterpret_cast<Check>(self->methods[0x2e8 / 8])(self))
    {
        angles->x = 0;
        angles->z = 0;
    }

    Matrix local;
    if (!GetTransform_140B45DD0(self, index, 0.f, nullptr, nullptr, &local))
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
} // namespace src_m1

// --- Merged from zqpt_attrib.cpp ---
namespace src_m2 {
// Particles: initializes the client particle attribute manager.


namespace ServerParticleAttributes
{
struct Buffer
{
    void* data;
    u64 capacity;
    u64 growth;
    volatile int count;
    FORCEINLINE Buffer() : data(nullptr), capacity(0), growth(0), count(0) {}
};
struct List
{
    void* data;
    int size, capacity, growth, used;
    int count;
    FORCEINLINE List(int initial = 0)
        : data(nullptr), size(0), capacity(0), growth(initial), used(0), count(0) {}
};
struct Attribute
{
    int type;
    const char* name;
    FORCEINLINE void Set(int kind, const char* label)
    {
        type = kind;
        name = label;
    }
};
struct __declspec(align(16)) Manager
{
    Buffer operators[8];
    void* context;
    List definitions;
    byte symbols[120];
    const char* table;
    List references;
    Buffer collections[4];
    void* pad;
    void* owner;
    List active, pending;
    u32 flags;
    bool updating;
    int state;
    byte gap[96];
    int count;
};
static_assert(offsetof(Manager, count) == 0x304, "Particle manager layout");
extern "C" Manager Manager_165788C30;
extern "C" Manager* Current_14D4E6D68;
extern "C" const char Table_1422D5068[];
extern "C" Attribute Attributes_14D4E6D70[25];
extern "C" void* SymbolTable_Init_14047FFF0(void*, int, u16, bool);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
}
using namespace ServerParticleAttributes;

// @decomp va=0x140b19ae0 symbol=InitParticleAttributes_140B19AE0 status=cleaned name=InitParticleAttributes subsys=particles
extern "C" DECOMP_NOINLINE Manager* InitParticleAttributes_140B19AE0(void*, int growSize)
{
    auto& manager = Manager_165788C30;
    new (manager.operators) Buffer[8];
    new (&manager.definitions) List(32);
    SymbolTable_Init_14047FFF0(manager.symbols, growSize, 32, true);
    new (&manager.references) List;
    new (manager.collections) Buffer[4];
    new (&manager.active) List;
    new (&manager.pending) List;
    Current_14D4E6D68 = &manager;
    manager.table = Table_1422D5068;
    manager.flags = 0x01010100;
    manager.context = nullptr;
    manager.state = 0;
    manager.owner = nullptr;
    manager.count = 0;
    manager.updating = false;

    auto& attributes = Attributes_14D4E6D70;
    Clear_14119FFD0(attributes, 0, sizeof(attributes));
    attributes[0].Set(1, "XYZ");
    attributes[1].Set(0, "LIFE_DURATION");
    attributes[2].Set(1, "PREV_XYZ");
    attributes[3].Set(0, "RADIUS");
    attributes[4].Set(0, "ROTATION");
    attributes[5].Set(0, "ROTATION_SPEED");
    attributes[6].Set(1, "TINT_RGB");
    attributes[7].Set(0, "ALPHA");
    attributes[8].Set(0, "CREATION_TIME");
    attributes[9].Set(0, "SEQUENCE_NUMBER");
    attributes[10].Set(0, "TRAIL_LENGTH");
    attributes[11].Set(2, "PARTICLE_ID");
    attributes[12].Set(0, "YAW");
    attributes[13].Set(0, "SEQUENCE_NUMBER1");
    attributes[14].Set(2, "HITBOX_INDEX");
    attributes[15].Set(1, "HITBOX_RELATIVE_XYZ");
    attributes[16].Set(0, "ALPHA2");
    attributes[17].Set(1, "SCRATCH_VEC");
    attributes[18].Set(1, "SCRATCH_FLOAT");
    attributes[19].Set(0, "NORMAL_SPIN");
    attributes[20].Set(0, "PITCH");
    attributes[21].Set(1, "NORMAL");
    attributes[22].Set(2, "DECAL_ID");
    attributes[23].Set(0, "COLOR_SCALE");
    attributes[24].Set(0, "RAMP_OFFSET");
    return &manager;
}
} // namespace src_m2

// --- Merged from zqpt_attributes.cpp ---
namespace src_m3 {
// Particles: copies particle attribute slots between indices.

namespace
{
struct AttributeSet
{
    float* fields[25];
    size_t stride[25];
};
}

// @decomp va=0x140f4e6c0 symbol=CopyParticleAttributes_140F4E6C0 status=cleaned name=CopyParticleAttributes subsys=particles
extern "C" DECOMP_NOINLINE void CopyParticleAttributes_140F4E6C0(AttributeSet* self, int from, int to)
{
    for (unsigned i = 0; i < 25; ++i)
    {
        switch (self->stride[i])
        {
        case 4:
            self->fields[i][to] = self->fields[i][from];
            break;
        case 12:
        {
            int src = (from >> 2) * 12 + (from & 3);
            int dst = (to >> 2) * 12 + (to & 3);
            self->fields[i][dst] = self->fields[i][src];
            self->fields[i][dst + 4] = self->fields[i][src + 4];
            self->fields[i][dst + 8] = self->fields[i][src + 8];
            break;
        }
        }
    }
}
} // namespace src_m3

// --- Merged from zqpt_batches.cpp ---
namespace src_m4 {
// Particles: appends a batch record with CUtlVector growth.

struct VecMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VecMemAlloc* g_pMemAlloc;
extern "C" VecMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAlloc* GetVecMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlVecStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetVecMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetVecMemAlloc()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVecBlock
{
    UtlVecStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                        // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

struct ParticleBatch
{
    u64 reserved[3];
    void* data;
    s64 capacity, grow;
    s32 length;
};

static FORCEINLINE void InitEntry(volatile ParticleBatch* entries, int index)
{
    entries[index].data = nullptr;
    entries[index].capacity = 0;
    entries[index].grow = 0;
    entries[index].length = 0;
}

// @decomp va=0x140b1c9c0 symbol=AddParticleBatch_140B1C9C0 status=cleaned name=AddParticleBatch subsys=particles
extern "C" DECOMP_NOINLINE int AddParticleBatch_140B1C9C0(UtlVecBlock<56>* __restrict self)
{
    const int index = self->m_Size;
    self->AddMultipleToTail(1);
    _ReadWriteBarrier();
    InitEntry(reinterpret_cast<ParticleBatch*>(self->m_Memory.m_pMemory), index);
    return index;
}
} // namespace src_m4

// --- Merged from zqpt_breakpoint.cpp ---
namespace src_m5 {
// Removes a Squirrel debugger breakpoint or sends an XML error if not found.

namespace
{
struct Tree
{
    void* head;
    size_t count;
};
struct Server
{
    byte pad[0xa0c];
    int depth;
    byte padA10[0x48];
    Tree points;
    byte padA68[0xf14 - 0xa68];
    char buffer[1024];
    unsigned used;
};
extern "C" const char g_CRLF_141334918[3];
extern "C" void** Find_140B29930(Tree*, void**, const void*);
extern "C" void** Erase_140B29A10(Tree*, void**, void*);
extern "C" bool SQDbgServer_BlockingSend(Server*, const char*, int);
extern "C" void StartElement_140B29370(Server*, const char*);
extern "C" void SetAttribute_140B294A0(Server*, const char*, const char*);
extern "C" void SQDbgServer_EndElem_140B296E0(Server*, const char*);

static FORCEINLINE bool Flush(Server* self)
{
    if (self->used)
    {
        if (!SQDbgServer_BlockingSend(self, self->buffer, self->used))
            return false;
        self->used = 0;
    }
    return true;
}

template<size_t N>
static FORCEINLINE void Write(Server* self, const char (&text)[N])
{
    const unsigned length = N - 1;
    if (self->used + length > sizeof(self->buffer))
    {
        if (!Flush(self))
            return;
        if (self->used + length > sizeof(self->buffer))
        {
            SQDbgServer_BlockingSend(self, text, length);
            return;
        }
    }
    memcpy(self->buffer + self->used, text, length);
    self->used += length;
}
}

// @decomp va=0x140b286b0 symbol=RemoveBreakpoint_140B286B0 status=cleaned name=RemoveBreakpoint subsys=particles
extern "C" DECOMP_NOINLINE void RemoveBreakpoint_140B286B0(Server* self, const void* key)
{
    void* item;
    Find_140B29930(&self->points, &item, key);
    if (item == self->points.head)
    {
        self->depth = -1;
        Write(self, "<?xml version='1.0' encoding='utf-8'?>");
        StartElement_140B29370(self, "error");
        SetAttribute_140B294A0(self, "desc", "the breakpoint doesn't exist");
        SQDbgServer_EndElem_140B296E0(self, "error");
        Write(self, g_CRLF_141334918);
        Flush(self);
    }
    else
        Erase_140B29A10(&self->points, &item, item);
}
} // namespace src_m5

// --- Merged from zqpt_collect.cpp ---
namespace src_m6 {
// Particles: collects dirty physics bodies into a tracking vector.

namespace ParticleQueue
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" void* Resize_140461330(void*, size_t);
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            s64 current = nNewSize - 1;
            nAllocationCount = current - current % nGrowSize + nGrowSize;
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

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        size_t bytes = m_nAllocationCount * ElemSize;
        u8* memory = m_pMemory;
        if (memory)
            m_pMemory = (u8*)Resize_140461330(memory, bytes);
        else
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(bytes);
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow(need);
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};

struct Body
{
    void* methods;
    void* object;
};
struct Entity
{
    byte pad[0x3b8];
    Body* body;
};
struct EntitySlot
{
    Entity* entity;
    byte pad[40];
};
extern "C" RecordVector<8> g_Objects_165DB2500;
extern "C" u64 g_Dirty_165DB1D00[256];
extern "C" EntitySlot g_Slots_14241F1A8[];
extern "C" void UpdateEntity_140B5DBE0(Entity*);

// @decomp va=0x140f61a30 symbol=CollectDirtyBodies_140F61A30 status=cleaned name=CollectDirtyBodies subsys=particles
extern "C" DECOMP_NOINLINE void CollectDirtyBodies_140F61A30()
{
    g_Objects_165DB2500.m_Size = 0;
    unsigned word = ~0u;
    u64 bits = 0;
    for (;;)
    {
        while (!bits)
        {
            if (++word == 256)
            {
                memset(g_Dirty_165DB1D00, 0, sizeof(g_Dirty_165DB1D00));
                return;
            }
            bits = g_Dirty_165DB1D00[word];
        }
        int bit = int(__popcnt64((bits - 1) & ~bits));
        bits &= ~_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(1) << bit));
        int id = word * 64 + bit;
        EntitySlot* slot = &g_Slots_14241F1A8[id];
        if (!slot || !slot->entity)
            continue;
        Entity* entity = slot->entity;
        Body* body = entity->body;
        if (body)
        {
            UpdateEntity_140B5DBE0(entity);
            void* object = body->object;
            *reinterpret_cast<void**>(g_Objects_165DB2500.AddToTail()) = object;
        }
    }
}
}
} // namespace src_m6

// --- Merged from zqpt_collision_group.cpp ---
namespace src_m7 {
// Particles/physics: resolves a collision group entry.

namespace CollisionGroups
{
static FORCEINLINE int Compare(const char* left, const char* right)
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
}
using namespace CollisionGroups;

struct CollisionGroup
{
    const char* name;
    int id;
};
extern "C" const CollisionGroup g_CollisionGroups_141725AF0[4];

// @decomp va=0x140bc0ef0 symbol=GetCollisionGroup_140BC0EF0 status=cleaned name=GetCollisionGroup subsys=particles
extern "C" DECOMP_NOINLINE int GetCollisionGroup_140BC0EF0(void*, const char* name)
{
    for (unsigned i = 0; i < 4; ++i)
    {
        if (!Compare(g_CollisionGroups_141725AF0[i].name, name))
            return g_CollisionGroups_141725AF0[i].id;
    }
    return 0;
}
} // namespace src_m7

// --- Merged from zqpt_construct.cpp ---
namespace src_m8 {
// Particles: initializes a particle collection and tracks live byte usage.

namespace
{
struct ParticleCollection
{
    const void* methods;
    byte fields[0x748];
};

extern "C" const byte ParticleCollectionMethods_1414D5338;
extern "C" void* FillMemory_14119FFD0(void*, int, size_t);
extern "C" volatile s64 g_ParticleCollectionBytes_14D4E6D60;
extern "C" u16 g_NextParticleCollectionId_16981CFF0;

template <typename T>
FORCEINLINE T __unaligned& Field(ParticleCollection* collection, size_t offset)
{
    return *reinterpret_cast<T __unaligned*>(reinterpret_cast<byte*>(collection) + offset);
}
}

// @decomp va=0x140b12350 symbol=ConstructParticleCollection_140B12350 status=cleaned name=ConstructParticleCollection subsys=particles
extern "C" DECOMP_NOINLINE ParticleCollection* ConstructParticleCollection_140B12350(ParticleCollection* collection, s64 bytes)
{
    static_cast<volatile ParticleCollection*>(collection)->methods = &ParticleCollectionMethods_1414D5338;
    Field<u64>(collection, 0x18) = 0;
    Field<u64>(collection, 0x10) = 0;
    Field<u64>(collection, 0x20) = 0;
    Field<u64>(collection, 0x90) = 0;
    Field<u64>(collection, 0x88) = 0;
    Field<u64>(collection, 0x98) = 0;
    Field<volatile u64>(collection, 0x1a0) = 0;

    const void* methods = static_cast<volatile ParticleCollection*>(collection)->methods;
    FillMemory_14119FFD0(collection, 0, sizeof(*collection));
    collection->methods = methods;
    Field<float>(collection, 0x714) = 1.f;
    Field<byte>(collection, 0x1cc) = 0;
    Field<float>(collection, 0x1d0) = 1000000.f;
    Field<float>(collection, 0x1d4) = 1000000.f;
    Field<float>(collection, 0x1d8) = 1000000.f;
    Field<float>(collection, 0x1dc) = -1000000.f;
    Field<float>(collection, 0x1e0) = -1000000.f;
    Field<float>(collection, 0x1e4) = -1000000.f;
    Field<float>(collection, 0x60) = .05f;
    Field<float>(collection, 0x64) = .05f;
    Field<u64>(collection, 0x68) = 0x41a00000;
    Field<s64>(collection, 0xe8) = bytes;
    _InterlockedExchangeAdd64(&g_ParticleCollectionBytes_14D4E6D60, bytes);

    const u16 id = g_NextParticleCollectionId_16981CFF0;
    Field<u32>(collection, 0x6f0) = 5;
    Field<float>(collection, 0x140) = 1.f;
    Field<float>(collection, 0x144) = 1.f;
    Field<float>(collection, 0x148) = 1.f;
    static_cast<volatile u16&>(Field<u16>(collection, 0x1c0)) = id;
    Field<u16>(collection, 0xab) = 0;
    Field<u32>(collection, 0x58) = 0;
    Field<byte>(collection, 0xad) = 0;
    Field<u64>(collection, 0x150) = 0;
    Field<byte>(collection, 0x28) = 0;
    Field<u64>(collection, 0x40) = 0;
    Field<u32>(collection, 0x48) = 0;
    Field<u16>(collection, 0xaf) = 0;
    Field<byte>(collection, 0xa9) = 0;
    Field<u64>(collection, 0x74) = 0;
    Field<u32>(collection, 0x7c) = 0;
    Field<byte>(collection, 0xb1) = 0;
    Field<u16>(collection, 0x138) = 0;
    Field<byte>(collection, 0xc0) = 0;
    Field<u64>(collection, 0xc4) = 0;
    Field<u32>(collection, 0xe4) = 0;
    Field<u64>(collection, 0xb8) = 0;
    g_NextParticleCollectionId_16981CFF0 = id + 1;

    Field<int>(collection, 0x13c) = -1;
    Field<float>(collection, 0x80) = 1.f;
    Field<float>(collection, 0x84) = 1.f;
    Field<u64>(collection, 0xcc) = 0x3f800000;
    Field<u64>(collection, 0xd4) = 0x41c80000;
    Field<float>(collection, 0xdc) = .5f;
    Field<byte>(collection, 0xe0) = 1;
    Field<int>(collection, 0x134) = -1;
    return collection;
}
} // namespace src_m8

// --- Merged from zqpt_convex_view.cpp ---
namespace src_m9 {
// Particles/physics: processes convex geometry data.

namespace
{
struct ConvexGeometryData
{
    u8 pad_00[0x2e9c];
    Vector origin;
    u8 pad_2ea8[0x10];
    const void* vertices;
    u32 vertexCount;
    const void* polygons;
    u32 polygonCount;
    const void* edges;
    u32 edgeCount;
};

struct ConvexPolyView
{
    u32 vertexCount;
    u32 edgeCount;
    u32 polygonCount;
    Vector origin;
    const void* vertices;
    const void* edges;
    const void* polygons;
    u8 flags[2];
};

}

namespace
{
struct GeometryAllocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(const void*) = 0;
};

static GeometryAllocator* g_geometryAllocator;
}

extern "C" GeometryAllocator* CreateGlobalMemAlloc();

namespace
{
struct ConvexScratch
{
    ConvexPolyView view;
    u8 workspace[0x1400];
};

struct GeometryOperation
{
    u8 pad_00[4];
    s32 kind;
    u8 pad_08[0x18];
    ConvexPolyView current;
};
}

extern "C" void ProcessConvexViews_140F534B0(
    GeometryOperation* operation, ConvexPolyView* current, ConvexScratch* input);

// @decomp va=0x140f68350 symbol=ProcessConvexGeometry_140F68350 status=cleaned name=ProcessConvexGeometry subsys=particles
extern "C" DECOMP_NOINLINE void ProcessConvexGeometry_140F68350(
    GeometryOperation* operation, const volatile ConvexGeometryData* geometry)
{
    const void* vertices = geometry->vertices;
    const u32 vertexCount = geometry->vertexCount;
    const void* polygons = geometry->polygons;
    const u32 polygonCount = geometry->polygonCount;
    const void* edges = geometry->edges;
    const u32 edgeCount = geometry->edgeCount;
    const f32 x = geometry->origin.x;
    const f32 y = geometry->origin.y;
    const f32 z = geometry->origin.z;

    if (vertices && vertexCount && polygons && polygonCount && edges && edgeCount)
    {
        ConvexScratch input;
        std::memset(&input, 0, sizeof(input));

        input.view.origin.x = x;
        input.view.origin.y = y;
        input.view.origin.z = z;
        input.view.vertexCount = vertexCount;
        input.view.polygonCount = polygonCount;
        input.view.edgeCount = edgeCount;
        input.view.polygons = polygons;
        input.view.edges = edges;
        input.view.vertices = vertices;
        input.view.flags[0] = 0;
        input.view.flags[1] = 0;

        u8 ownsVertices = 0;
        if (operation->kind == 23)
        {
            ProcessConvexViews_140F534B0(operation, &operation->current, &input);
            ownsVertices = input.view.flags[0];
            vertices = input.view.vertices;
        }
        if (vertices && ownsVertices)
        {
            if (!g_geometryAllocator)
                g_geometryAllocator = CreateGlobalMemAlloc();

            g_geometryAllocator->Free(vertices);
        }
    }
}
} // namespace src_m9

// --- Merged from zqpt_cross.cpp ---
namespace src_m10 {
// Debug overlay: draws a 3D cross marker bounded by mins and maxs.

namespace
{
struct Vector { float x, y, z; };

struct DebugOverlay
{
    struct Methods
    {
        void* slots[5];
        void (*Line)(DebugOverlay*, const Vector&, const Vector&, int, int, int, bool, float);
    }* methods;
};
extern "C" DebugOverlay* g_Overlay_14D4ECC50;

static FORCEINLINE void Line(const Vector& start, const Vector& end, int r, int g, int b, bool noDepthTest, float duration)
{
    if (g_Overlay_14D4ECC50)
        g_Overlay_14D4ECC50->methods->Line(g_Overlay_14D4ECC50, start, end, r, g, b, noDepthTest, duration);
}
}

// @decomp va=0x140b76c60 symbol=Cross3D_140B76C60 status=cleaned name=NDebugOverlay_Client::Cross3D subsys=particles
extern "C" DECOMP_NOINLINE void Cross3D_140B76C60(const Vector& origin, const Vector& mins, const Vector& maxs,
    int r, int g, int b, bool noDepthTest, float duration)
{
    Vector start = {origin.x + mins.x, origin.y + mins.y, origin.z + mins.z};
    Vector end = {origin.x + maxs.x, origin.y + maxs.y, origin.z + maxs.z};
    Line(start, end, r, g, b, noDepthTest, duration);

    float dx = maxs.x - mins.x;
    start.x += dx;
    end.x -= dx;
    Line(start, end, r, g, b, noDepthTest, duration);

    float dy = maxs.y - mins.y;
    start.y += dy;
    end.y -= dy;
    Line(start, end, r, g, b, noDepthTest, duration);

    dx = maxs.x - mins.x;
    start.x -= dx;
    end.x += dx;
    Line(start, end, r, g, b, noDepthTest, duration);
}
} // namespace src_m10

// --- Merged from zqpt_damage.cpp ---
namespace src_m11 {
namespace ServerDamage
{
using namespace ScriptBinding;

struct DamageInfo
{
    byte padding[0x34];
    u16 symbol;
    byte reserved[0x3e];
    int flags;
};

extern "C" const SQTypeTag g_DamageInfoType_142348D70;
extern "C" const char g_InvalidDamageInfo_14143F260[];

// @decomp va=0x140BC4E20 symbol=HasDamageFlags_140BC4E20 status=cleaned name=sub_140BC4E20 subsys=particles
extern "C" DECOMP_NOINLINE int HasDamageFlags_140BC4E20(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    int mask = args[2].type == 0x05000002 ? args[2].integer : int(args[2].number);
    void* instance;
    int result;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        DamageInfo* info = static_cast<DamageInfo**>(instance)[1];
        result = (info->flags & mask) == mask;
    }
    else
    {
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
        result = 0;
    }
    SQ_PushBool_141061CD0(vm, result);
    return Finish(vm, 1);
}
}
} // namespace src_m11

// --- Merged from zqpt_damage_ops.cpp ---
namespace src_m12 {
using namespace ScriptBinding;

extern "C" const SQTypeTag g_DamageInfoType_142348D70;
extern "C" const char g_InvalidDamageInfo_14143F260[];

// @decomp va=0x140bc4aa0 symbol=DamageInfo_SetFlags_bc4aa0 status=cleaned name=sub_140bc4aa0 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_SetFlags_bc4aa0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            *reinterpret_cast<int*>(info + 0x5c) = value;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}

// @decomp va=0x140bc48c0 symbol=DamageInfo_SetType_bc48c0 status=cleaned name=sub_140bc48c0 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_SetType_bc48c0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            *reinterpret_cast<int*>(info + 0x60) = value;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}

// @decomp va=0x140bc4a00 symbol=DamageInfo_AddFlags_bc4a00 status=cleaned name=sub_140bc4a00 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_AddFlags_bc4a00(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            *reinterpret_cast<int*>(info + 0x5c) |= value;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}

// @decomp va=0x140bc4960 symbol=DamageInfo_RemoveFlags_bc4960 status=cleaned name=sub_140bc4960 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_RemoveFlags_bc4960(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            *reinterpret_cast<int*>(info + 0x5c) &= ~value;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}

// @decomp va=0x140bc4580 symbol=DamageInfo_SetId_bc4580 status=cleaned name=sub_140bc4580 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_SetId_bc4580(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        *reinterpret_cast<int*>(info + 0x7c) = value;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}

// @decomp va=0x140bc4bd0 symbol=DamageInfo_SetBool_bc4bd0 status=cleaned name=sub_140bc4bd0 subsys=particles
extern "C" DECOMP_NOINLINE int DamageInfo_SetBool_bc4bd0(VM* vm)
{
    const Value* args = vm->args;
    Value arg = args[1];
    int value = args[2].integer;
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            *reinterpret_cast<bool*>(info + 0x36) = value != 0;
    }
    else
        SQ_ReportError_1408DDB70(g_InvalidDamageInfo_14143F260);
    return Finish(vm, 0);
}
} // namespace src_m12

// --- Merged from zqpt_decoy.cpp ---
namespace src_m13 {
// Marks a player decoy as dissolving, fires CodeCallback_PlayerDecoyDissolve, and sets end time.

namespace
{
struct Entity
{
    void (**methods)(Entity*, void*);
    byte pad08[0x50];
    short index;
    byte pad5A[0x48c - 0x5a];
    int health;
    byte pad490[0x11f0 - 0x490];
    int state;
    unsigned flags;
    byte pad11F8[0x20];
    float endTime;
    byte pad121C[8];
    unsigned first, second;
};
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad14[0x78 - 0x14];
    byte* data;
};
struct Vector { float x, y, z; Vector() : x(0), y(0), z(0) {} };
struct Slot { Entity* entity; unsigned serial; byte reserved[36]; };
struct Callback { unsigned tag; };
struct ScriptArg
{
    union { void* object; int value; };
    int length;
    union { int type; struct { short flags; short kind; }; };
};
struct VM
{
    byte reserved[0x60];
    byte* shared;
};
struct ScriptVM { void* methods; VM* vm; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Slot g_Slots_14241F1A8[];
extern "C" ScriptVM* g_VM_14D4EA680;
extern "C" Callback* FindCallback_141055900(ScriptVM*, const char*, const char*, int);
extern "C" void* ScriptHandle_140B5EB70(Entity*);
extern "C" void InvokeCallback_141055BF0(ScriptVM*, Callback*, ScriptArg*, int, ScriptArg*, void*);
extern "C" void Unlink_140B34440(void*, Callback*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void Fade_140CCB3E0(Entity*, float, int, const Vector&, int, bool);

static FORCEINLINE void MarkChanged(Entity* self)
{
    if (self->index != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_Globals_14D4EC368->data + 0x40) + self->index, 0x200);
}

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    Slot& slot = g_Slots_14241F1A8[u16(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

static FORCEINLINE void Notify(Entity* self, const char* name, int state)
{
    Callback* callback = FindCallback_141055900(g_VM_14D4EA680, name, "void functionref( entity, int )", 0);
    if (callback)
    {
        ScriptArg result;
        result.flags = 0;
        result.kind = 0;
        result.object = nullptr;
        ScriptArg args[2];
        args[0].object = ScriptHandle_140B5EB70(self);
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].object = nullptr;
        args[1].flags = 0;
        args[1].kind = 5;
        args[1].value = state;
        InvokeCallback_141055BF0(g_VM_14D4EA680, callback, args, 2, &result, nullptr);
        if (callback->tag & 0x8000000)
            Unlink_140B34440(g_VM_14D4EA680->vm->shared + 0x4050, callback);
        Free_14117FCF0(callback, 16);
    }

    float time0 = g_Globals_14D4EC368->time;
    Fade_140CCB3E0(self, time0, 3, Vector{}, 0, false);
    if (self->first != ~0u)
    {
        Entity* child = Resolve(self->first);
        float time1 = g_Globals_14D4EC368->time;
        Fade_140CCB3E0(child, time1, 6, Vector{}, 0, false);
    }
    if (self->second != ~0u)
    {
        Entity* child = Resolve(self->second);
        float time2 = g_Globals_14D4EC368->time;
        Fade_140CCB3E0(child, time2, 6, Vector{}, 0, false);
    }
}
}

// @decomp va=0x140bd9f10 symbol=DissolveDecoy_140BD9F10 status=cleaned name=DissolveDecoy subsys=particles
extern "C" DECOMP_NOINLINE void DissolveDecoy_140BD9F10(Entity* self)
{
    unsigned flags = self->flags;
    if (flags & 2)
        return;
    unsigned updated = flags | 2;
    if (flags != updated)
    {
        MarkChanged(self);
        self->flags = updated;
    }
    Notify(self, "CodeCallback_PlayerDecoyDissolve", self->state);
    self->endTime = g_Globals_14D4EC368->time + 3.0f;
}
} // namespace src_m13

// --- Merged from zqpt_delete.cpp ---
namespace src_m14 {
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
    byte pad[0x58];
    short number;
    byte pad2[0x68 - 0x5a];
    const char* model;
    byte pad3[0xfe0 - 0x70];
    int sequence;
    byte pad4[0x1048 - 0xfe4];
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
extern "C" const char* GetSequence_140B4CCF0(Entity*, int);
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

// @decomp va=0x140b506b0 symbol=QueuePropDeletion_140B506B0 status=cleaned name=QueuePropDeletion subsys=particles
extern "C" DECOMP_NOINLINE void QueuePropDeletion_140B506B0(Entity* self,const char* options,bool append)
{
    if (!options || !strcmp(options,""))
    {
        const char* model = self->model;
        ScriptError_1408DDB70("No Parameter specified for event AE_SV_CREATE_PROP. Trying to destroy prop on model '%s' with sequence '%s'\n",
            model, GetSequence_140B4CCF0(self,self->sequence));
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
        const char* model = self->model;
        ScriptError_1408DDB70("No string identifier specified for anim prop deletion. Trying to destroy prop on model '%s' with sequence '%s'\n",
            model, GetSequence_140B4CCF0(self,self->sequence));
        return;
    }
    if (append)
        Format_140269CA0(identifier,"%s_%d",identifier,self->number != -1 ? self->number : 0);
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* mem = g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538,sizeof(PropEvent));
    auto* event = mem ? Init_1407CB980(mem) : nullptr;
    event->index = -1;
    event->type = 1;
    CopyIdentifier(event->name,identifier);
    self->events[self->count] = event;
    ++self->count;
}
} // namespace src_m14

// --- Merged from zqpt_destroy_manager.cpp ---
namespace src_m15 {
// Particles: clears lists and tears down the global particle manager.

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
struct Vector
{
    Storage memory;
    int count;
};
struct Group
{
    void* key;
    Vector items;
};
struct Entry;

extern "C" Vector g_List_165788EA8;
extern "C" Vector g_List_165788E88;
extern "C" Vector g_Lists_165788DF8[4];
extern "C" Vector g_Groups_165788DD8;
extern "C" Entry g_Entry_165788D38;
extern "C" Vector g_Lists_165788C30[8];
extern "C" void ShutdownParticleManager_140B1A260();
extern "C" void DestroyEntry_1402B00D0(Entry*);
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE void Purge(Storage& memory)
{
    if (memory.grow < 0)
        return;
    if (memory.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, memory.data);
        memory.data = nullptr;
    }
    memory.capacity = 0;
}

static FORCEINLINE void Clear(Vector& list)
{
    list.count = 0;
    Purge(list.memory);
    Purge(list.memory);
}

template<size_t N>
static FORCEINLINE void ClearArray(Vector (&lists)[N])
{
    size_t n = N;
    Vector* end = lists + N;
    do
    {
        --end;
        --n;
        Clear(*end);
    } while (n);
}
}

// @decomp va=0x140b19e40 symbol=DestroyParticleManager_140B19E40 status=cleaned name=DestroyParticleManager subsys=particles
extern "C" DECOMP_NOINLINE void DestroyParticleManager_140B19E40()
{
    ShutdownParticleManager_140B1A260();
    Clear(g_List_165788EA8);
    Clear(g_List_165788E88);
    ClearArray(g_Lists_165788DF8);
    for (int i = g_Groups_165788DD8.count - 1; i >= 0; --i)
    {
        Group& group = static_cast<Group*>(g_Groups_165788DD8.memory.data)[i];
        Clear(group.items);
    }
    Clear(g_Groups_165788DD8);
    DestroyEntry_1402B00D0(&g_Entry_165788D38);
    ClearArray(g_Lists_165788C30);
}
} // namespace src_m15

// --- Merged from zqpt_destroy_queued.cpp ---
namespace src_m16 {
// Particles: releases owned entries and clears the queued particle manager.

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
struct Vector
{
    Storage memory;
    int count;
};
struct Group
{
    void* key;
    Vector items;
};
struct Entry
{
    byte data[0x88];
    Vector items;
};
struct CommandBuffer
{
    void* reserved;
    byte* buffer;
    u32 cursor;
};
struct Work
{
    void (*callback)(void*);
    void* target;
};
extern "C" void* g_Manager_14D4ECFE0;
extern "C" void* g_Target_14D4ECFD8;
extern "C" Entry* g_Owned_165DB1A40;
extern "C" bool g_Queued_165DB1BD8;
extern "C" void DestroyElement_140B0C730(void*);
extern "C" void FreeSized_14117FCF0(void*, size_t);
extern "C" void ExecuteWork_1402A0370(CommandBuffer*);
extern "C" void ReleaseTarget_140AA8370(void*);
extern "C" CommandBuffer* (*g_pfnReserve_14C1DF318)(void(*)(CommandBuffer*), u32, u32);
extern "C" void (*g_pfnCommit_14C1DF328)(u32);
extern "C" void (*g_pfnFlush_14C1DF330)();

extern "C" Vector g_List_165DB1BB8;
extern "C" Vector g_List_165DB1B98;
extern "C" Vector g_Lists_165DB1B08[4];
extern "C" Vector g_Groups_165DB1AE8;
extern "C" Entry g_Entry_165DB1A48;
extern "C" Vector g_Lists_165DB1940[8];
extern "C" void ShutdownParticleManager_140F4F5D0();
extern "C" void DestroyEntry_1402B00D0(Entry*);
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE void Purge(Storage& memory)
{
    if (memory.grow < 0)
        return;
    if (memory.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, memory.data);
        memory.data = nullptr;
    }
    memory.capacity = 0;
}

static FORCEINLINE void Clear(Vector& list)
{
    list.count = 0;
    Purge(list.memory);
    Purge(list.memory);
}

template<size_t N>
static FORCEINLINE void ClearArray(Vector (&lists)[N])
{
    size_t n = N;
    Vector* end = lists + N;
    do
    {
        --end;
        --n;
        Clear(*end);
    } while (n);
}
}

// @decomp va=0x140f4ecf0 symbol=DestroyParticleManager_140F4ECF0 status=cleaned name=DestroyParticleManager subsys=particles
extern "C" DECOMP_NOINLINE void DestroyParticleManager_140F4ECF0()
{
    g_Manager_14D4ECFE0 = nullptr;
    ShutdownParticleManager_140F4F5D0();
    Entry* owned = g_Owned_165DB1A40;
    if (owned)
    {
        int count = owned->items.count;
        for (int i = 0; i < count; ++i)
        {
            void* item = static_cast<void**>(owned->items.memory.data)[i];
            if (item)
            {
                DestroyElement_140B0C730(item);
                FreeSized_14117FCF0(item, 0x3e0);
            }
        }
        Clear(owned->items);
        DestroyEntry_1402B00D0(owned);
        FreeSized_14117FCF0(owned, sizeof(Entry));
        g_Owned_165DB1A40 = nullptr;
    }
    if (g_Queued_165DB1BD8 && g_Target_14D4ECFD8)
    {
        void* target = g_Target_14D4ECFD8;
        CommandBuffer* buffer = g_pfnReserve_14C1DF318(ExecuteWork_1402A0370, sizeof(Work), 7);
        Work* work = reinterpret_cast<Work*>(buffer->buffer + buffer->cursor);
        work->callback = ReleaseTarget_140AA8370;
        work->target = target;
        g_pfnCommit_14C1DF328(sizeof(Work));
        g_pfnFlush_14C1DF330();
        g_Target_14D4ECFD8 = nullptr;
    }
    Clear(g_List_165DB1BB8);
    Clear(g_List_165DB1B98);
    ClearArray(g_Lists_165DB1B08);
    for (int i = g_Groups_165DB1AE8.count - 1; i >= 0; --i)
    {
        Group& group = static_cast<Group*>(g_Groups_165DB1AE8.memory.data)[i];
        Clear(group.items);
    }
    Clear(g_Groups_165DB1AE8);
    DestroyEntry_1402B00D0(&g_Entry_165DB1A48);
    ClearArray(g_Lists_165DB1940);
}
} // namespace src_m16

// --- Merged from zqpt_draw_axes.cpp ---
namespace src_m17 {
// Debug overlay: draws oriented coordinate axes from an angle matrix.

namespace
{
struct Vector
{
    float x, y, z;
};

struct Matrix
{
    float rows[3][4];
};

extern "C" const __m128i g_QuadrantParity_1415BCD60;
extern "C" const __m128i g_QuadrantSign_1415BCDB0;
extern "C" const __m128 g_AngleScale_1415BD260;
extern "C" const __m128 g_QuarterTurnScale_1415BDA30;
extern "C" const __m128 g_Sine0_1415BDD80;
extern "C" const __m128 g_Sine1_1415BD320;
extern "C" const __m128 g_Sine2_1415BDE10;
extern "C" const __m128 g_Sine3_1415BD560;
extern "C" const __m128 g_Cosine0_1415BD220;
extern "C" const __m128 g_Cosine1_1415BDD90;
extern "C" const __m128 g_Cosine2_1415BD3C0;
extern "C" const __m128 g_Cosine3_1415BDDE0;
extern "C" const __m128 g_One_141312BB0;
extern "C" const __m128 g_MatrixSigns0_141312BE0;
extern "C" const __m128 g_MatrixSigns1_141312C30;

static DECOMP_NOINLINE void AngleMatrix_14042CFC0(const Vector* angles, Matrix* matrix)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(angles)));
    __m128 degrees = _mm_movelh_ps(xy, _mm_load_ss(&angles->z));
    __m128 turns = _mm_mul_ps(_mm_mul_ps(degrees, g_AngleScale_1415BD260), g_QuarterTurnScale_1415BDA30);
    __m128i nearest = _mm_cvtps_epi32(turns);
    __m128i sinSign = _mm_slli_epi32(_mm_and_si128(nearest, g_QuadrantSign_1415BCDB0), 30);
    __m128i cosSign = _mm_slli_epi32(_mm_and_si128(_mm_add_epi32(nearest, g_QuadrantParity_1415BCD60),
                                                  g_QuadrantSign_1415BCDB0), 30);
    __m128 mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(nearest, g_QuadrantParity_1415BCD60),
                                                  _mm_setzero_si128()));
    __m128 offset = _mm_sub_ps(turns, _mm_cvtepi32_ps(nearest));
    __m128 square = _mm_mul_ps(offset, offset);
    __m128 sin = _mm_add_ps(_mm_mul_ps(g_Sine0_1415BDD80, square), g_Sine1_1415BD320);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine2_1415BDE10);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine3_1415BD560);
    sin = _mm_add_ps(_mm_mul_ps(sin, offset), offset);
    __m128 cos = _mm_add_ps(_mm_mul_ps(g_Cosine0_1415BD220, square), g_Cosine1_1415BDD90);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine2_1415BD3C0);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine3_1415BDDE0);
    cos = _mm_sub_ps(g_One_141312BB0, _mm_sub_ps(square, _mm_mul_ps(cos, square)));
    __m128 sine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(mask, sin), _mm_andnot_ps(mask, cos)), _mm_castsi128_ps(sinSign));
    __m128 cosine = _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(mask, sin), _mm_and_ps(mask, cos)), _mm_castsi128_ps(cosSign));

    __m128 pitchRoll = _mm_shuffle_ps(sine, cosine, 0x88);
    __m128 axes = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pitchRoll), 0x82));
    __m128 high = _mm_movehl_ps(cosine, sine);
    __m128 factors = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x63));
    __m128 diagonals = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x49)),
                                  g_MatrixSigns0_141312BE0);
    __m128 sineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sine), 0x55));
    __m128 cosineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(cosine), 0x55));
    __m128 products = _mm_mul_ps(axes, factors);
    _mm_storeu_ps(matrix->rows[0], _mm_sub_ps(_mm_mul_ps(cosineYaw, products), _mm_mul_ps(sineYaw, diagonals)));
    _mm_storeu_ps(matrix->rows[1], _mm_add_ps(_mm_mul_ps(cosineYaw, diagonals), _mm_mul_ps(sineYaw, products)));
    __m128 last = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(axes), 0x4e));
    _mm_storeu_ps(matrix->rows[2], _mm_xor_ps(_mm_mul_ps(last, factors), g_MatrixSigns1_141312C30));
}

extern "C" void DrawAxes_140B78690(const Vector*, const Vector*, const Vector*, float,
    int, int, int, int, bool, float);
}

// @decomp va=0x140b785b0 symbol=DrawOrientedAxes_140B785B0 status=cleaned name=DrawOrientedAxes subsys=particles
extern "C" DECOMP_NOINLINE void DrawOrientedAxes_140B785B0(const Vector* origin, const Vector* angles,
    float radius, int red, int green, int blue, int alpha, bool, float duration)
{
    Matrix matrix;
    AngleMatrix_14042CFC0(angles, &matrix);
    Vector up, left;
    up.x = matrix.rows[0][2];
    up.y = matrix.rows[1][2];
    up.z = matrix.rows[2][2];
    left.x = matrix.rows[0][1];
    left.y = matrix.rows[1][1];
    left.z = matrix.rows[2][1];
    DrawAxes_140B78690(origin, &up, &left, radius, red, green, blue, alpha, true, duration);
}
} // namespace src_m17

// --- Merged from zqpt_event_registry.cpp ---
namespace src_m18 {
// Particles: registers and indexes shared event names.

namespace ServerAnimationEvents
{
struct Event
{
    int id;
    int type;
    u16 symbol;
    u16 isPrivate;
};
struct EventList
{
    Event* entries;
    byte storage[16];
    int count;
};
struct StudioEvent
{
    float cycle;
    u16 reserved;
    u16 id;
    int type;
    char options[256];
    int nameOffset;
};
struct Sequence
{
    byte padding[12];
    int flags;
    byte reserved[8];
    int count;
    int eventOffset;
};
extern "C" int g_HighestEvent_14D4E6F44;
extern "C" EventList g_Events_165789410;
extern "C" void* g_EventNames_1657895A0;
extern "C" int FindName_140C95E10(void**, const char*);
extern "C" int AppendVectorSlot_140842EA0(EventList*);
extern "C" u16 InsertName_1401B4CB0(void*, const char*, int*);

static FORCEINLINE Event* FindByName(const char* name)
{
    int index = FindName_140C95E10(&g_EventNames_1657895A0, name);
    return index < 0 ? nullptr : &g_Events_165789410.entries[index];
}

static FORCEINLINE Event* FindById(int id)
{
    for (int i = 0; i < g_Events_165789410.count; ++i)
        if (g_Events_165789410.entries[i].id == id)
            return &g_Events_165789410.entries[i];
    return nullptr;
}

static FORCEINLINE Event* AddEvent(const char* name, int id, int type, bool isPrivate)
{
    int index = AppendVectorSlot_140842EA0(&g_Events_165789410);
    Event* __restrict event = &g_Events_165789410.entries[index];
    int symbolIndex = index;
    event->id = id;
    event->symbol = InsertName_1401B4CB0(g_EventNames_1657895A0, name, &symbolIndex);
    int highest = g_HighestEvent_14D4E6F44;
    event->isPrivate = isPrivate;
    event->type = type;
    g_HighestEvent_14D4E6F44 = id > highest ? id : highest;
    return event;
}

// @decomp va=0x140b880e0 symbol=RegisterSharedEvent_140B880E0 status=cleaned name=RegisterSharedEvent subsys=particles
extern "C" DECOMP_NOINLINE bool RegisterSharedEvent_140B880E0(const char* name, int id, int type)
{
    if (FindByName(name) || FindById(id))
        return false;
    AddEvent(name, id, type, false);
    return true;
}

static FORCEINLINE int RegisterPrivateEvent(const char* name)
{
    if (Event* event = FindByName(name))
        return event->isPrivate ? event->id : -1;
    return AddEvent(name, g_HighestEvent_14D4E6F44 + 1, 1, true)->id;
}

// @decomp va=0x140b401b0 symbol=IndexEvents_140B401B0 status=cleaned name=IndexEvents subsys=particles
extern "C" DECOMP_NOINLINE void IndexEvents_140B401B0(Sequence* desc)
{
    if (!desc->count)
        return;
    desc->flags |= 0x2000;
    for (int i = 0; i < desc->count; ++i)
    {
        StudioEvent* event = reinterpret_cast<StudioEvent*>(reinterpret_cast<byte*>(desc) + desc->eventOffset) + i;
        if (!event || !(event->type & 0x400))
            continue;
        const char* name = reinterpret_cast<const char*>(event) + event->nameOffset;
        Event* found = FindByName(name);
        int id = found ? found->id : -1;
        if (id != -1)
        {
            event->id = u16(id);
            Event* info = FindById(id);
            event->type |= info ? info->type : -1;
        }
        else
            event->id = u16(RegisterPrivateEvent(name));
    }
}
}
} // namespace src_m18

// --- Merged from zqpt_extended_streams.cpp ---
namespace src_m19 {
// Particle stream initialization helper

namespace ExtendedParticleStreams
{
struct Collection
{
    u8 pad[0x228];
    float* data[25];
    size_t strides[25];
};
struct Stream
{
    size_t step;
    float* base;
};
struct State
{
    Stream streams[8];
    float x, y, scaledX, scaledY;
    void* first;
    void* second;
    Collection* collection;
    int index;
    Stream extra[5];
};
}
using namespace ExtendedParticleStreams;

static DECOMP_NOINLINE void ParticleStreams_Init(State* self, Collection* source, int,
    float x, float y, void* first, void* second)
{
    self->collection = source;
    self->streams[0].step = source->strides[0] / 4;
    self->streams[0].base = source->data[0];
    self->streams[1].step = source->strides[4] / 4;
    self->streams[1].base = source->data[4];
    self->streams[2].step = source->strides[12] / 4;
    self->streams[2].base = source->data[12];
    self->streams[3].step = source->strides[6] / 4;
    self->streams[3].base = source->data[6];
    self->streams[4].step = source->strides[23] / 4;
    self->streams[4].base = source->data[23];
    self->streams[5].step = source->strides[8] / 4;
    self->streams[5].base = source->data[8];
    self->streams[6].step = source->strides[9] / 4;
    self->streams[6].base = source->data[9];
    self->streams[7].step = source->strides[13] / 4;
    self->streams[7].base = source->data[13];
    self->x = x;
    self->y = y;
    self->scaledX = x * 512.0f;
    self->scaledY = y * 512.0f;
    self->first = first;
    self->second = second;
    self->index = 0;
}

// @decomp va=0x140af5a20 symbol=ExtendedStreams_Init_140AF5A20 status=cleaned name=ExtendedStreams_Init subsys=particles
extern "C" DECOMP_NOINLINE void ExtendedStreams_Init_140AF5A20(State* self, Collection* source,
    int index, float x, void* first, void* second, bool includeLast)
{
    ParticleStreams_Init(self, source, index, x, 0.f, first, second);
    self->collection = source;
    self->extra[0].step = source->strides[2] / 4;
    self->extra[0].base = source->data[2];
    self->extra[1].step = source->strides[10] / 4;
    self->extra[1].base = source->data[10];
    self->extra[2].step = source->strides[8] / 4;
    self->extra[2].base = source->data[8];
    self->extra[3].step = source->strides[16] / 4;
    self->extra[3].base = source->data[16];
    if (includeLast)
    {
        self->extra[4].step = source->strides[24] / 4;
        self->extra[4].base = source->data[24];
    }
    else
    {
        self->extra[4].step = 0;
        self->extra[4].base = nullptr;
    }
}
} // namespace src_m19

// --- Merged from zqpt_factory.cpp ---
namespace src_m20 {
// Particles: allocates a particle object and registers it in the tracking vector.

namespace ParticleFactory
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" void* Resize_140461330(void*, size_t);
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            s64 current = nNewSize - 1;
            nAllocationCount = current - current % nGrowSize + nGrowSize;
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

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        size_t bytes = m_nAllocationCount * ElemSize;
        u8* memory = m_pMemory;
        if (memory)
            m_pMemory = (u8*)Resize_140461330(memory, bytes);
        else
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(bytes);
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow(need);
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};




extern "C" RecordVector<8> g_Objects_165DB2540;
extern "C" byte g_Table_14159C5F0[];
struct Object
{
    void* methods;
    void* owner;
    u64 data[3];
    int count;

    static void* operator new(size_t bytes) noexcept
    {
        return VectorAllocatorInstance()->Alloc(bytes);
    }

    Object()
    {
        methods = g_Table_14159C5F0;
        data[0] = 0;
        data[1] = 0;
        data[2] = 0;
        count = 0;
    }
};

// @decomp va=0x140f63990 symbol=CreateParticleObject_140F63990 status=cleaned name=CreateParticleObject subsys=particles
extern "C" DECOMP_NOINLINE Object* CreateParticleObject_140F63990(void* owner)
{
    if (!owner)
        return nullptr;
    Object* object = new Object;
    *reinterpret_cast<Object**>(g_Objects_165DB2540.AddToTail()) = object;
    object->owner = owner;
    using Activate = void(*)(Object*, int);
    (*reinterpret_cast<Activate**>(object))[6](object, 1);
    return object;
}
}
} // namespace src_m20

// --- Merged from zqpt_find_asset_index.cpp ---
namespace src_m21 {
// Particles: script binding that resolves an asset name to its index.

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    u32 type, padding;
    union
    {
        Ref* ref;
        const char* stringObject;
        int integer;
        float number;
    };

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct Shared
{
    u8 pad[0x4258];
    void* target;
};
struct VM
{
    u8 pad[0x54];
    int base;
    Value* args;
    Shared* shared;
    u8 reserved[0x10];
    int top;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
extern "C" int InvalidType_1410615D0(VM*, int);
extern "C" int Error_1410651E0(VM*, const char*);
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" void PushInteger_141061C70(VM*, int);

static FORCEINLINE int Length(VM* vm, const Value& v)
{
    const s32 type = v.type;
    switch (type)
    {
    case 0x8000010:
    case 0x8000400:
        return *reinterpret_cast<const int*>(v.stringObject + 0x30);
    case 0x8000040:
        return *reinterpret_cast<const int*>(v.stringObject + 0x50);
    case 0xA000020:
        return *reinterpret_cast<const int*>(v.stringObject + 0x54);
    case 0xA000080:
        return *reinterpret_cast<const int*>(v.stringObject + 0x48);
    default:
        return InvalidType_1410615D0(vm, type);
    }
}

static FORCEINLINE void WrongType(VM* vm, Value* arg, Value& tmp, const char* expected)
{
    tmp.type = 0x01000001;
    tmp.padding = 0;
    tmp.ref = nullptr;
    SQVM_Throw_14109AED0(vm, arg, &tmp);
    SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
        tmp.ref->Release();
}

template<bool asset>
static FORCEINLINE bool GetString(VM* vm, int index, const char** output)
{
    Value* arg = &vm->args[index];
    if (arg->type != (asset ? 0x08000400 : 0x08000010))
    {
        Value temporary;
        WrongType(vm, arg, temporary, asset ? "asset" : "string");
        return false;
    }
    *output = arg->Text();
    return true;
}

}

// @decomp va=0x140b21cc0 symbol=FindAssetIndex_140B21CC0 status=cleaned name=FindAssetIndex subsys=particles
extern "C" DECOMP_NOINLINE int FindAssetIndex_140B21CC0(VM* vm)
{
    int start = 0;
    const char* text;
    const char* pattern;
    int count = vm->top - vm->base;
    if (count <= 1 || !GetString<true>(vm, 0, &text) || !GetString<false>(vm, 1, &pattern))
        return Error_1410651E0(vm, "invalid param");
    Value* args = vm->args;
    if (count > 2 && (args[2].type & 0x04000000))
        start = args[2].type == 0x05000004 ? int(args[2].number) : args[2].integer;
    if (Length(vm, args[0]) > start && start >= 0)
    {
        const char* found = Find_14119E548(text + start, pattern);
        if (found)
        {
            PushInteger_141061C70(vm, int(found - text));
            return 1;
        }
    }
    PushInteger_141061C70(vm, -1);
    return 1;
}
} // namespace src_m21

// --- Merged from zqpt_find_string_index.cpp ---
namespace src_m22 {
// Particles: script binding that resolves a string name to its index.

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    u32 type, padding;
    union
    {
        Ref* ref;
        const char* stringObject;
        int integer;
        float number;
    };

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct Shared
{
    u8 pad[0x4258];
    void* target;
};
struct VM
{
    u8 pad[0x54];
    int base;
    Value* args;
    Shared* shared;
    u8 reserved[0x10];
    int top;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
extern "C" int InvalidType_1410615D0(VM*, int);
extern "C" int Error_1410651E0(VM*, const char*);
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" void PushInteger_141061C70(VM*, int);

static FORCEINLINE int Length(VM* vm, const Value& v)
{
    const s32 type = v.type;
    switch (type)
    {
    case 0x8000010:
    case 0x8000400:
        return *reinterpret_cast<const int*>(v.stringObject + 0x30);
    case 0x8000040:
        return *reinterpret_cast<const int*>(v.stringObject + 0x50);
    case 0xA000020:
        return *reinterpret_cast<const int*>(v.stringObject + 0x54);
    case 0xA000080:
        return *reinterpret_cast<const int*>(v.stringObject + 0x48);
    default:
        return InvalidType_1410615D0(vm, type);
    }
}

static FORCEINLINE void WrongType(VM* vm, Value* arg, Value& tmp, const char* expected)
{
    tmp.type = 0x01000001;
    tmp.padding = 0;
    tmp.ref = nullptr;
    SQVM_Throw_14109AED0(vm, arg, &tmp);
    SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
        tmp.ref->Release();
}

template<bool asset>
static FORCEINLINE bool GetString(VM* vm, int index, const char** output)
{
    Value* arg = &vm->args[index];
    if (arg->type != (asset ? 0x08000400 : 0x08000010))
    {
        Value temporary;
        WrongType(vm, arg, temporary, asset ? "asset" : "string");
        return false;
    }
    *output = arg->Text();
    return true;
}

}

// @decomp va=0x140b21920 symbol=FindStringIndex_140B21920 status=cleaned name=FindStringIndex subsys=particles
extern "C" DECOMP_NOINLINE int FindStringIndex_140B21920(VM* vm)
{
    int start = 0;
    const char* text;
    const char* pattern;
    int count = vm->top - vm->base;
    if (count <= 1 || !GetString<false>(vm, 0, &text) || !GetString<false>(vm, 1, &pattern))
        return Error_1410651E0(vm, "invalid param");
    Value* args = vm->args;
    if (count > 2 && (args[2].type & 0x04000000))
        start = args[2].type == 0x05000004 ? int(args[2].number) : args[2].integer;
    if (Length(vm, args[0]) > start && start >= 0)
    {
        const char* found = Find_14119E548(text + start, pattern);
        if (found)
        {
            PushInteger_141061C70(vm, int(found - text));
            return 1;
        }
    }
    PushInteger_141061C70(vm, -1);
    return 1;
}
} // namespace src_m22

// --- Merged from zqpt_find_text.cpp ---
namespace src_m23 {
// Particles: implements FindString, FindAsset.

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    u32 type, padding;
    union
    {
        Ref* ref;
        const char* stringObject;
        int integer;
        float number;
    };

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct Shared
{
    u8 pad[0x4258];
    void* target;
};
struct VM
{
    u8 pad[0x54];
    int base;
    Value* args;
    Shared* shared;
    u8 reserved[0x10];
    int top;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
extern "C" int InvalidType_1410615D0(VM*, int);
extern "C" int Error_1410651E0(VM*, const char*);
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" void PushInteger_141061C70(VM*, int);

static FORCEINLINE int Length(VM* vm, const Value& v)
{
    const s32 type = v.type;
    switch (type)
    {
    case 0x8000010:
    case 0x8000400:
        return *reinterpret_cast<const int*>(v.stringObject + 0x30);
    case 0x8000040:
        return *reinterpret_cast<const int*>(v.stringObject + 0x50);
    case 0xA000020:
        return *reinterpret_cast<const int*>(v.stringObject + 0x54);
    case 0xA000080:
        return *reinterpret_cast<const int*>(v.stringObject + 0x48);
    default:
        return InvalidType_1410615D0(vm, type);
    }
}

static FORCEINLINE void WrongType(VM* vm, Value* arg, Value& tmp, const char* expected)
{
    tmp.type = 0x01000001;
    tmp.padding = 0;
    tmp.ref = nullptr;
    SQVM_Throw_14109AED0(vm, arg, &tmp);
    SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
        tmp.ref->Release();
}

template<bool asset>
static FORCEINLINE bool GetString(VM* vm, int index, const char** output)
{
    Value* arg = &vm->args[index];
    if (arg->type != (asset ? 0x08000400 : 0x08000010))
    {
        Value temporary;
        WrongType(vm, arg, temporary, asset ? "asset" : "string");
        return false;
    }
    *output = arg->Text();
    return true;
}

}

// @decomp va=0x140b21af0 symbol=FindString_140B21AF0 status=cleaned name=FindString subsys=particles
extern "C" DECOMP_NOINLINE int FindString_140B21AF0(VM* vm)
{
    int start = 0;
    const char* text;
    const char* pattern;
    int count = vm->top - vm->base;
    if (count <= 1 || !GetString<false>(vm, 0, &text) || !GetString<false>(vm, 1, &pattern))
        return Error_1410651E0(vm, "invalid param");
    Value* args = vm->args;
    if (count > 2 && (args[2].type & 0x04000000))
        start = args[2].type == 0x05000004 ? int(args[2].number) : args[2].integer;
    if (Length(vm, args[0]) > start && start >= 0)
    {
        const char* found = Find_14119E548(text + start, pattern);
        if (found)
        {
            PushInteger_141061C70(vm, int(found - text));
            return 1;
        }
    }
    return 0;
}

// @decomp va=0x140b21e90 symbol=FindAsset_140B21E90 status=cleaned name=FindAsset subsys=particles
extern "C" DECOMP_NOINLINE int FindAsset_140B21E90(VM* vm)
{
    int start = 0;
    const char* text;
    const char* pattern;
    int count = vm->top - vm->base;
    if (count <= 1 || !GetString<true>(vm, 0, &text) || !GetString<false>(vm, 1, &pattern))
        return Error_1410651E0(vm, "invalid param");
    Value* args = vm->args;
    if (count > 2 && (args[2].type & 0x04000000))
        start = args[2].type == 0x05000004 ? int(args[2].number) : args[2].integer;
    if (Length(vm, args[0]) > start && start >= 0)
    {
        const char* found = Find_14119E548(text + start, pattern);
        if (found)
        {
            PushInteger_141061C70(vm, int(found - text));
            return 1;
        }
    }
    return 0;
}
} // namespace src_m23
