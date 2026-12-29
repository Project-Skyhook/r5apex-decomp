// Source Engine particles: prop anim cycle sync, map teardown, physics shape query.
#include "tier0/platform.h"

namespace
{
struct IMemAllocVtbl
{
    void* slot0;
    void* (__fastcall* Alloc)(void* self, size_t size);       // +0x08
    void* slot10;
    void* slot18;
    void* slot20;
    void  (__fastcall* Free)(void* self, void* ptr);          // +0x28
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct AnimEntityVtbl
{
    void* slots[49];
    void* (__fastcall* GetBaseAnimating)(void* self); // +0x188
};

struct AnimEntity
{
    AnimEntityVtbl* vtbl;
    u8  pad_08[0xfd8];
    s32 sequenceFe0;    // +0xfe0
    u8  pad_fe4[0x1bc];
    void* syncList[8];  // +0x11a0
    s32 syncCount;      // +0x11e0
};

struct PropSyncEntry
{
    s32   propHandle;  // +0x00
    char  seqName[64]; // +0x04
    s32   sequence;    // +0x44
    float startCycle;  // +0x48
    float rate;        // +0x4c
};
static_assert(sizeof(PropSyncEntry) == 0x50, "PropSyncEntry size");

struct AnimBase
{
    u8  pad_00[0x08];
    s32 handle; // +0x08
};

struct RBTreeGlobal
{
    u8* mem;        // +0x00
    u16 capacity;   // +0x08
    u8  pad_0a[0x06];
    s64 allocSize;  // +0x10
    u32 count;      // +0x18
    u16 head;       // +0x1c
    u16 root;       // +0x1e
};

struct ShapeQueryCtx
{
    u8  pad_00[0x04];
    s32 shapeType;       // +0x04
    u8  pad_08[0x18];
    u8  body[0x1460];    // +0x20
    u64 pGeom;           // +0x1480
    s32 hasHit;          // +0x1488
    u8  pad_148c[0x14];
    u8  flagA;           // +0x14a0
    u8  pad_14a1[0xf7];
    u8  flagB;           // +0x1598
    u8  pad_1599[0xf7];
    u8  tail[0x60];      // +0x1690
};

struct Quat
{
    float x, y, z, w;
};

struct ShapeObj
{
    u8   pad_00[0x2e90];
    Quat rot; // +0x2e90
};
} // namespace

extern "C" {
extern IMemAlloc* g_pMemAlloc;      // 0x14d40b538
extern RBTreeGlobal g_partTree;     // 0x14234c0b8

IMemAlloc* __fastcall CreateGlobalMemAlloc();
void __fastcall sub_1401f9c10(char* dst, const char* src, s32 len);
const char* __fastcall sub_140b61e30(AnimEntity* ent);
const char* __fastcall sub_140b4ccf0(AnimEntity* ent, s32 seq);
void __cdecl sub_1408ddb70(const char* fmt, ...);

u16* __fastcall sub_140bcaae0(void* unused, u16 idx);
void __fastcall sub_140bc21e0(void* entry);

void __fastcall sub_140a7dac0(ShapeQueryCtx* ctx);
s32 __fastcall sub_140a906c0(ShapeQueryCtx* ctx, void* outBuf, void* shapeA);
void __fastcall sub_140a746c0(ShapeQueryCtx* ctx, void* outGeom, float x, float y, float z);
void __fastcall sub_140f57f60(ShapeQueryCtx* ctx, void* outGeom, const float* axis);
s32 __fastcall sub_140a91430(ShapeQueryCtx* ctx, void* outResult, s32 flags);
}

// @decomp va=0x140b518f0 symbol=Anim_InitPropCycleSync_ag status=cleaned name=sub_140b518f0 subsys=particles
extern "C" DECOMP_NOINLINE void Anim_InitPropCycleSync_ag(AnimEntity* self, AnimEntity* prop, float startCycle, float rate, const char* seqName)
{
    if (prop && prop->vtbl->GetBaseAnimating(prop))
    {
        IMemAlloc* pMem = g_pMemAlloc;
        if (!pMem)
        {
            pMem = CreateGlobalMemAlloc();
            g_pMemAlloc = pMem;
        }
        PropSyncEntry* entry = static_cast<PropSyncEntry*>(pMem->vtbl->Alloc(pMem, sizeof(PropSyncEntry)));
        if (entry)
            entry->propHandle = -1;
        else
            entry = nullptr;

        AnimBase* anim = static_cast<AnimBase*>(prop->vtbl->GetBaseAnimating(prop));
        entry->propHandle = anim ? anim->handle : -1;
        sub_1401f9c10(entry->seqName, seqName, 64);
        entry->startCycle = startCycle;
        entry->rate = rate;
        entry->sequence = self->sequenceFe0;
        self->syncList[self->syncCount++] = entry;
        return;
    }

    const char* propName = prop ? sub_140b61e30(prop) : "null";
    const char* seqStr = sub_140b4ccf0(self, self->sequenceFe0);
    sub_1408ddb70(
        "\nInitiating anim cycle sync for prop. The prop entity should be a valid animating entity. Entity: %s; PropEntity: %s; Sequence: %s\n",
        sub_140b61e30(self),
        propName,
        seqStr);
}



