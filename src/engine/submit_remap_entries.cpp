#include "tier0/platform.h"
#include <intrin.h>
#include <malloc.h>
#include <string.h>

namespace
{
struct RemapEntry
{
    u8 pad00[0x34];
    s32 active;        // +0x34
    u8 pad38[0x70 - 0x38];
};

struct RemapItem
{
    u8 pad00[0x48];
    u16 dst;           // +0x48
    u16 src;           // +0x4a
    u8 pad4c[0x58 - 0x4c];
};

struct RemapData
{
    u8 pad00[0x140];
    RemapEntry* entries; // +0x140
    s32 endIdx;          // +0x148
    s32 startIdx;        // +0x14c
    u8 pad150[0x10];
    RemapItem* items;    // +0x160
    s32 itemCount;       // +0x168
};

struct RemapSinkVtbl
{
    void* pad00[0x340 / 8];
    void (__fastcall* Apply)(void* self, RemapEntry* entries, s32* remap, s32 count); // +0x340
};
struct RemapSink { RemapSinkVtbl* vtbl; };

struct BatchDrawVtbl
{
    void* pad00;
    void (__fastcall* Submit)(void* self); // +0x08
    void* pad10[(0xf8 - 0x10) / 8];
    void (__fastcall* AddEntries)(void* self, RemapEntry* entries, s32 count); // +0xf8
};
struct BatchDraw { BatchDrawVtbl* vtbl; };

struct DrawCtxVtbl
{
    void* pad00[0x3f0 / 8];
    BatchDraw* (__fastcall* Begin)(void* self); // +0x3f0
};
struct DrawCtx { DrawCtxVtbl* vtbl; };

extern "C" RemapData* g_RenderData_141740D58;
extern "C" RemapSink* g_ClientDLL_14B37C3C0;
extern "C" DrawCtx* g_DrawContext_14D40B378;
}

// Remap sources refer to the active range of world entries.
// @decomp va=0x1402430f0 symbol=Engine_SubmitRemapEntries status=cleaned name=Engine_SubmitRemapEntries subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_SubmitRemapEntries()
{
    RemapData* data = g_RenderData_141740D58;
    size_t start = data->startIdx;
    size_t end = data->endIdx;
    union { size_t baseStart; u64 indexBits; };
    baseStart = start;
    while (end > baseStart && data->entries[end - 1].active == 0)
        --end;

    size_t count = end - baseStart;
    s32* remap = (s32*)_alloca(count * sizeof(s32));
    memset(remap, 0, count * sizeof(s32));

    s64 itemCount = g_RenderData_141740D58->itemCount;
    RemapItem* items = g_RenderData_141740D58->items;
    for (s64 i = 0; i < itemCount; ++i)
        remap[items[i].src - (s32)start] = items[i].dst;

    g_ClientDLL_14B37C3C0->vtbl->Apply(g_ClientDLL_14B37C3C0, &g_RenderData_141740D58->entries[baseStart], remap, (s32)(end - start));
    u64 bdBits;
    _addcarry_u64(0, reinterpret_cast<u64>(g_DrawContext_14D40B378->vtbl->Begin(g_DrawContext_14D40B378)), 0, &bdBits);
    BatchDraw* bd = reinterpret_cast<BatchDraw*>(bdBits);
    bd->vtbl->AddEntries(bd, &g_RenderData_141740D58->entries[baseStart], (s32)(end - start));
    bd->vtbl->Submit(bd);
}
