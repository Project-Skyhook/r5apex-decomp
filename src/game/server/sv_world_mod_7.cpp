// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <float.h>
#include <xmmintrin.h>
#include <string.h>
#include <intrin.h>

// --- Merged from zqsw_entity_output.cpp ---
namespace src_m0 {
namespace ServerSignals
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
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace ServerSignals;


struct ServerSignals::Entity
{
    char pad[0xb90];
    bool disabled;
    char reserved[7];
    Output startTouch;
    Output startTouchAll;
    Output endTouch;
    Output endTouchAll;
    Output touching;
    Output notTouching;
    char data[0x18];
    int touchCount;
};

// @decomp va=0x140d02b80 symbol=FireEntityOutput_140D02B80 status=cleaned name=FireEntityOutput subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireEntityOutput_140D02B80(Entity* self, Input* input)
{
    Variant value;
    auto output = reinterpret_cast<Output*>(reinterpret_cast<char*>(self) + 0x4c8);
    Fire_140D0D140(output, value, input->activator, self, 0.0f);
}
} // namespace src_m0

// --- Merged from zqsw_flatten_direction.cpp ---
namespace src_m1 {
namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    struct Methods
    {
        void* slots[312];
        Vector* (*Direction)(Entity*, Vector*);
        void* reserved;
        Vector* (*EyeDirection)(Entity*, Vector*);
    }* methods;
};

__forceinline Vector* Flatten(Vector* v)
{
    v->z = 0;
    float inv = 1.0f / (_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(v->x * v->x + v->y * v->y))) + FLT_MIN);
    v->x *= inv;
    v->y *= inv;
    return v;
}
}

// @decomp va=0x140cdb750 symbol=Direction2D_140CDB750 status=cleaned name=Direction2D subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* Direction2D_140CDB750(Entity* npc, Vector* out)
{
    npc->methods->Direction(npc, out);
    return Flatten(out);
}
} // namespace src_m1

// --- Merged from zqsw_gather.cpp ---
namespace src_m2 {
// Collect the hierarchy breadth-first and capture absolute positions.

namespace PositionList
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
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
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE s32 AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(m_Memory.m_nAllocationCount + need);
        ++m_Size;
        return elem;
    }
};

struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte gap[0x314 - 0x234];
    u32 child, sibling;
    byte gap2[0x450 - 0x31c];
    Vector origin, angles;
};
struct Entry { Entity* value; u32 serial; byte pad[36]; };
extern "C" Entry entries_14241F1A8[];
extern "C" void CalcAbsPosition_140D00790(Entity*);

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& e = entries_14241F1A8[u16(handle)];
    Entity* value = e.serial == handle >> 16 ? e.value : nullptr;
    return value;
}
struct Snapshot { Entity* entity; Vector origin; };
extern "C" CUtlVector<Snapshot> positions_1423CADC8;
extern "C" int NewEntry_1401B4970(CUtlVector<Snapshot>*);
}
using namespace PositionList;

// @decomp va=0x140d7f6a0 symbol=Gather_140D7F6A0 status=cleaned name=EntityHierarchy_GatherPositions subsys=server_and_world
extern "C" DECOMP_NOINLINE void Gather_140D7F6A0(void*, Entity* entity)
{
    if (!entity)
        return;
    int index = NewEntry_1401B4970(&positions_1423CADC8);
    positions_1423CADC8.m_Memory.m_pMemory[index].entity = entity;
    int i = 0;
    for (;;)
    {
        for (Entity* child = Resolve(entity->child); child; child = Resolve(child->sibling))
        {
            int slot = positions_1423CADC8.AddToTail();
            positions_1423CADC8.m_Memory.m_pMemory[slot].entity = child;
        }
        if (++i >= positions_1423CADC8.m_Size)
            break;
        entity = positions_1423CADC8.m_Memory.m_pMemory[i].entity;
    }
    for (int j = 0; j < positions_1423CADC8.m_Size; ++j)
    {
        Entity* current = positions_1423CADC8.m_Memory.m_pMemory[j].entity;
        if (u8(current->flags >> 11) & 1)
            CalcAbsPosition_140D00790(current);
        positions_1423CADC8.m_Memory.m_pMemory[j].origin = current->origin;
    }
}
} // namespace src_m2
