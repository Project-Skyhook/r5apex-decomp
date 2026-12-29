// Source Engine: Rendering subsystem helpers (object destruction, render triple
// slot release, and device binding reset).
#include "tier0/platform.h"

extern "C" {
    __declspec(dllimport) void EnterCriticalSection(void* cs); // 0x141296960
    __declspec(dllimport) void LeaveCriticalSection(void* cs); // 0x141296968
}

// =============================================================================
// 0x1404017d0: Destructor freeing 2 owned allocations and 4 sub-objects (180 B)
// =============================================================================
struct IMemAlloc_4017d0
{
    struct Vtbl
    {
        void* pad[0x28 / 8];
        void (*Free)(IMemAlloc_4017d0*, void* p); // +0x28
    }* vtbl;
};

struct RenderObj_4017d0
{
    u8 pad0[0x08];
    u8 sub08[0x10]; // +0x08
    u8 sub18[0x10]; // +0x18
    void* ptr28;    // +0x28
    u64 pad30;
    void* ptr38;    // +0x38
    u64 pad40;
    u8 sub48[0x10]; // +0x48
    u8 sub58[0x10]; // +0x58
};

extern IMemAlloc_4017d0* g_pMemAlloc_4017d0; // 0x14d40b538
extern "C" {
    IMemAlloc_4017d0* CreateGlobalMemAlloc_4017d0(); // 0x140462930
    void RenderObj_InitDtor_115f654(void* self);     // 0x14115f654
    void RenderSub_Dtor_402db0(void* sub);           // 0x140402db0
    void RenderObj_EndDtor_1159648(void* self);      // 0x141159648
}

struct RenderMemVec_4017d0
{
    void* mem;
    u64 pad;

    void Clear()
    {
        void* p = mem;
        if (p)
        {
            if (!g_pMemAlloc_4017d0)
                g_pMemAlloc_4017d0 = CreateGlobalMemAlloc_4017d0();
            g_pMemAlloc_4017d0->vtbl->Free(g_pMemAlloc_4017d0, p);
        }
        mem = nullptr;
    }
};

// Releases owned render buffers and destroys nested sub-objects.
// @decomp va=0x1404017d0 symbol=RenderObj_Destroy_4017d0 status=cleaned name=sub_1404017d0 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderObj_Destroy_4017d0(RenderObj_4017d0* self)
{
    RenderObj_InitDtor_115f654(self);
    RenderSub_Dtor_402db0(self->sub58);
    RenderSub_Dtor_402db0(self->sub48);
    ((RenderMemVec_4017d0*)&self->ptr38)->Clear();
    ((RenderMemVec_4017d0*)&self->ptr28)->Clear();
    RenderSub_Dtor_402db0(self->sub18);
    RenderSub_Dtor_402db0(self->sub08);
    RenderObj_EndDtor_1159648(self);
}

// =============================================================================
// 0x1403f07d0: Release render resource triple and free fixed-array slot (119 B)
// =============================================================================
struct IRelObj_3f07d0
{
    struct Vtbl
    {
        void* pad[0x10 / 8];
        void (*Release)(IRelObj_3f07d0*); // +0x10
    }* vtbl;
};

struct RenderTriple_3f07d0
{
    IRelObj_3f07d0* a; // +0x00
    IRelObj_3f07d0* b; // +0x08
    IRelObj_3f07d0* c; // +0x10
    u64 pad18;
};
static_assert(sizeof(RenderTriple_3f07d0) == 0x20, "RenderTriple_3f07d0");

extern RenderTriple_3f07d0 g_renderTriples_3f07d0[]; // 0x167198980
extern u8 g_renderTripleCS_3f07d0[];                 // 0x167198960
extern u8 g_renderTripleArr_3f07d0[];                // 0x167198940
extern "C" void RFixedArray_FreeSlot(void* arr, s32 handle); // 0x140436450

// Releases the three interfaces in a render slot entry and returns the slot to the pool under lock.
// @decomp va=0x1403f07d0 symbol=RenderTriple_Release status=cleaned name=sub_1403f07d0 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderTriple_Release(s32 handle)
{
    RenderTriple_3f07d0* entry = &g_renderTriples_3f07d0[handle & 0x7ff];
    entry->a->vtbl->Release(entry->a);
    entry->b->vtbl->Release(entry->b);
    if (entry->c)
        entry->c->vtbl->Release(entry->c);
    EnterCriticalSection(g_renderTripleCS_3f07d0);
    RFixedArray_FreeSlot(g_renderTripleArr_3f07d0, handle);
    LeaveCriticalSection(g_renderTripleCS_3f07d0);
}

// =============================================================================
// 0x140410560: Reset render device bindings and state (150 B)
// =============================================================================
struct IRenderDev_410560
{
    struct Vtbl
    {
        void* pad0[0x68 / 8];
        void (*SetMode)(IRenderDev_410560*, s32 a, s32 b);                                  // +0x68
        void* pad1[(0x88 - 0x70) / 8];
        void (*SetDepth)(IRenderDev_410560*, s32 v);                                        // +0x88
        void (*SetTargets)(IRenderDev_410560*, s32 a, s32 b, s32 c, void* d, void* e);      // +0x90
        void (*SetShader)(IRenderDev_410560*, s32 a, s32 b, s32 c);                         // +0x98
        void* pad2[(0xc0 - 0xa0) / 8];
        void (*SetPass)(IRenderDev_410560*, s32 pass);                                      // +0xc0
    }* vtbl;
};

extern s32 g_activePass_410560;                // 0x14d3fc83c
extern IRenderDev_410560* g_pRenderDev_410560; // 0x14d3f7f10
extern "C" void RenderDev_Flush_40d520();      // 0x14040d520

// Switches to render pass 4 if needed, flushes state, and clears active device bindings.
// @decomp va=0x140410560 symbol=RenderDev_ClearBindings status=cleaned name=sub_140410560 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderDev_ClearBindings()
{
    if (g_activePass_410560 != 4)
    {
        g_activePass_410560 = 4;
        g_pRenderDev_410560->vtbl->SetPass(g_pRenderDev_410560, 4);
    }
    RenderDev_Flush_40d520();
    g_pRenderDev_410560->vtbl->SetShader(g_pRenderDev_410560, 0, 0, 0);
    g_pRenderDev_410560->vtbl->SetTargets(g_pRenderDev_410560, 0, 0, 0, nullptr, nullptr);
    g_pRenderDev_410560->vtbl->SetDepth(g_pRenderDev_410560, 0);
    g_pRenderDev_410560->vtbl->SetMode(g_pRenderDev_410560, 3, 0);
}
