// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <cstring>
#include "decomp_types.h"
#include "tier1/utl_buffer_purge.h"
#include <stddef.h>
#include "vscript/script_instance.h"

// --- Merged from zqpt_game_system.cpp ---
namespace src_m0 {
// Particles/game: registers a game system in frame and update vectors.

namespace ServerGameSystemSpawn
{
struct GameSystem;
struct SystemVector
{
    GameSystem** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" SystemVector g_Systems_142371A98;
extern "C" SystemVector g_FrameSystems_142364E80;
extern "C" byte g_SystemType_142896048[];
extern "C" byte g_FrameType_142895950[];
extern "C" void* RuntimeCast_14119FA5C(GameSystem*, int, void*, void*, int);
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(SystemVector& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<GameSystem**>(Memory()->Realloc(list.entries, list.capacity * sizeof(GameSystem*)));
    else
    {
        size_t bytes = list.capacity * sizeof(GameSystem*);
        list.entries = static_cast<GameSystem**>(Memory()->Alloc(bytes));
    }
}

static FORCEINLINE void Append(SystemVector& list, GameSystem* system)
{
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = system;
}

// @decomp va=0x140bbf1b0 symbol=AddGameSystem_140BBF1B0 status=cleaned name=AddGameSystem subsys=particles
extern "C" DECOMP_NOINLINE void AddGameSystem_140BBF1B0(GameSystem* system)
{
    Append(g_Systems_142371A98, system);
    if (RuntimeCast_14119FA5C(system, 0, g_SystemType_142896048, g_FrameType_142895950, 0))
        Append(g_FrameSystems_142364E80, system);
}
}
} // namespace src_m0

// --- Merged from zqpt_initphysics.cpp ---
namespace src_m1 {
// Particles: creates and attaches a physics body to an entity.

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
        void* slots[0x570 / 8];
        void (*DestroyPhysics)(Entity*);
    }* methods;
    byte pad[0x58 - 8];
    s16 index;
    byte pad5a[0xde - 0x5a];
    s16 model;
    byte padE0[0x230 - 0xe0];
    int flags;
    byte pad234[0x354 - 0x234];
    byte solid;
};
extern "C" const void* Entity_AbsAngles(Entity*);
extern "C" const void* Entity_AbsOrigin(Entity*);
extern "C" void CBaseEntity_SetTriggerCallback(Entity*, PhysicsObject*);
extern "C" Environment* g_Environment_14172C018;
extern "C" PhysicsObject* CreatePhysics_140BD60B0(Entity*, int, const void*, const void*, const void*);
extern "C" void ClearBodyLinks_140F6E540(Body*);
extern "C" void WeaponListNode_UnlinkAndClear(Body*);

static FORCEINLINE void LinkBody(Body* body)
{
    for (unsigned i = 0; i < body->count; ++i)
    {
        void* shape = body->shapes[i];
        ShapeManager* first = g_Environment_14172C018->first;
        first->methods[5](first, shape);
        ShapeManager* second = g_Environment_14172C018->second;
        second->methods[4](second, shape);
    }
    ClearBodyLinks_140F6E540(body);
    World* world = g_Environment_14172C018->world;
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
        WeaponListNode_UnlinkAndClear(body);
        World* current = reinterpret_cast<Body*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(body))))->world;
        --current->active;
    }
    body->flags |= 0x800;
}
}

// @decomp va=0x140b5d9a0 symbol=InitPhysicsBody_140B5D9A0 status=cleaned name=InitPhysicsBody subsys=particles
extern "C" DECOMP_NOINLINE PhysicsObject* InitPhysicsBody_140B5D9A0(Entity* self, const void* params)
{
    if (self->index == -1 || (self->flags & 1))
        return nullptr;
    self->methods->DestroyPhysics(self);
    byte solid = self->solid;
    if (solid)
    {
        _ReadWriteBarrier();
        if (solid != 8)
        {
            int model = self->model;
            PhysicsObject* obj = CreatePhysics_140BD60B0(self, model, Entity_AbsOrigin(self), Entity_AbsAngles(self), params);
            if (obj)
            {
                LinkBody(obj->body);
                CBaseEntity_SetTriggerCallback(self, obj);
                if (!obj->methods->GetState(obj))
                    obj->methods->SetState(obj, 1);
            }
            return obj;
        }
    }
    return nullptr;
}
} // namespace src_m1

// --- Merged from zqpt_insert24.cpp ---
namespace src_m2 {
// CUtlMemory / CUtlVector growth and insertion helpers.


namespace ParticleVector24
{
struct Record
{
    u64 value0;
    u64 value1;
    u64 value2;
};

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
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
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
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

// @decomp va=0x140f41c80 symbol=InsertRecords_140F41C80 status=cleaned name=InsertRecords subsys=particles
extern "C" DECOMP_NOINLINE int InsertRecords_140F41C80(RecordVector<24>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    for (int i = 0; i < n; ++i)
    {
        _ReadBarrier();
        Record& item = reinterpret_cast<Record*>(self->m_Memory.m_pMemory)[index + i];
        memset(&item, 0, sizeof(item));
        _ReadWriteBarrier();
        if (item.value1)
            memset((void*)item.value1, 0, reinterpret_cast<u16*>(&item)[1] * sizeof(u32));
    }
    return index;
}
}
} // namespace src_m2

// --- Merged from zqpt_insert56.cpp ---
namespace src_m3 {
// CUtlMemory / CUtlVector growth and insertion helpers.


namespace ParticleVector56
{
struct Record
{
    u64 value0;
    u64 value1;
    u64 value2;
    u64 value3;
    u64 value4;
    u64 value5;
    u64 value6;
};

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
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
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
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

// @decomp va=0x140f41ad0 symbol=InsertRecords_140F41AD0 status=cleaned name=InsertRecords subsys=particles
extern "C" DECOMP_NOINLINE int InsertRecords_140F41AD0(RecordVector<56>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->AddMultipleToTail(n);
    s64 remaining = self->m_Size - index - n;
    s64 pos;
    if (remaining > 0)
    {
        if (n <= 0)
            return index;
        pos = index;
        u8* data = self->m_Memory.m_pMemory;
        memmove(data + (index + n) * sizeof(Record), data + pos * sizeof(Record), remaining * sizeof(Record));
    }
    else
        pos = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index));

    for (int i = 0; i < n; ++i)
    {
        _ReadBarrier();
        Record& item = reinterpret_cast<Record*>(self->m_Memory.m_pMemory)[pos + i];
        memset(&item, 0, sizeof(item));
    }
    return index;
}
}
} // namespace src_m3

// --- Merged from zqpt_lookup.cpp ---
namespace src_m4 {
// Looks up a named Squirrel script object by scope, falling back to the VM root table.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
struct Script
{
    byte pad[0xa10];
    VM* vm;
};
struct RefEntry
{
    Object object;
    int count;
};
extern "C" int Find_141063F90(VM*, const char*, Object*, const char*);
extern "C" void SQ_PushString(VM*, const char*, int);
extern "C" int Get_141064850(VM*, int);
extern "C" RefEntry* FindRef_140B34650(void*, Object*, void**, RefEntry**, bool);
}

// @decomp va=0x140b24f50 symbol=LookupScriptObject_140B24F50 status=cleaned name=LookupScriptObject subsys=particles
extern "C" DECOMP_NOINLINE bool LookupScriptObject_140B24F50(Script* self, const char* name, Object* out, const char* scope)
{
    if (Find_141063F90(self->vm, name, out, scope) < 0)
    {
        name = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(name))));
        self->vm->Push(self->vm->root);
        SQ_PushString(self->vm, name, -1);
        if (Get_141064850(self->vm, -2) < 0)
        {
            self->vm->Pop();
            return false;
        }
        *out = self->vm->stack[self->vm->top - 1];
        if (out->type & 0x08000000)
        {
            void* slot;
            RefEntry* previous;
            ++FindRef_140B34650(reinterpret_cast<byte*>(self->vm->shared) + 0x4050, out,
                                &slot, &previous, true)->count;
        }
        VM* vm = self->vm;
        for (size_t remaining = 2; remaining > 0; --remaining)
            vm->Pop();
    }
    return true;
}
} // namespace src_m4

// --- Merged from zqpt_motion.cpp ---
namespace src_m5 {
// Particles: updates motion controller state.

namespace
{
struct Vector
{
    float x, y, z;
};
struct Motion
{
    u8 pad[0x124];
    Vector origin;
    Vector velocity;
};
struct Controller
{
    struct Methods
    {
        void* reserved[16];
        void (*Update)(Controller*, Vector&, Vector&, float, void*);
    }* methods;
    void* reserved;
    Motion* motion;
};
struct Globals
{
    u8 pad[0x30];
    float interval;
};
extern "C" Globals* g_Globals_14D4EC368;

FORCEINLINE void CopyVector(Vector& dest, const Vector& src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}
}

// @decomp va=0x140ba3a90 symbol=UpdateMotion_140BA3A90 status=cleaned name=UpdateMotion subsys=particles
extern "C" DECOMP_NOINLINE void UpdateMotion_140BA3A90(Controller* self, void* context)
{
    Vector origin = self->motion->origin;
    Vector velocity = self->motion->velocity;
    self->methods->Update(self, origin, velocity, g_Globals_14D4EC368->interval, context);
    CopyVector(self->motion->origin, origin);
    CopyVector(self->motion->velocity, velocity);
}
} // namespace src_m5

// --- Merged from zqpt_motors.cpp ---
namespace src_m6 {
// Particles/physics: initializes joint motor range entries.

namespace JointMotors
{
extern "C" const float Infinity_14172C0E8;
struct Source
{
    u8 reserved[48];
    u32 start;
    u32 end;
};

#pragma pack(push, 4)
struct Range
{
    u32 offset, size;
    float minimum, maximum, scale;
    u32 current, start, end;
    u32 flags[3];

    FORCEINLINE void ResetState(Source* source)
    {
        static_cast<volatile float&>(scale) = 1.0f;
        current = source->end;
        start = source->start;
        end = source->end;
        flags[0] = 0;
        flags[1] = 0;
        flags[2] = 0;
    }

    FORCEINLINE void Init(Source* source, float infinity)
    {
        minimum = -infinity;
        maximum = infinity;
        offset = size = 0;
        ResetState(source);
    }
};

struct Block
{
    union
    {
        u64 bits[2];
        float values[4];
    };

    FORCEINLINE void Clear()
    {
        std::memset(&bits[0], 0, sizeof(bits[0]));
        std::memset(&bits[1], 0, sizeof(bits[1]));
    }
};
#pragma pack(pop)
static_assert(sizeof(Range) == 0x2c, "Particle range stride");

struct Joint
{
    Source* source;
    u8 pad08[0x28];
    u32 flags;
    u8 pad34[0x6c];
    Block anchors[2], axes[2];
    u64 alignment;
    u8 reserved[8];
    Block referenceAxes[2];
    Range range[2];
    u32 erp, cfm;
};

}
using namespace JointMotors;

// @decomp va=0x140f74c10 symbol=InitJointMotors_140F74C10 status=cleaned name=InitJointMotors subsys=particles
extern "C" DECOMP_NOINLINE void InitJointMotors_140F74C10(Joint* self)
{
    const float infinity = Infinity_14172C0E8;
    self->anchors[0].Clear();
    self->anchors[1].Clear();
    self->axes[0].Clear();
    self->axes[0].values[0] = 1.0f;
    self->axes[1].Clear();
    self->axes[1].values[1] = 1.0f;
    self->alignment = 0;
    self->referenceAxes[0].Clear();
    self->referenceAxes[0].values[0] = 1.0f;
    self->referenceAxes[1].Clear();
    self->referenceAxes[1].values[1] = 1.0f;
    self->range[0].Init(self->source, infinity);
    self->range[1].Init(self->source, infinity);
    self->erp = self->source->start;
    u32 cfm = self->source->end;
    self->flags |= 4;
    self->cfm = cfm;
}
} // namespace src_m6

// --- Merged from zqpt_node_alloc.cpp ---
namespace src_m7 {
namespace ParticleNodeTree
{
struct Tree_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern "C" Tree_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" Tree_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct Tree_Iterator
{
    u16 index;

    Tree_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct NodeTree
{
    void* compare;
    Elem* m_pMemory;
    s64 m_nAllocationCount;
    volatile s64 m_nGrowSize;
    u16 root;
    u16 count;
    u16 m_FirstFree;
    Tree_Iterator m_LastAlloc;
    Elem* m_pElements;

};

struct Node
{
    u16 left;
    u16 right;
    u8 data[12];
    int index;
    u32 reserved;
};

template<typename Elem, s64 MinGrow>
static __forceinline void Tree_Grow(NodeTree<Elem>* self, u16& limit, u16& last)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
    limit = u16(self->m_nAllocationCount);
    last = self->m_LastAlloc.index;
}


extern NodeTree<Node> g_Tree_142384BA0;

}
using namespace ParticleNodeTree;

// @decomp va=0x140bca610 symbol=AllocTreeNode_140BCA610 status=cleaned name=AllocTreeNode subsys=particles
extern "C" DECOMP_NOINLINE u16 AllocTreeNode_140BCA610()
{
    auto self = &g_Tree_142384BA0;
    u16 elem;
    int first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        u16 last = self->m_LastAlloc.index;
        u16 limit = u16(self->m_nAllocationCount);
        auto next = [](u16 index, u16 limit) -> Tree_Iterator {
            if (index < limit)
            {
                ++index;
                return index < limit ? Tree_Iterator(index) : Tree_Iterator(0xffff);
            }
            return u16(0) < limit ? Tree_Iterator(0) : Tree_Iterator(0xffff);
        };
        Tree_Iterator candidate = next(last, limit);
        if (candidate.index >= limit)
        {
            Tree_Grow<Node, 2>(self, limit, last);
            candidate = next(last, limit);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].right;
    }
    self->m_pMemory[elem].index = -1;
    self->m_pElements = self->m_pMemory;
    return elem;
}
} // namespace src_m7

// --- Merged from zqpt_optics.cpp ---
namespace src_m8 {
namespace
{
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct ModelSystem
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
extern "C" ModelSystem* g_ModelSystem_14D4EC360;
extern "C" void LoadModel_140B4F170(byte*);
struct Appearance
{
    unsigned count;
    int uiCount;
    int indices[4];
    char name[128];
    char bodygroups[4][128];
    char uiData[4][128];
};
struct Settings
{
    byte prefix[0x45a0];
    unsigned count;
    Appearance appearances[32];
    Appearance overrides[32 * 8];
};
extern "C" int FindGroup_140B4F470(byte*, const char*);
extern "C" void SetGroup_140B4F520(byte*, int, int);
extern "C" int Strcmp_1411C3A50(const char*, const char*);
extern "C" void Apply_140B69A10(byte*, byte*, const char*, int);
struct Methods
{
    void* reserved[0x250 / 8];
    byte* (*GetWeapon)(byte*);
};
}

// @decomp va=0x140b69a90 symbol=Update_140B69A90 status=cleaned name=UpdateOpticAppearance subsys=particles
extern "C" DECOMP_NOINLINE void Update_140B69A90(byte* view, byte* self, Settings* base, byte* data)
{
    const char* name = Field<const char*>(data, 0xed8);
    if (name && *name && Strcmp_1411C3A50(name, "__use_old__"))
    {
        byte* weapon = Field<Methods*>(self, 0)->GetWeapon(self);
        Settings* settings = Field<Settings*>(weapon, 0x15a8);
        Appearance* found = nullptr;
        int index = -1;
        for (unsigned i = 0; i < settings->count; ++i)
        {
            if (!strcmp(settings->appearances[i].name, Field<const char*>(weapon, 0x26b8)))
            {
                found = &settings->appearances[i];
                index = i;
                break;
            }
        }
        int overrideIndex = Field<int>(weapon, 0x15a0);
        const int slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(overrideIndex));
        if (slot >= 0 && overrideIndex != -1)
            found = &settings->overrides[size_t(index) * 8 + slot];
        if (found)
            for (unsigned i = 0; i < found->count; ++i)
                Apply_140B69A10(view, self, found->bodygroups[i], found->indices[i]);
        return;
    }
    for (int i = 0; i < 32; ++i)
    {
        unsigned offset = Field<unsigned short>(reinterpret_cast<byte*>(base), 0x6a6 + 2 * i);
        int value = Field<int>(data, 0x984 + 4 * i);
        const char* groupName = reinterpret_cast<const char*>(base) + 0x6f8 + offset;
        if (!*groupName || value < 0)
            continue;
        if (!Field<byte*>(self, 0xfd8) && g_ModelSystem_14D4EC360->GetModel(Field<short>(self, 0xde)))
            LoadModel_140B4F170(self);
        byte* model = Field<byte*>(self, 0xfd8);
        if (!model || !Field<void*>(model, 8))
            continue;
        int group = FindGroup_140B4F470(self, groupName);
        if (group < 0)
            continue;
        if (view)
            SetGroup_140B4F520(view, group, value);
        SetGroup_140B4F520(self, group, value);
    }
}
} // namespace src_m8

// --- Merged from zqpt_origin.cpp ---
namespace src_m9 {
// Particles/entity: stores an entity origin vector.

struct OriginSample
{
    float x;
    float y;
    float z;
};

// @decomp va=0x140b599a0 symbol=Entity_StoreOrigin_B599A0 status=cleaned name=Entity_StoreOrigin subsys=particles
extern "C" DECOMP_NOINLINE void Entity_StoreOrigin_B599A0(u8* self, const OriginSample* sample)
{
    auto& result = *reinterpret_cast<OriginSample*>(self + 0x444);
    if (self[0x31d])
    {
        const auto& current = *reinterpret_cast<const OriginSample*>(self + 0x450);
        result.x = current.x;
        result.y = current.y;
        result.z = current.z;
        return;
    }

    self[0x31d] = 1;
    result.x = sample->x;
    result.y = sample->y;
    result.z = sample->z;
}
} // namespace src_m9

// --- Merged from zqpt_outputs.cpp ---
namespace src_m10 {
namespace ParticleOutputs
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* actions; };
struct Entity { char pad[0x6658]; Output first; Output second; };
struct Input { Entity* activator; Entity* caller; };
extern "C" void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace ParticleOutputs;

// @decomp va=0x140f51790 symbol=ForwardFirst_140F51790 status=cleaned name=sub_140f51790 subsys=particles
extern "C" void ForwardFirst_140F51790(Entity* self, const Input& input)
{
    Variant value;
    Fire_140D0D140(&self->first, value, input.activator, input.caller, 0.0f);
}

// @decomp va=0x140f517f0 symbol=ForwardSecond_140F517F0 status=cleaned name=sub_140f517f0 subsys=particles
extern "C" void ForwardSecond_140F517F0(Entity* self, const Input& input)
{
    Variant value;
    Fire_140D0D140(&self->second, value, input.activator, input.caller, 0.0f);
}
} // namespace src_m10

// --- Merged from zqpt_pacall.cpp ---
namespace src_m11 {
// Squirrel thread_pacall binding calling a thread function with array args without propagating errors.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)) & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct Array
{
    byte pad[0x48];
    ObjectPtr* data;
    int size;
};
struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
extern "C" int Throw_1410651E0(VM*, const char*);
extern "C" int Call_141065280(VM*, int, int, int);
extern "C" ObjectPtr g_Null_142348B20;
}

// @decomp va=0x140b22f30 symbol=ThreadProtectedArrayCall_140B22F30 status=cleaned name=thread_pacall subsys=particles
extern "C" DECOMP_NOINLINE int ThreadProtectedArrayCall_140B22F30(VM* vm)
{
    ObjectPtr obj(vm->base[0]);
    if (obj.type == 0x08001000)
    {
        VM* thread = reinterpret_cast<VM*>(obj.ref);
        thread->Push(thread->root);
        Array* args = reinterpret_cast<Array*>(vm->base[1].ref);
        int count = args->size;
        if (count > 0)
            for (size_t i = 0; i < u32(count); ++i)
                thread->Push(args->data[i]);

        if (Call_141065280(thread, count + 1, 1, 0) >= 0)
        {
            vm->Push(thread->stack[thread->top - 1]);
            thread->Pop();
        }
        else
        {
            _ReadBarrier();
            thread->Pop();
            vm->Push(g_Null_142348B20);
        }
        return 1;
    }
    return Throw_1410651E0(vm, "wrong parameter");
}
} // namespace src_m11

// --- Merged from zqpt_particle_activity.cpp ---
namespace src_m12 {
// ---------------------------------------------------------------------------
// Server particles: CParticleSystemQuery::vfunc_34 (ParticleActivityNumber).
// ---------------------------------------------------------------------------

namespace ServerParticleActivity
{
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* memory;
    u64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_Allocator_14D40B538->methods->free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct ModelInfo;
struct StudioHdr;
struct Cache;
struct ModelMethods
{
    void* reserved[0xf8/8];
    void* (*getStudioModel)(ModelInfo*, void*);
};
struct ModelInfo { ModelMethods* methods; };
struct CacheMethods
{
    void* reserved[0x160/8];
    void (*release)(Cache*, StudioHdr*);
};
struct Cache { CacheMethods* methods; };
struct StudioHdr
{
    byte pad[0x18];
    Storage storage;
    int count;
    int capacity;
    int initial;
    int padding;
    int* data;
    byte reserved[0x800];
    void* mapping;
    u64 spare;
    u64 key;
    byte fields[16];
    Cache* cache;
    void* model;
    u64 info;
    u16 index;
    u16 reserved2;
    int id;
};
static_assert(sizeof(StudioHdr) == 0x890, "StudioHdr size");

extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" Cache* g_Cache_14D40B328;
extern "C" void InitStudioHdr_14033D8B0(StudioHdr*, int, void*, Cache*);
extern "C" int LookupActivity_140B41320(StudioHdr*, const char*);
extern "C" void Random_140B388E0();
extern "C" int SelectWeightedSequence_140B405D0(int, void(*)(), StudioHdr*, int, bool, void*, int, int);
extern "C" void ReleaseMapping_14033F180(int, u64);

// @decomp va=0x140BC1180 symbol=ParticleActivityNumber_140BC1180 status=cleaned name=CParticleSystemQuery::vfunc_34 subsys=particles
extern "C" DECOMP_NOINLINE int ParticleActivityNumber_140BC1180(void*, void* model, const char* name)
{
    if (model)
    {
        void* header = g_ModelInfo_14D4EC360->methods->getStudioModel(g_ModelInfo_14D4EC360, model);
        if (!header)
            return -1;
        alignas(16) StudioHdr studio;
        studio.storage.memory = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&studio.storage.capacity), _mm_setzero_si128());
        studio.count = 0;
        studio.initial = 0;
        studio.data = &studio.initial;
        studio.cache = nullptr;
        studio.model = nullptr;
        studio.info = 0;
        studio.index = 0xffff;
        studio.mapping = nullptr;
        InitStudioHdr_14033D8B0(&studio, 1, header, g_Cache_14D40B328);
        int activity = LookupActivity_140B41320(&studio, name);
        int result = SelectWeightedSequence_140B405D0(1, Random_140B388E0, &studio, activity, false, nullptr, 0, -1);
        ReleaseMapping_14033F180(studio.id, studio.key);
        studio.key = 0;
        if (studio.cache)
            studio.cache->methods->release(studio.cache, &studio);
        studio.count = 0;
        studio.storage.Purge();
        studio.storage.Purge();
        return result;
    }
    return -1;
}
}
} // namespace src_m12

// --- Merged from zqpt_pcall.cpp ---
namespace src_m13 {
// Squirrel thread_pcall binding calling a thread function with variadic args without propagating errors.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)) & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte pad[0x54];
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x50];
    ObjectPtr root;
    ObjectPtr lastError;

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
extern "C" int Throw_1410651E0(VM*, const char*);
extern "C" int Call_141065280(VM*, int, int, int);
}

// @decomp va=0x140b22ca0 symbol=ThreadProtectedCall_140B22CA0 status=cleaned name=thread_pcall subsys=particles
extern "C" DECOMP_NOINLINE int ThreadProtectedCall_140B22CA0(VM* vm)
{
    ObjectPtr obj(vm->base[0]);
    if (obj.type == 0x08001000)
    {
        VM* thread = reinterpret_cast<VM*>(obj.ref);
        int count = vm->top - vm->bottom;
        thread->Push(thread->root);
        for (int i = 2; i < count + 1; ++i)
            thread->Push(i >= 0 ? vm->base[i - 1] : vm->stack[vm->top + i]);

        if (Call_141065280(thread, count, 1, 0) >= 0)
        {
            vm->Push(thread->stack[thread->top - 1]);
            thread->Pop();
        }
        else
        {
            vm->lastError = thread->lastError;
            return -1;
        }
        return 1;
    }
    return Throw_1410651E0(vm, "wrong parameter");
}
} // namespace src_m13

// --- Merged from zqpt_purge.cpp ---
namespace src_m14 {
namespace
{
struct EntityVector
{
    char prefix[0x18];
    BufferCleanup::Buffer memory;
    int count;
};
}

// @decomp va=0x140bd47b0 symbol=PurgeEntityVector_140BD47B0 status=cleaned name=sub_140bd47b0 subsys=particles
extern "C" DECOMP_NOINLINE void PurgeEntityVector_140BD47B0(EntityVector* self)
{
    self->count = 0;
    BufferCleanup::Purge(self->memory);
}
} // namespace src_m14

// --- Merged from zqpt_purge_groups.cpp ---
namespace src_m15 {
// Particles: purges all particle group lists and releases allocated storage.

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
struct List
{
    Storage memory;
    size_t count;
};
struct Vector
{
    Storage memory;
    int count;
};

struct Group
{
    void* key;
    List items;
    byte reserved[16];
};
extern "C" List g_List_142348A80;
extern "C" Vector g_Vector_142348AC0;
extern "C" Vector g_Groups_142348AE0;
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void DestroyVec188_697C30(Vector*);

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
}

// @decomp va=0x140b0d140 symbol=PurgeGroups_140B0D140 status=cleaned name=PurgeGroups subsys=particles
extern "C" DECOMP_NOINLINE void PurgeGroups_140B0D140()
{
    for (int i = g_Groups_142348AE0.count - 1; i >= 0; --i)
    {
        Group& group = static_cast<Group*>(g_Groups_142348AE0.memory.data)[i];
        group.items.count = 0;
        Purge(group.items.memory);
    }
    g_Groups_142348AE0.count = 0;
    Purge(g_Groups_142348AE0.memory);
    Purge(g_Groups_142348AE0.memory);
    DestroyVec188_697C30(&g_Vector_142348AC0);
    Purge(g_Vector_142348AC0.memory);
    Purge(g_Vector_142348AC0.memory);
    g_List_142348A80.count = 0;
    Purge(g_List_142348A80.memory);
}
} // namespace src_m15

// --- Merged from zqpt_pwakeup.cpp ---
namespace src_m16 {
// Squirrel thread_pwakeup binding resuming a suspended thread without propagating errors.

namespace
{
struct SharedState;
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
    byte reserved[0x1c];
    SharedState* owner;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
        u64 raw;
    };
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)) & 0x08000000u)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const ObjectPtr& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte pad[0x50];
    int calls;
    u32 bottom;
    ObjectPtr* base;
    SharedState* shared;
    byte pad68[0x10];
    u32 top;
    byte pad7C[12];
    ObjectPtr* stack;

    byte pad90[0x60];
    ObjectPtr lastError;
    byte pad100[0x34];
    int suspended;
    int reserved;
    int error;

    FORCEINLINE int Status()
    {
        return suspended ? 2 : calls ? 1 : error ? 3 : 0;
    }

    FORCEINLINE void Push(const ObjectPtr& obj)
    {
        u32 i = top++;
        stack[i] = obj;
    }

    FORCEINLINE void Pop()
    {
        u32 i = top - 1;
        top = i;
        ObjectPtr& slot = stack[i];
        u32 tag = slot.type;
        slot.type = 0x1000001;
        slot.flags = 0;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(tag & 0x08000000)))
        {
            RefCounted* old = slot.ref;
            slot.ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.ref = nullptr;
    }
};
extern "C" int Miles_RaiseError_1410651E0(VM*, const char*);
extern "C" int Wakeup_1410653B0(VM*, int);
extern "C" void Miles_SetStackSize_1410641B0(VM*, int);
extern "C" ObjectPtr* SQValue_Assign(ObjectPtr*, const ObjectPtr*);
}

// @decomp va=0x140b237b0 symbol=ThreadProtectedWakeup_140B237B0 status=cleaned name=thread_pwakeup subsys=particles
extern "C" DECOMP_NOINLINE int ThreadProtectedWakeup_140B237B0(VM* vm)
{
    struct WakeState
    {
        VM* thread;
        int hasValue;
        ObjectPtr object;
    } state{nullptr, 0, vm->base[0]};
    if (state.object.type == 0x08001000)
    {
        state.thread = reinterpret_cast<VM*>(state.object.ref);
        VM* thread = state.thread;
        if (!thread->suspended)
        {
            switch (thread->Status())
            {
            case 0: return Miles_RaiseError_1410651E0(vm, "cannot wakeup an idle thread");
            case 1: return Miles_RaiseError_1410651E0(vm, "cannot wakeup a running thread");
            }
        }
        state.hasValue = int(vm->top - vm->bottom) > 1;
        if (state.hasValue)
            thread->Push(vm->base[1]);
        if (Wakeup_1410653B0(thread, state.hasValue) >= 0)
        {
            vm->Push(thread->stack[thread->top - 1]);
            for (int i = 1; i > 0; --i)
                thread->Pop();
            if (!thread->Status())
                Miles_SetStackSize_1410641B0(thread, 1);
        }
        else
        {
            Miles_SetStackSize_1410641B0(thread, 1);
            SQValue_Assign(&vm->lastError, &thread->lastError);
            return -1;
        }
        return 1;
    }
    return Miles_RaiseError_1410651E0(vm, "wrong parameter");
}
} // namespace src_m16

// --- Merged from zqpt_record_alloc.cpp ---
namespace src_m17 {
// Particles: allocates and initializes a index tree slot, growing pool storage when empty.

namespace ParticleRecordTree
{
struct Tree_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern "C" Tree_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" Tree_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct Tree_Iterator
{
    u16 index;

    Tree_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct NodeTree
{
    void* compare;
    Elem* m_pMemory;
    s64 m_nAllocationCount;
    volatile s64 m_nGrowSize;
    u16 root;
    u16 count;
    u16 m_FirstFree;
    Tree_Iterator m_LastAlloc;
    Elem* m_pElements;

};

struct Node
{
    u16 left;
    u16 right;
    u8 reserved[12];
    u64 data[2];
    u64 flags;
    u32 count;
};

template<typename Elem, s64 MinGrow>
static __forceinline void Tree_Grow(NodeTree<Elem>* self)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }

}


extern NodeTree<Node> g_Tree_1427BF0D0;

}
using namespace ParticleRecordTree;

// @decomp va=0x140f40360 symbol=AllocTreeNode_140F40360 status=cleaned name=AllocTreeNode subsys=particles
extern "C" DECOMP_NOINLINE u16 AllocTreeNode_140F40360()
{
    auto self = &g_Tree_1427BF0D0;
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        auto next = [](u16 limit, u16 index) -> Tree_Iterator {
            if (index < limit)
            {
                ++index;
                return index < limit ? Tree_Iterator(index) : Tree_Iterator(0xffff);
            }
            return u16(0) < limit ? Tree_Iterator(0) : Tree_Iterator(0xffff);
        };
        Tree_Iterator candidate = next(u16(self->m_nAllocationCount), self->m_LastAlloc.index);
        if (candidate.index >= u16(self->m_nAllocationCount))
        {
            Tree_Grow<Node, 1>(self);
            candidate = next(u16(self->m_nAllocationCount), self->m_LastAlloc.index);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].right;
    }
    size_t index = size_t(elem) * sizeof(Node);
    size_t storage = reinterpret_cast<size_t>(self->m_pMemory);
    *reinterpret_cast<u64*>((index + 32) + storage) = 1;
    *reinterpret_cast<u64*>((index + 16) + storage) = 0;
    *reinterpret_cast<u64*>((index + 24) + storage) = 0;
    *reinterpret_cast<u32*>((index + 40) + storage) = 0;
    self->m_pElements = self->m_pMemory;
    return elem;
}
} // namespace src_m17

// --- Merged from zqpt_registry.cpp ---
namespace src_m18 {
// Particles: clears lookup trees and destroys a particle registry.

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static Allocator* g_pMemAlloc_14D40B538;
extern "C" byte g_Methods_1414F5000[];
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);

struct Storage
{
    void* data;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void ReleaseStorage()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->Free(data);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct Vector : Storage
{
    int count;
    FORCEINLINE void Destroy()
    {
        count = 0;
        ReleaseStorage();
        ReleaseStorage();
    }
};

struct Tree
{
    void* compare;
    Storage storage;
    u16 root, count, firstFree, last;
    void* entries;

    FORCEINLINE void Purge()
    {
        firstFree = 0xffff;
        storage.ReleaseStorage();
        last = 0xffff;
        storage.ReleaseStorage();
    }
};

extern "C" void TreeRemoveAll_140C7C840(Tree*);
extern "C" void TreeRemoveAll_140C7C780(Tree*);
extern "C" void TreeRemoveAll_140C7C6C0(Tree*);
extern "C" void TreeRemoveAll_140C7C550(Tree*);

struct Registry
{
    void* reserved;
    void* methods;
    byte pad10[8];
    Vector items;
    byte pad38[8];
    Tree first;
    byte pad70[8];
    Tree second, third, fourth;
    byte pad108[16];
    byte mutex[40];
};
}

// @decomp va=0x140bd56b0 symbol=DestroyRegistry_140BD56B0 status=cleaned name=DestroyRegistry subsys=particles
extern "C" DECOMP_NOINLINE void DestroyRegistry_140BD56B0(Registry* self)
{
    DeleteCriticalSection(self->mutex);
    Tree* pFourth = (Tree*)((byte*)self + offsetof(Registry, fourth));
    TreeRemoveAll_140C7C840(pFourth);
    pFourth->Purge();
    Tree* pThird = (Tree*)((byte*)self + offsetof(Registry, third));
    TreeRemoveAll_140C7C780(pThird);
    pThird->Purge();
    Tree* pSecond = (Tree*)((byte*)self + offsetof(Registry, second));
    TreeRemoveAll_140C7C6C0(pSecond);
    pSecond->Purge();
    Tree* pFirst = (Tree*)((byte*)self + offsetof(Registry, first));
    TreeRemoveAll_140C7C550(pFirst);
    pFirst->Purge();
    self->items.Destroy();
    self->methods = g_Methods_1414F5000;
}
} // namespace src_m18

// --- Merged from zqpt_restart.cpp ---
namespace src_m19 {
// Particles: restarts a particle collection and runs its emitters.

namespace
{
struct ParticleCollection;
struct ParticleOperator
{
    struct Methods
    {
        void* slots[27];
        void (*Restart)(ParticleOperator*, ParticleCollection*, void*);
    }* methods;
};
struct ParticleDefinition
{
    byte reserved[0x248];
    ParticleOperator** operators;
    byte reserved250[0x10];
    int operatorCount;
    byte reserved264[4];
    ParticleOperator** emitters;
    byte reserved270[0x10];
    int emitterCount;
    byte reserved284[0xc4];
    size_t* operatorOffsets;
    byte reserved350[0x18];
    size_t* emitterOffsets;
};
struct ParticleCollection
{
    byte reserved[0x4c];
    int paddedCount;
    byte reserved50[0xc];
    int count;
    byte reserved60[0x38];
    ParticleDefinition* definition;
    byte reservedA0[0xb];
    bool startOnRestart;
    byte reservedAC[0xb4];
    byte* operatorData;
    ParticleCollection* nextSibling;
    byte reserved170[0x30];
    ParticleCollection* firstChild;
    byte reserved1A8[8];
    u16 commandHandle;
    byte reserved1B2[0x53e];
    u32 flags;
    u32 reserved6F4, frame;
};
struct CommandQueue
{
    void* state;
    volatile s64 cursor;
    u32* data;
};
struct CommandLists
{
    byte reserved[0x90];
    CommandQueue* queues;
};
extern "C" CommandLists* g_ParticleCommands_14D4E6D50;
extern "C" void RunParticleEmitters_140B14510(ParticleCollection*);
extern "C" byte* ReserveWrappedCommand_140AA87E0(CommandQueue*, u32**, u32);

FORCEINLINE void QueueRestart(ParticleCollection* particles)
{
    u16 handle = particles->commandHandle;
    if (handle == 0xffff)
        return;

    auto* queue = &g_ParticleCommands_14D4E6D50->queues[handle];
    u32 cursor = u32(_InterlockedExchangeAdd64(&queue->cursor, 2));
    u32 index = cursor & 511;
    u32 next = (cursor + 2) & 511;
    u32* payload;
    if (next > 0 && next < index)
    {
        queue->data[index] = 0x10001;
        u32* wrapped;
        ReserveWrappedCommand_140AA87E0(queue, &wrapped, 0);
        payload = wrapped;
    }
    else
    {
        queue->data[index] = 0x10100;
        payload = static_cast<volatile CommandQueue*>(queue)->data + 1 + index;
    }
    payload[-1] |= 4;
}
}

// @decomp va=0x140b146c0 symbol=RestartParticleCollection_140B146C0 status=cleaned name=RestartParticleCollection subsys=particles
extern "C" DECOMP_NOINLINE void RestartParticleCollection_140B146C0(ParticleCollection* particles, int mode, bool clearParticles)
{
    particles->frame = 0;
    if (clearParticles)
    {
        particles->count = 0;
        particles->paddedCount = 0;
    }
    if (particles->startOnRestart)
    {
        RunParticleEmitters_140B14510(particles);
        particles->startOnRestart = false;
    }
    if (mode == 1)
    {
        particles->flags &= ~2u;
        particles->startOnRestart = true;
    }

    if (!particles->definition)
        return;

    const s64 emitterCount = particles->definition->emitterCount;
    if (emitterCount > 0)
    {
        s64 index = 0;
        do
        {
            auto* definition = particles->definition;
            ParticleOperator* emitter = definition->emitters[index];
            emitter->methods->Restart(emitter, particles, definition->emitterOffsets[index] + particles->operatorData);
        } while (++index < emitterCount);
    }

    const s64 operatorCount = particles->definition->operatorCount;
    if (operatorCount > 0)
    {
        s64 index = 0;
        do
        {
            auto* definition = particles->definition;
            ParticleOperator* op = definition->operators[index];
            op->methods->Restart(op, particles, definition->operatorOffsets[index] + particles->operatorData);
        } while (++index < operatorCount);
    }

    for (ParticleCollection* child = particles->firstChild; child; child = child->nextSibling)
        RestartParticleCollection_140B146C0(child, mode, clearParticles);
    QueueRestart(particles);
}
} // namespace src_m19

// --- Merged from zqpt_rope.cpp ---
namespace src_m20 {
// Particles: dispatches rope rendering operator setup for C_OP_RenderRope.

namespace
{
struct RopeDefinition
{
    u8 pad[0x328];
    size_t* contextOffsets;
};
struct Collection
{
    u8 pad[0x98];
    RopeDefinition* definition;
    u8 padA0[0xc0];
    u8* contexts;
    u8 pad168[0xc0];
    float* data[25];
    size_t stride[25];
};
struct Entry
{
    Collection* particles;
    void* data;
    u16 renderer;
};
struct Context
{
    u8 pad[0x30];
    u8 flags;
};
struct RenderRope
{
    u8 pad[0xb0];
    u8 params[0x3c];
    float scale;
    bool enabled;
};

struct Accessor
{
    Collection* particles;
    struct Stream
    {
        size_t step;
        float* base;
    } streams[13];

    FORCEINLINE void Set(int stream, Collection* source, int attr)
    {
        streams[stream].step = source->stride[attr] / 4;
        streams[stream].base = source->data[attr];
    }

    FORCEINLINE void Init(Collection* source)
    {
        Set(0, source, 0);
        Set(1, source, 4);
        Set(2, source, 12);
        Set(3, source, 6);
        Set(4, source, 23);
        Set(5, source, 8);
        Set(6, source, 9);
        Set(7, source, 13);
        Set(12, source, 7);
        Set(10, source, 3);
        Set(11, source, 21);
        Set(8, source, 16);
    }
};

static DECOMP_NOINLINE Accessor* CParticleAttrAccessor_InitFull(Accessor* accessor, Collection* source)
{
    accessor->Init(source);
    accessor->Set(9, source, 24);
    accessor->particles = source;
    return accessor;
}

static DECOMP_NOINLINE Accessor* CParticleAttrAccessor_InitBasic(Accessor* accessor, Collection* source)
{
    accessor->Init(source);
    accessor->streams[9].base = nullptr;
    accessor->streams[9].step = 0;
    accessor->particles = source;
    return accessor;
}

extern "C" void RenderRope_140B03B90(Entry*, u8*, bool, float, Context*, Accessor);
extern "C" void RenderRope_140B04880(Entry*, u8*, bool, float, Context*, Accessor);
extern "C" void RenderRope_140B053A0(Entry*, u8*, bool, float, Context*, Accessor);
extern "C" void RenderRope_140B05F00(Entry*, u8*, bool, float, Context*, Accessor);
}

// @decomp va=0x140af76e0 symbol=RenderRope_Dispatch_140AF76E0 status=cleaned name=C_OP_RenderRope::vfunc_51 subsys=particles
extern "C" DECOMP_NOINLINE void RenderRope_Dispatch_140AF76E0(RenderRope* self, Entry* entry)
{
    Collection* source = entry->particles;
    auto* context = reinterpret_cast<Context*>(source->contexts + source->definition->contextOffsets[entry->renderer]);
    u8 flags = context->flags;
    Accessor accessor;
    if ((flags & 0x30) == 0x30)
        RenderRope_140B03B90(entry, self->params, self->enabled, self->scale, context,
            *CParticleAttrAccessor_InitFull(&accessor, source));
    else if (flags & 0x10)
        RenderRope_140B04880(entry, self->params, self->enabled, self->scale, context,
            *CParticleAttrAccessor_InitBasic(&accessor, source));
    else if (flags & 0x20)
        RenderRope_140B053A0(entry, self->params, self->enabled, self->scale, context,
            *CParticleAttrAccessor_InitFull(&accessor, source));
    else
        RenderRope_140B05F00(entry, self->params, self->enabled, self->scale, context,
            *CParticleAttrAccessor_InitBasic(&accessor, source));
}
} // namespace src_m20

// --- Merged from zqpt_screen.cpp ---
namespace src_m21 {
// Draws a client debug overlay cross oriented to the local player eye angles.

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

extern "C" void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);

namespace
{
struct Engine
{
    struct Methods
    {
        void* reserved[3];
        bool (*IsDedicated)(Engine*);
    }* methods;
};

struct Globals
{
    byte reserved[0x34];
    int maxClients;
    byte reserved38[0x40];
    byte* entities;
};

struct Player
{
    byte reserved[0x6300];
    int state;
};
extern "C" Engine* g_Engine_14D4EC388;
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void EyeAngles_140BE0A20(Player*, Vector*);

static FORCEINLINE Player* LocalPlayer()
{
    if (g_Engine_14D4EC388->methods->IsDedicated(g_Engine_14D4EC388))
        return nullptr;
    Player* player = nullptr;
    if (g_Globals_14D4EC368->maxClients >= 1)
    {
        player = *reinterpret_cast<Player**>(g_Globals_14D4EC368->entities + 0x3c048);
        if (!player || player->state == 2)
            return nullptr;
    }
    return player;
}
}

// @decomp va=0x140b78b90 symbol=ScreenCross_140B78B90 status=cleaned name=NDebugOverlay_Client::Cross3DOriented subsys=particles
extern "C" DECOMP_NOINLINE void ScreenCross_140B78B90(const Vector& origin, float size, int r, int g, int b,
    bool noDepthTest, float duration)
{
    if (g_Engine_14D4EC388->methods->IsDedicated(g_Engine_14D4EC388))
        return;
    const size_t address = reinterpret_cast<size_t>(LocalPlayer());
    Player* player = reinterpret_cast<Player*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(address)));
    if (!player)
        return;

    Vector right;
    Vector forward;
    struct ViewBasis
    {
        __declspec(align(16)) Vector up;
        __declspec(align(16)) Vector angles;
    } basis;
    Vector& up = basis.up;
    Vector& angles = basis.angles;
    EyeAngles_140BE0A20(player, &angles);
    AngleVectors_14042C3A0(angles, &forward, &right, &up);

    // Reuse the basis vectors as the endpoints for each stroke.
    float deltaZ = right.z * size;
    right.x *= size;
    right.y *= size;
    float rightX = origin.x + right.x;
    float leftX = origin.x - right.x;
    float rightY = origin.y + right.y;
    float leftZ = origin.z - deltaZ;
    float rightZ = origin.z + deltaZ;
    float leftY = origin.y - right.y;
    right.x = rightX;
    forward.x = leftX;
    right.y = rightY;
    right.z = rightZ;
    forward.z = leftZ;
    forward.y = leftY;
    Line(forward, right, r, g, b, noDepthTest, duration);

    up.x *= size;
    up.y *= size;
    up.z *= size;
    float topX = origin.x + up.x;
    float topY = origin.y + up.y;
    float topZ = origin.z + up.z;
    float bottomX = origin.x - up.x;
    float bottomY = origin.y - up.y;
    float bottomZ = origin.z - up.z;
    up.x = topX;
    up.y = topY;
    up.z = topZ;
    angles.x = bottomX;
    angles.y = bottomY;
    angles.z = bottomZ;
    Line(angles, up, r, g, b, noDepthTest, duration);
}
} // namespace src_m21

// --- Merged from zqpt_script_vectors.cpp ---
namespace src_m22 {
// Particles/script: ScriptDamageInfo vector scaling, copy, damage bits, and service toggle.

using namespace ScriptBinding;

extern "C" const SQTypeTag g_DamageInfoType_142348D70;


extern "C" void ScaleDamageVector_140BB37C0(Value*, float, const float*);
extern "C" void CopyDamageVector_140B38AC0(void*, const float*);

struct ScriptService
{
    struct Methods
    {
        void* reserved[16];
        void (*Enable)(ScriptService*, int);
    }* methods;
};
extern "C" ScriptService* g_Service_14234A768;

// @decomp va=0x140bc6180 symbol=EnableService_bc6180 status=cleaned name=EnableService subsys=particles
extern "C" DECOMP_NOINLINE int EnableService_bc6180(VM* vm)
{
    g_Service_14234A768->methods->Enable(g_Service_14234A768, vm->args[1].integer != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140bc4610 symbol=ScaleDamageVector_bc4610 status=cleaned name=ScaleDamageVector subsys=particles
extern "C" DECOMP_NOINLINE int ScaleDamageVector_bc4610(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& scale = args[2];
    float value = scale.type == 0x05000004 ? scale.number : float(scale.integer);
    Value* obj = arg.type == 0x01000001 ? nullptr : &arg;
    _ReadWriteBarrier();
    ScaleDamageVector_140BB37C0(obj, value, &args[3].tagLane + 1);
    return Finish(vm, 0);
}

// @decomp va=0x140bc46a0 symbol=CopyDamageVector_bc46a0 status=cleaned name=CopyDamageVector subsys=particles
extern "C" DECOMP_NOINLINE int CopyDamageVector_bc46a0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (info)
            CopyDamageVector_140B38AC0(info, &args[2].tagLane + 1);
    }
    else
        SQ_ReportError_1408DDB70("first parameter is not a ScriptDamageInfo object");
    return Finish(vm, 0);
}

// @decomp va=0x140bc44e0 symbol=AddDamageBits_bc44e0 status=cleaned name=AddDamageBits subsys=particles
extern "C" DECOMP_NOINLINE int AddDamageBits_bc44e0(VM* vm)
{
    const Value* __restrict args = vm->args;
    Value arg = args[1];
    const Value& index = args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    void* instance;
    if (arg.type != 0x01000001 && (instance = CastType(vm, &arg, &g_DamageInfoType_142348D70)))
    {
        u8* info = *static_cast<u8**>(instance);
        if (!info)
            SQ_ReportError_1408DDB70("Cannot set data on read-only damageinfo.");
        else
            *reinterpret_cast<int*>(info + 0x74) |= value;
    }
    else
        SQ_ReportError_1408DDB70("first parameter is not a ScriptDamageInfo object");
    return Finish(vm, 0);
}
} // namespace src_m22

// --- Merged from zqpt_sequence.cpp ---
namespace src_m23 {
extern "C" bool ModelMesh_EnsureCached(u8*);
extern "C" int FindSequence_14033DBC0(u8*, const char*);
extern "C" int LookupActivity_140B41320(u8*, const char*);
extern "C" int CStudioHdr_LookupSequence(u8*, const char*);
extern "C" void SequenceCallback_140B388E0();
extern "C" int SelectSequence_140B405D0(int, void (*)(), u8*, int, bool, void*, int, int);

// @decomp va=0x140b41520 symbol=LookupServerSequence_140B41520 status=cleaned name=sub_140b41520 subsys=particles
extern "C" DECOMP_NOINLINE int LookupServerSequence_140B41520(u8* hdr, const char* name)
{
    if (!hdr)
        return -1;
    if (!ModelMesh_EnsureCached(hdr))
        return -1;
    int index = FindSequence_14033DBC0(hdr, name);
    if (index >= 0)
        return index;
    int activity = LookupActivity_140B41320(hdr, name);
    if (activity != -1)
        return SelectSequence_140B405D0(1, SequenceCallback_140B388E0, hdr, activity, false, nullptr, 0, -1);
    int alternate = CStudioHdr_LookupSequence(hdr, name);
    return alternate >= 0 ? alternate : -1;
}
} // namespace src_m23
