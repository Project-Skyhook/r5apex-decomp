// Group nearby entities in batches of up to 128, tracking team masks and average positions.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include <string.h>
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityClusters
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
    FORCEINLINE void operator+=(const Vector& v) { x += v.x; y += v.y; z += v.z; }
    FORCEINLINE Vector operator/(float scale) const
    {
        float inv = 1.f / scale;
        Vector v;
        v.x = x * inv;
        v.y = y * inv;
        v.z = z * inv;
        return v;
    }
    FORCEINLINE Vector& operator=(const Vector& v) { x = v.x; y = v.y; z = v.z; return *this; }
};
struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte gap[0x450 - 0x234];
    Vector origin;
    byte gap2[0x594 - 0x45c];
    int team;
};
struct Entry { Entity* value; u32 serial; byte pad[36]; };
extern "C" Entry entries_14241F1A8[];
extern "C" void CalcAbsPosition_140D00790(Entity*);
static FORCEINLINE Entity* Resolve(const u32& h)
{
    if (h == ~0u)
        return nullptr;
    Entry& e = entries_14241F1A8[h == ~0u ? 65535 : int(h & 65535)];
    return e.serial == h >> 16 ? e.value : nullptr;
}
struct Cluster { Vector sum, center; int count; u32 teams; };
struct Globals { byte pad[16]; float time; };
extern "C" Globals* globals_14D4EC368;
extern "C" void Refresh_140C07AB0();
extern "C" CUtlVector<u32> entities_165C19878;
static CUtlVector<Cluster> clusters_142391770;
static int cursor_14D4EB69C;
static float next_14D4EA6B8;
}
using namespace EntityClusters;

// @decomp va=0x140c07de0 symbol=UpdateClusters_140C07DE0 status=cleaned name=EntityClusters_Update subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateClusters_140C07DE0()
{
    Refresh_140C07AB0();
    int end = _mm_cvtsi128_si32(_mm_cvtsi32_si128(entities_165C19878.m_Size));
    if (end <= 0)
        return;
    float now = globals_14D4EC368->time;
    if (now > next_14D4EA6B8)
    {
        clusters_142391770.m_Size = 0;
        cursor_14D4EB69C = 0;
        next_14D4EA6B8 = now + 0.5f;
    }
    end = cursor_14D4EB69C + 128 < end ? cursor_14D4EB69C + 128 : end;
    for (s64 i = cursor_14D4EB69C; i < end; ++i)
    {
        Entity* entity = Resolve(entities_165C19878.m_Memory.m_pMemory[i]);
        if (!entity)
            continue;
        if (u8(entity->flags >> 11) & 1)
            CalcAbsPosition_140D00790(entity);
        const Vector& pos = entity->origin;
        bool found = false;
        for (int j = 0; j < clusters_142391770.m_Size; ++j)
        {
            const Vector& probe = clusters_142391770.m_Memory.m_pMemory[j].center;
            float x = probe.x - pos.x;
            float y = probe.y - pos.y;
            float z = probe.z - pos.z;
            if (x*x + y*y + z*z <= 589824.f)
            {
                Cluster& c = clusters_142391770.m_Memory.m_pMemory[j];
                ++c.count;
                c.teams |= _mm_cvtsi128_si32(_mm_cvtsi32_si128(1u << entity->team));
                c.sum += pos;
                c.center = c.sum / float(c.count);
                found = true;
                break;
            }
        }
        if (!found)
        {
            Cluster value = {pos, pos, 1, 1u << entity->team};
            int index = clusters_142391770.AddToTail();
            memcpy(&clusters_142391770.m_Memory.m_pMemory[index], &value, sizeof(value));
        }
    }
    cursor_14D4EB69C = end;
}
