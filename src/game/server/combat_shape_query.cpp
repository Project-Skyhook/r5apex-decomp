// Weapons & Combat: server-side shape query against combat geometry cache (0x140f65700).

#include "tier0/platform.h"
#include <string.h>
#include <cassert>
#include "tier0/wide_bits.h"

namespace CombatShapeQueryServer
{
struct IMemAllocObj;
struct IMemAlloc
{
    void* (*v0)(IMemAllocObj*);
    void* (*Alloc)(IMemAllocObj*, size_t);
    void* v2;
    void* v3;
    void* v4;
    void (*Free)(IMemAllocObj*, void*);
};

struct IMemAllocObj
{
    IMemAlloc* vtbl;
};

extern "C" IMemAllocObj* g_pMemAlloc_14D40B538;
extern "C" IMemAllocObj* CreateGlobalMemAlloc_140462930();

struct HitEntry
{
    u8 pad0[8];
    u64 handle;     // +8
    float pos0;     // +16
    float pos1;     // +20
    float pos2;     // +24
    float norm0;    // +28
    float norm1;    // +32
    float norm2;    // +36
    float frac;     // +40
    u8 pad2c[92];
    u8 flag;        // +136
    u8 pad89[7];
};
static_assert(sizeof(HitEntry) == 144, "HitEntry layout");

struct OutHit
{
    float frac;     // +0
    float norm0;    // +4
    float norm1;    // +8
    float norm2;    // +12
    float pos0;     // +16
    float pos1;     // +20
    float pos2;     // +24
    u32 pad1c;      // +28
    u64 handle;     // +32
    u8 flag;        // +40
    u8 pad29[7];
};
static_assert(sizeof(OutHit) == 48, "OutHit layout");

struct ShapeQueryCtx
{
    u8 flag0;               // +0x0000
    u8 flag1;               // +0x0001
    u8 pad02[2];
    s32 type;               // +0x0004
    float bounds[6];        // +0x0008
    float shape[0x1460 / 4];// +0x0020
    HitEntry* hits;         // +0x1480
    s32 hitCount;           // +0x1488
    s32 hitCapacity;        // +0x148c
    s32 unk_1490;           // +0x1490
    s32 pad_1494;
    void* modelData;        // +0x1498
    bool ownsHits;          // +0x14a0
    u8 pad_14a1[0xf7];
    u8 unk_1598;            // +0x1598
    u8 pad_1599[0xf7];
    HitEntry inlineHits[12];// +0x1690
};
static_assert(sizeof(ShapeQueryCtx) == 0x1d50, "ShapeQueryCtx layout");

struct ModelHolder
{
    u8 pad0[208];
    void** entries;         // +208
    s32 count;              // +216
};

struct ModelRef
{
    u8 pad0[8];
    ModelHolder* holder;    // +8
};

struct ServerEntity
{
    u8 pad0[952];
    ModelRef* modelRef;     // +952
};

struct EntInfo
{
    ServerEntity* entity;
    u32 serial;
    u32 pad0c;
    void* prev;
    void* next;
    u8 pad20[16];
};
static_assert(sizeof(EntInfo) == 48, "EntInfo layout");

extern "C" EntInfo g_ServerEntityList_14241F1A8[];

struct EHandle
{
    u32 bits;
    FORCEINLINE ServerEntity* Get() const
    {
        if (bits == 0xffffffffu)
            return nullptr;
        const u16 entry = static_cast<u16>(bits);
        const u16 serial = static_cast<u16>(bits >> 16);
        const u64 slot = WideOps::ThroughSimd(u64(entry));
        const EntInfo* info = &g_ServerEntityList_14241F1A8[slot];
        return (info->serial == serial) ? info->entity : nullptr;
    }
};

struct QueryInput
{
    u8 pad0[296];
    s32 subData;            // +296
    u8 pad12c[11872 - 300];
    s32 hasExtra;           // +11872
    float f0;               // +11876
    float f1;               // +11880
    float f2;               // +11884
    float f3;               // +11888
    float f4;               // +11892
    float f5;               // +11896
    float f6;               // +11900
    EHandle entHandle;      // +11904
    u8 extraFlag;           // +11908
};

extern "C" void ShapeQuery_Reset_140A7DAC0(ShapeQueryCtx* ctx);
extern "C" void CombatCache_SetGeometry_140A7DE90(ShapeQueryCtx* ctx, QueryInput* input);
extern "C" void ShapeQuery_ExecServer_140F64B70(ShapeQueryCtx* ctx, s32* subData);
extern "C" void ShapeQuery_TraceExtra_140A7E210(
    ShapeQueryCtx* ctx,
    float f0, float f1, float f2,
    float f3, float f4, float f5, float f6,
    void* p8, float a9, float a10);
extern "C" void ReleaseMesh_140F59CE0(float* shape);
extern "C" void ReleaseConvex_140A7EF50(float* shape);
} // namespace CombatShapeQueryServer

using namespace CombatShapeQueryServer;

// @decomp va=0x140f65700 symbol=CombatShapeQuery_Server_140F65700 status=cleaned name=CombatShapeQuery_Server_140F65700 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 CombatShapeQuery_Server_140F65700(QueryInput* input, OutHit* __restrict outHits)
{
    ShapeQueryCtx ctx;
    ctx.hits = nullptr;
    ctx.ownsHits = false;
    ctx.unk_1598 = 0;
    ctx.type = 0;
    ShapeQuery_Reset_140A7DAC0(&ctx);
    memset(&ctx, 0, 0x14a8);
    ctx.unk_1490 = -1;
    ctx.modelData = nullptr;
    CombatCache_SetGeometry_140A7DE90(&ctx, input);

    HitEntry* oldHits = ctx.hits;
    if (oldHits != ctx.inlineHits && ctx.ownsHits)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538->vtbl->Free(g_pMemAlloc_14D40B538, oldHits);
        ctx.ownsHits = false;
    }
    ctx.hits = ctx.inlineHits;
    ctx.hitCapacity = 12;
    ctx.hitCount = 0;

    ShapeQuery_ExecServer_140F64B70(&ctx, &input->subData);

    if (input->hasExtra)
    {
        void* modelData = nullptr;
        EHandle h = input->entHandle;
        if (h.Get() && h.Get()->modelRef)
        {
            ModelHolder* holder = h.Get()->modelRef->holder;
            if (holder)
                modelData = holder->count ? holder->entries[0] : nullptr;
        }
        ctx.modelData = modelData;
        ctx.flag0 = input->extraFlag;
        ctx.flag1 = 1;
        ShapeQuery_TraceExtra_140A7E210(
            &ctx,
            input->f0, input->f1, input->f2,
            input->f3, input->f4, input->f5, input->f6,
            nullptr, 0.0f, 0.0f);
        ctx.flag1 = 0;
    }

    s32 count = ctx.hitCount;
    const HitEntry* hits = ctx.hits;
    for (s32 i = 0; i < count; ++i)
    {
        const HitEntry& src = hits[i];
        OutHit& dst = outHits[i];
        dst.pos0 = src.pos0;
        dst.pos1 = src.pos1;
        dst.pos2 = src.pos2;
        dst.norm0 = src.norm0;
        dst.norm1 = src.norm1;
        dst.norm2 = src.norm2;
        dst.frac = src.frac;
        dst.handle = src.handle;
        dst.flag = src.flag;
    }

    assert(u32(ctx.type) < 32);
    if ((1u << ctx.type) & 0x1421C00)
        ReleaseMesh_140F59CE0(ctx.shape);
    if (static_cast<u8>((1u << ctx.type) >> 23) & 1)
        ReleaseConvex_140A7EF50(ctx.shape);
    ctx.type = 0;
    ShapeQuery_Reset_140A7DAC0(&ctx);
    return static_cast<u32>(count);
}
