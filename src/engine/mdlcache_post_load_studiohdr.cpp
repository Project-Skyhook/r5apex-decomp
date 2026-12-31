#include "tier0/pointer_bits.h"
// Source Engine engine_core: Post-processes a loaded studiohdr and builds its masked bone index list.

#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* pad0[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct ConVar
{
    u8 pad[0x6c];
    int intValue;
};

struct HashService
{
    struct VTable
    {
        void* pad0[3];
        int (*Hash)(HashService*, const void* data); // 0x18
    }* vtable;
};

struct StudioBone
{
    u8 pad0[0x0c];
    u8 flags;      // 0x0c
    u8 pad0d[0x0b];
    int field18;   // 0x18
    u8 pad1c[0xd0 - 0x1c];
};

static_assert(sizeof(StudioBone) == 0xd0, "StudioBone size");

struct StudioSubA
{
    u8 pad0[0xa4];
    int offsetA4;  // 0xa4
    int padA8;
    int hashAC;    // 0xac
    u8 padB0[0xb8 - 0xb0];
};

static_assert(sizeof(StudioSubA) == 0xb8, "StudioSubA size");

struct StudioHdr
{
    int id;             // 0x00
    int version;        // 0x04
    int checksum;       // 0x08
    int nameOffset;     // 0x0c
    u8 pad10[0x9c - 0x10];
    u32 flags;          // 0x9c
    int numSubA;        // 0xa0
    int subAOffset;     // 0xa4
    u8 padA8[0xc0 - 0xa8];
    int numBones;       // 0xc0
    int boneOffset;     // 0xc4
    u8 padC8[0x13c - 0xc8];
    int hashOffset;     // 0x13c
    u8 pad140[0x158 - 0x140];
    int isVirtual;      // 0x158
    int pad15c;
    int modelHandle;    // 0x160
    u8 pad164[0x180 - 0x164];
    int hash180;        // 0x180

    FORCEINLINE StudioBone* Bone(int i)
    {
        if (static_cast<unsigned>(i) >= static_cast<unsigned>(numBones)) i = 0;
        return reinterpret_cast<StudioBone*>(reinterpret_cast<u8*>(this) + boneOffset + static_cast<s64>(i) * sizeof(StudioBone));
    }
};

struct VirtualBoneRef
{
    u8 pad0[8];
    StudioBone* bone; // 0x08
    u8 pad10[8];
};

static_assert(sizeof(VirtualBoneRef) == 0x18, "VirtualBoneRef size");

struct VirtualModel
{
    u8 pad0[8];
    VirtualBoneRef* bones; // 0x08
    u8 pad10[0x10];
    int numBones;          // 0x20
};

struct ModelInfo
{
    struct VTable
    {
        void* pad0[0x130 / 8];
        VirtualModel* (*GetVirtualModel)(ModelInfo*, StudioHdr* hdr, u16 handle); // 0x130
    }* vtable;
};

struct MDLCache
{
    u8 pad0[0x60];
    volatile long loadCount; // 0x60
};

struct ModelData
{
    u8 pad0[0x60];
    u16* boneIndices; // 0x60
    s64 capacity;     // 0x68
    s64 grow;         // 0x70
    int count;        // 0x78
};

extern "C" ConVar* g_CheckHdr_14172E398;
extern "C" HashService* g_Hash_14B3776F0;
extern "C" ModelInfo* g_ModelInfo_14D40B328;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void CheckHdr_1401E3160(StudioHdr* hdr, int level);
extern "C" void Warning_140464C60(const char* fmt, ...);
extern "C" void UtlVecGrow_1401E9760(u16** vec, int count);

static FORCEINLINE Allocator* GetAllocator()
{
    Allocator* a = g_Allocator_14D40B538;
    if (!a)
    {
        a = CreateAllocator_140462930();
        g_Allocator_14D40B538 = a;
    }
    return a;
}

static FORCEINLINE int GetBoneCount(StudioHdr* hdr)
{
    if (!hdr->isVirtual)
        return hdr->numBones;
    return g_ModelInfo_14D40B328->vtable->GetVirtualModel(
        g_ModelInfo_14D40B328, hdr, static_cast<u16>(hdr->modelHandle))->numBones;
}

static FORCEINLINE StudioBone* GetBonePtr(StudioHdr* hdr, int i)
{
    if (!hdr->isVirtual)
        return hdr->Bone(i);
    VirtualModel* vm = PointerOps::ThroughCarry(g_ModelInfo_14D40B328->vtable->GetVirtualModel(
        g_ModelInfo_14D40B328, hdr, static_cast<u16>(hdr->modelHandle)));
    return vm->bones[i].bone;
}
}

// @decomp-ltcg
// @decomp va=0x1401e7360 symbol=MDLCache_PostLoadStudioHdr_1401E7360 status=cleaned name=sub_1401e7360 subsys=engine_core
extern "C" DECOMP_NOINLINE void MDLCache_PostLoadStudioHdr_1401E7360(
    MDLCache* self, StudioHdr* hdr, void*, ModelData* data, u16 modelHandle)
{
    int level = g_CheckHdr_14172E398->intValue;
    if (level > 0)
        CheckHdr_1401E3160(hdr, level);

    if (g_Hash_14B3776F0 && hdr->hash180 == 0)
    {
        hdr->hash180 = g_Hash_14B3776F0->vtable->Hash(
            g_Hash_14B3776F0, reinterpret_cast<u8*>(hdr) + hdr->hashOffset);
        for (int i = 0; i < hdr->numSubA; ++i)
        {
            StudioSubA* sub = reinterpret_cast<StudioSubA*>(
                reinterpret_cast<u8*>(hdr) + hdr->subAOffset + static_cast<s64>(i) * sizeof(StudioSubA));
            sub->hashAC = g_Hash_14B3776F0->vtable->Hash(
                g_Hash_14B3776F0, reinterpret_cast<u8*>(sub) + sub->offsetA4);
        }
    }

    if (hdr->isVirtual == 0)
    {
        bool hasAny = false;
        for (int i = 0; i < hdr->numBones; ++i)
        {
            if (hdr->Bone(i)->field18 != 0)
            {
                hasAny = true;
                break;
            }
        }
        if (!hasAny)
            hdr->flags |= 0x100000;
    }

    _InterlockedIncrement(&self->loadCount);

    if (hdr->version < 0x35)
    {
        const char* name = hdr->nameOffset ? (reinterpret_cast<const char*>(hdr) + hdr->nameOffset) : nullptr;
        Warning_140464C60("MDLCache: %s needs to be recompiled\n", name);
    }

    hdr->modelHandle = modelHandle;
    if (hdr->isVirtual != 0)
        return;

    int matchCount = 0;
    for (int i = 0; i < GetBoneCount(hdr); ++i)
    {
        if (GetBonePtr(hdr, i)->flags & 8)
            ++matchCount;
    }

    if (matchCount != 0)
    {
        data->count = 0;
        _ReadBarrier();
        if (data->grow >= 0)
        {
            if (data->boneIndices)
            {
                Allocator* alloc = GetAllocator();
                alloc->methods->Free(alloc, data->boneIndices);
                data->boneIndices = nullptr;
            }
            data->capacity = 0;
        }
        UtlVecGrow_1401E9760(&data->boneIndices, matchCount);
        u16* outPtr = data->boneIndices;
        int out = 0;
        for (int i = 0; i < GetBoneCount(hdr) && out < matchCount; ++i)
        {
            if (GetBonePtr(hdr, i)->flags & 8)
                outPtr[out++] = static_cast<u16>(i);
        }
    }
}
