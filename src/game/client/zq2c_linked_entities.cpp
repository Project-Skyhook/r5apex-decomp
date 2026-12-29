#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float rows[3][4]; };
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

struct Entity
{
    void* methods;
    int handle;
    byte pad[0x870 - 12];
    Matrix transform;
};

template<int MatchOffset>
struct LinkedEntity : Entity
{
    byte reserved[MatchOffset - sizeof(Entity)];
    int group;
};

template<int MatchOffset>
struct EntityList
{
    LinkedEntity<MatchOffset>** entities;
    s64 allocation, grow;
    int count;
};

extern "C" EntityList<0xa14> g_Entities_16434DBD8;
extern "C" EntityList<0xaa8> g_Entities_16447CB48;
extern "C" void ComputeOrigin_14061F810(Entity*);

extern "C" void MatrixAngles_14042AAA0(const Matrix*, Vector*);
extern "C" void SetParent_14061AE90(Entity*, Entity*, int, int);
extern "C" void SetOrigin_14061E9A0(Entity*, const Vector*);
extern "C" void SetAngles_14061ECA0(Entity*, const Vector*);

struct Allocator
{
    virtual void v0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct HandleList
{
    int* entries;
    long long capacity;
    long long growSize;
    int size;

    __forceinline void EnsureCapacity(long long requested)
    {
        u64 diff;
        _subborrow_u64(0, requested, capacity, &diff);
        if (s64(diff) <= 0 || growSize < 0)
            return;

        long long newCapacity = capacity;
        if (growSize)
        {
            s64 base = requested - 1;
            newCapacity = growSize - base % growSize + base;
        }
        else
        {
            if (!newCapacity)
                newCapacity = 8;
            if (newCapacity >= requested)
                goto resize;
            do
                newCapacity *= 2;
            while (newCapacity < requested);
        }

        _ReadWriteBarrier();
        if (newCapacity < requested)
        {
            if (newCapacity == 0 && requested < 0)
                newCapacity = -1;
            else
                while (newCapacity < requested)
                    newCapacity = (newCapacity + requested) / 2;
        }

    resize:
        auto* allocator = g_Allocator_14D40B538;
        capacity = newCapacity;
        _ReadWriteBarrier();
        int* data = entries;
        if (data)
        {
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                newCapacity = capacity;
                data = entries;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            entries = static_cast<int*>(allocator->Reallocate(data, newCapacity * sizeof(*entries)));
        }
        else
        {
            const size_t bytes = newCapacity * sizeof(*entries);

            allocator = (Allocator*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)allocator));
            if (!allocator)
                g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
            entries = static_cast<int*>(allocator->Allocate(bytes));
        }
    }
};

template<int Offset>
struct Parent : Entity
{
    byte reserved[Offset - sizeof(Entity)];
    HandleList handles;
};

template<int MatchOffset, int Offset>
static FORCEINLINE void AttachGroup(EntityList<MatchOffset>& list, int group, Parent<Offset>* parent)
{
    s64 count = list.count;
    if (count <= 0) return;
    for (s64 index = 0; index < count; ++index)
    {
        union
        {
            LinkedEntity<MatchOffset>* child;
            u32 handle;
        } current;
        current.child = (decltype(current.child))_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)list.entities[index]));
        if (current.child->group != group)
            continue;
        ComputeOrigin_14061F810(parent);
        ComputeOrigin_14061F810(current.child);
        Vector origin, angles;
        const Matrix& inverse = parent->transform;
        alignas(16) Matrix relative;
        __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(kTranslationMask));
        __m128 i = LoadRow(inverse.rows[0]);
        __m128 j = LoadRow(inverse.rows[1]);
        __m128 k = LoadRow(inverse.rows[2]);
        __m128 b = LoadRow(current.child->transform.rows[1]);
        __m128 a = LoadRow(current.child->transform.rows[0]);
        __m128 c = LoadRow(current.child->transform.rows[2]);
        __m128 row0 = MultiplyRow(i, a, b, c, mask);
        _mm_store_ps(relative.rows[0], row0);
        __m128 row1 = MultiplyRow(j, a, b, c, mask);
        _mm_store_ps(relative.rows[1], row1);
        __m128 row2 = MultiplyRow(k, a, b, c, mask);
        _mm_store_ps(relative.rows[2], row2);
        MatrixAngles_14042AAA0(&relative, &angles);

        origin.x = _mm_cvtss_f32(_mm_shuffle_ps(row0, row0, 255));
        origin.y = _mm_cvtss_f32(_mm_shuffle_ps(row1, row1, 255));
        origin.z = _mm_cvtss_f32(_mm_shuffle_ps(row2, row2, 255));
        SetOrigin_14061E9A0(current.child, &origin);
        SetAngles_14061ECA0(current.child, &angles);
        SetParent_14061AE90(current.child, parent, 0, 0);
        current.handle = current.child->handle;
        const int elem = parent->handles.size;
        parent->handles.EnsureCapacity(elem + 1);
        int* entries = parent->handles.entries;
        ++parent->handles.size;
        u32 handle;
        _addcarry_u32(0, 0, current.handle, &handle);
        entries[elem] = handle;
    }
}
}

// @decomp va=0x1405e2510 symbol=AttachLinkedEntities_1405E2510 status=cleaned name=AttachLinkedEntities subsys=client_entities
extern "C" DECOMP_NOINLINE void AttachLinkedEntities_1405E2510(int group, Parent<0xa08>* parent)
{
    AttachGroup(g_Entities_16434DBD8, group, parent);
}

// @decomp va=0x1406ca000 symbol=AttachLinkedEntities_1406CA000 status=cleaned name=AttachLinkedEntities subsys=client_entities
extern "C" DECOMP_NOINLINE void AttachLinkedEntities_1406CA000(int group, Parent<0xa28>* parent)
{
    AttachGroup(g_Entities_16447CB48, group, parent);
}

