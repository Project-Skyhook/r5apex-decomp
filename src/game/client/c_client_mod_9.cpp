// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <float.h>
#include <intrin.h>
#include <cstring>
#include <windows.h>

// --- Merged from zq2c_ragdoll_sprite.cpp ---
namespace src_m0 {
namespace {
struct SpriteProperties {
    byte pad000[8];
    uint32 handle;
    byte pad00c[0x50 - 0xc];
    byte colorR, colorG;
    byte colorB;
    byte alpha;
    byte pad054[0x441 - 0x54];
    byte renderMode;
    byte pad442[0x451 - 0x442];
    byte materialMode;
    byte pad452[0x742 - 0x452];
    uint16 renderIndex;
    byte pad744[0xa08 - 0x744];
    float parameter;
    float animation[6];
    uint32 animationMode;
    byte pada28[0xa3c - 0xa28];
    uint32 colorAnimation[4];
};
struct Animated {
    byte pad000[0x8b8];
    uint32 sprite;
};
struct Ragdoll {
    byte pad000[0x1304];
    float spriteParameter;
};
struct EntitySlot {
    SpriteProperties* entity;
    uint32 serial;
    byte pad00c[20];
};
struct RenderMetadata {
    union {
        uint32 flags;
        struct {
            byte lowFlags[3];
            byte alpha;
        };
    };
    byte pad004[12];
};
struct RenderList {
    byte pad000[0xa2c40];
    RenderMetadata nodes[65536];
};
extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" RenderList g_RenderList_16434FF20;
extern "C" const byte g_BaseAnimatingType_142889A88[];
extern "C" const byte g_ClientRagdollType_1428898D0[];
extern "C" Ragdoll* DynamicCast_14119FA5C(Animated*, int, const void*, const void*, int);
extern "C" SpriteProperties* AttachRagdollGlow_14090BE80(Ragdoll*, float, bool);
extern "C" void SetSpriteRenderMode_140622FF0(SpriteProperties*, int, float, float);
extern "C" void OnSpriteChanged_140631CC0(void*, int);

static FORCEINLINE SpriteProperties* ResolveSprite(uint32 handle) {
    if (handle == uint32(-1))
        return nullptr;
    const EntitySlot& slot = g_EntitySlots_141F33F58[static_cast<uint16>(handle)];
    if (slot.serial != (handle >> 16))
        return nullptr;
    return slot.entity;
}

static FORCEINLINE void SetAlpha(SpriteProperties* sprite, RenderList* renderList, byte alpha) {
    if (sprite->alpha != alpha) {
        RenderMetadata& state = renderList->nodes[sprite->renderIndex];
        sprite->alpha = alpha;
        state.alpha = alpha;
    }
}
}

// @decomp va=0x14090bff0 symbol=CopyRagdollSprite status=cleaned name=CopyRagdollSprite subsys=client_entities
extern "C" void CopyRagdollSprite(Animated* destination, const Animated* source) {
    SpriteProperties* oldSprite = ResolveSprite(source->sprite);
    if (!oldSprite)
        return;
    Ragdoll* ragdoll = DynamicCast_14119FA5C(destination, 0, g_BaseAnimatingType_142889A88, g_ClientRagdollType_1428898D0, 0);
    if (!ragdoll)
        return;
    const float parameter = oldSprite->parameter;
    ragdoll->spriteParameter = parameter;
    SpriteProperties* newSprite = AttachRagdollGlow_14090BE80(ragdoll, parameter, false);
    if (!newSprite)
        return;
    const int mode = oldSprite->materialMode;
    const int currentMode = newSprite->materialMode;
    RenderList* renderList = &g_RenderList_16434FF20;

    if (mode != currentMode) {
        u64 scaled;
        _addcarry_u64(0, newSprite->renderIndex, newSprite->renderIndex, &scaled);
        newSprite->materialMode = static_cast<byte>(mode);
        u32& flags = *reinterpret_cast<u32*>(reinterpret_cast<byte*>(renderList->nodes) + 8 * scaled);
        flags &= ~0x1e0u;
        flags |= (mode & 0xf) << 5;
    }
    SetSpriteRenderMode_140622FF0(newSprite, oldSprite->renderMode, FLT_MAX, 0.0f);
    newSprite->colorR = 255;
    newSprite->colorG = 255;
    newSprite->colorB = 255;
    SetAlpha(newSprite, renderList, 0xff);
    SetAlpha(oldSprite, renderList, 0);
    newSprite->colorAnimation[0] = oldSprite->colorAnimation[0];
    newSprite->colorAnimation[1] = oldSprite->colorAnimation[1];
    newSprite->colorAnimation[2] = oldSprite->colorAnimation[2];
    newSprite->animationMode = oldSprite->animationMode;
    newSprite->colorAnimation[3] = oldSprite->colorAnimation[3];
    newSprite->animation[0] = oldSprite->animation[0];
    newSprite->animation[1] = oldSprite->animation[1];
    newSprite->animation[2] = oldSprite->animation[2];
    newSprite->animation[3] = oldSprite->animation[3];
    newSprite->animation[4] = oldSprite->animation[4];
    newSprite->animation[5] = oldSprite->animation[5];
    OnSpriteChanged_140631CC0(reinterpret_cast<byte*>(newSprite) + 0x18, 1);
}
} // namespace src_m0

// --- Merged from zq2c_records.cpp ---
namespace src_m1 {
// Inserts and initializes N records at an index in the client buffer vector, shifting the tail.

namespace
{
struct Record
{
    void* ptr;
    float value;
};
static_assert(sizeof(Record) == 16, "Record size");

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Record* m_pMemory;           // +0x00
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
            m_pMemory = (Record*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Record*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
    }

};

extern "C" TailVector<sizeof(Record)> g_Records_164C68D70;
}

// @decomp va=0x1408ffd00 symbol=InsertRecords_1408FFD00 status=cleaned name=ClientBuffers_InsertRecords subsys=client_entities
extern "C" int InsertRecords_1408FFD00(void*, int index, int n)
{
    auto* list = &g_Records_164C68D70;
    if (!n)
        return index;
    list->ReserveTail(list->m_Size, n);
    list->m_Size += n;
    s64 remain = list->m_Size - index - n;
    if (remain > 0 && n > 0)
    {
        memmove(list->m_Memory.m_pMemory + (index + n), list->m_Memory.m_pMemory + index, remain * sizeof(Record));
    }
    for (int i = 0; i < n; ++i)
    {
        Record& rec = list->m_Memory.m_pMemory[index + i];
        rec.ptr = nullptr;
        rec.value = -1.0f;
    }
    return index;
}
} // namespace src_m1

// --- Merged from zq2c_render_slot.cpp ---
namespace src_m2 {
namespace
{
struct Model;
struct ClientRenderable
{
    struct Methods
    {
        void* reserved;
        Model* (*GetModel)(ClientRenderable*);
    }* methods;
};
struct Model
{
    struct Methods
    {
        void* reserved[6];
        void (*Report)(Model*);
    }* methods;
};
struct RenderableSlot
{
    ClientRenderable* renderable;
    u16 next;
    u16 reserved;
    u32 flags;
};
struct VisibilitySlot
{
    u32 timestamp;
    float fraction;
    u64 mask;
};
struct ClientLeafSystem
{
    byte reserved[0x38];
    s64 occupied[128];
    byte reserved438[0x2c38 - 0x438];
    RenderableSlot renderables[8192];
    byte reserved22C38[0xa2c40 - 0x22c38];
    VisibilitySlot visibility[8192];
};
extern "C" ClientLeafSystem g_LeafSystem_16434FF20;
extern "C" u32 g_NextRenderable_16434FF4C;
extern "C" u32 g_RenderableGroups_16434FF50;
extern "C" CRITICAL_SECTION g_RenderableLock_164323518;
extern "C" byte g_RenderableType_142888EE0;
extern "C" byte g_ParticleType_142889780;
extern "C" void* DynamicCast_14119FA5C(void*, int, const void*, const void*, int);
extern "C" void Warning_1408DDC70(const char*, ...);
}

// @decomp va=0x1405c86d0 symbol=AllocateRenderSlot_1405C86D0 status=cleaned name=AllocateRenderSlot subsys=client_entities
extern "C" DECOMP_NOINLINE u16 AllocateRenderSlot_1405C86D0()
{
    EnterCriticalSection(&g_RenderableLock_164323518);
    u32 group = g_NextRenderable_16434FF4C >> 6;
    u16 index;
    u64 available;
    for (; group < 128; ++group)
    {
        available = ~static_cast<u64>(g_LeafSystem_16434FF20.occupied[group]);
        if (available)
            goto allocateSlot;
    }

    for (const auto* entry = g_LeafSystem_16434FF20.renderables;
         reinterpret_cast<intptr_t>(entry) < reinterpret_cast<intptr_t>(g_LeafSystem_16434FF20.renderables + 8192); ++entry)
    {
        ClientRenderable* renderable = entry->renderable;
        if (renderable && !DynamicCast_14119FA5C(renderable, 0, &g_RenderableType_142888EE0, &g_ParticleType_142889780, 0))
        {
            if (Model* model = renderable->methods->GetModel(renderable))
                model->methods->Report(model);
        }
    }
    Warning_1408DDC70("More than %u potentially visible objects, check log for details!\n", 8192u);

    index = 0xffff;
unlock:
    LeaveCriticalSection(&g_RenderableLock_164323518);
    return index;

allocateSlot:
    {
        const u32 bit = static_cast<u32>(__popcnt64((available - 1) & ~available));
        const u32 slot = (group << 6) + bit;
        g_NextRenderable_16434FF4C = slot + 1;

        RenderableSlot& entry = g_LeafSystem_16434FF20.renderables[slot];
        entry.next = 0xffff;
        entry.renderable = nullptr;
        entry.flags = 0x100008;
        VisibilitySlot& visibility = g_LeafSystem_16434FF20.visibility[slot];
        std::memset(&visibility, 0, sizeof(visibility));
        visibility.fraction = -1.0f;

        g_LeafSystem_16434FF20.occupied[group] |= 1ull << bit;
        _ReadWriteBarrier();
        if (g_RenderableGroups_16434FF50 <= group)
            g_RenderableGroups_16434FF50 = group + 1;
        index = static_cast<u16>(slot);
        goto unlock;
    }
}
} // namespace src_m2
