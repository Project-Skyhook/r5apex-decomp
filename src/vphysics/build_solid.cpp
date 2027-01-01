#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <cassert>
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE void* Allocate(size_t size)
{
    Memory();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}

static FORCEINLINE void* AllocateZeroed(int size)
{
    void* result = Allocate(size);
    assert(result);
    memset(result, 0, size);
    return result;
}

struct Pool
{
    int size, capacity;
    size_t count;
    void** data;
};
struct Face
{
    byte reserved[0x10];
    Face* next;
    byte links[0x10];
    Face* opposite;
    byte state;
    bool hidden;
    byte extra[0x120 - 0x32];
    float x, y, z;
};
struct Solid
{
    byte state[0x30];
    Pool* pool;
    byte extra[0x20];
    Face* faces;
};
struct Builder
{
    Solid* solid;
    void* result;
};
struct FaceList
{
    u16 capacity, count;
    Face** items;
};
struct Writer
{
    byte data[0x50];
};
extern "C" void* Compute_14054FCD0(Solid*);
extern "C" void ClearPool_140589950(Pool*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void UpdateFace_14054E940(Face*);
extern "C" void Grow_14058A250(FaceList*);
extern "C" unsigned ComputeSize_14054CFF0(Writer*, FaceList*);
extern "C" void Write_14054D700(Writer*, void*);
extern "C" void Release_14054D7E0(Writer*);
}

// @decomp va=0x1405576a0 symbol=BuildSolid_1405576A0 status=cleaned name=BuildSolid subsys=physics
extern "C" DECOMP_NOINLINE void BuildSolid_1405576A0(Builder* self)
{
    auto pool = static_cast<Pool*>(Allocate(sizeof(Pool)));
    if (pool)
    {
        pool->capacity = 500;
        pool->size = 16;
        pool->count = 0;
        pool->data = static_cast<void**>(AllocateZeroed(500 * sizeof(void*)));
    }
    else
        pool = nullptr;
    assert(pool);
    self->solid->pool = pool;
    void* error = Compute_14054FCD0(self->solid);
    Pool* currentPool = self->solid->pool;
    if (currentPool)
    {
        ClearPool_140589950(currentPool);
        Delete_14117FCF0(currentPool, sizeof(Pool));
    }
    self->solid->pool = nullptr;
    if (error)
    {
        self->solid = nullptr;
        self->result = nullptr;
        return;
    }

    for (Face* face = self->solid->faces; face; face = face->next)
        UpdateFace_14054E940(face);
    Solid* solid = self->solid;
    for (Face* face = solid->faces; face; face = face->next)
        face->opposite = nullptr;
    for (Face* face = solid->faces; face; face = face->next)
    {
        if (face->hidden || face->opposite)
            continue;
        Face* best = nullptr;
        float minimum = 0;
        for (Face* other = solid->faces; other; other = other->next)
        {
            if (other->hidden)
                continue;
            // Keep the y product before the x and z loads.
            float dot = _mm_cvtss_f32(_mm_mul_ss(_mm_load_ss(&face->y), _mm_load_ss(&other->y)));
            _ReadBarrier();
            dot += static_cast<const volatile float&>(face->x) * other->x;
            dot += static_cast<const volatile float&>(face->z) * other->z;
            if (!best || minimum > dot)
            {
                minimum = dot;
                best = other;
            }
        }
        face->opposite = best;
        best->opposite = face;
    }

    FaceList list;
    list.capacity = 0;
    list.count = 0;
    list.items = nullptr;
    for (Face* face = self->solid->faces; face; face = face->next)
    {
        if (!face->hidden)
        {
            if (list.count >= list.capacity)
                Grow_14058A250(&list);
            list.items[list.count++] = face;
        }
    }
    Writer writer;
    memset(&writer, 0, sizeof(writer));
    unsigned size = ComputeSize_14054CFF0(&writer, &list) + 32;
    void* raw = Allocate(size);
    assert(raw);
    *static_cast<u32*>(raw) = 0x65981234;
    void* result = reinterpret_cast<void*>((uintptr_t(raw) + 31) & ~uintptr_t(15));
    memcpy(static_cast<byte*>(result) - sizeof(raw), &raw, sizeof(raw));
    Write_14054D700(&writer, result);
    Release_14054D7E0(&writer);
    if (list.items != reinterpret_cast<Face**>(&list + 1) && list.items)
    {
        void* data = list.items;
        Memory();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
    }
    self->result = result;
}
