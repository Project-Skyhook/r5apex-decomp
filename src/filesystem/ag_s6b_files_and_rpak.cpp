// Source Engine: Material system flush command enqueueing and color correction
// texture restoration.
#include "tier0/platform.h"

// =============================================================================
// 0x1403bc990: CMaterialSystem::vfunc_10 (122 B)
// =============================================================================
struct CmdBuf_3bc990
{
    u8 pad0[0x08];
    u8* base;   // +0x08
    u32 offset; // +0x10
};

struct RenderQueueApi_3bc990
{
    u8 pad0[0x18];
    CmdBuf_3bc990* (*Alloc)(void* execFn, s32 sz, s32 align); // +0x18
    u64 pad20;
    void (*Commit)(s32 sz);                                   // +0x28
};

extern RenderQueueApi_3bc990 g_renderQueue_3bc990; // 0x14c1df300 (Alloc @ +0x18, Commit @ +0x28)
extern "C" {
    void QCmd_Exec_26aa50();          // 0x14026aa50
    void QCmd_HandlerA_3e15f0();      // 0x1403e15f0
    void QCmd_HandlerB_3e9720();      // 0x1403e9720
    void RenderQueue_Flush_3df090();  // 0x1403df090
}

// Enqueues and flushes two sequential material system flush commands.
// @decomp va=0x1403bc990 symbol=CMaterialSystem_vfunc_10 status=cleaned name=CMaterialSystem::vfunc_10 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_vfunc_10()
{
    CmdBuf_3bc990* buf1 = g_renderQueue_3bc990.Alloc((void*)QCmd_Exec_26aa50, 8, 7);
    *(void**)(buf1->base + buf1->offset) = (void*)QCmd_HandlerA_3e15f0;
    g_renderQueue_3bc990.Commit(8);
    RenderQueue_Flush_3df090();

    CmdBuf_3bc990* buf2 = g_renderQueue_3bc990.Alloc((void*)QCmd_Exec_26aa50, 8, 7);
    *(void**)(buf2->base + buf2->offset) = (void*)QCmd_HandlerB_3e9720;
    g_renderQueue_3bc990.Commit(8);
    RenderQueue_Flush_3df090();
}

// =============================================================================
// 0x1403aa160: CColorCorrectionSystem::RestoreTextures (106 B)
// =============================================================================
struct ICCTex_3aa160
{
    struct Vtbl
    {
        void* pad0[0x88 / 8];
        void (*Upload)(ICCTex_3aa160*, s32 a, s32 b, s32 c); // +0x88
        void* pad1[(0x130 - 0x90) / 8];
        void (*Release)(ICCTex_3aa160*);                     // +0x130
    }* vtbl;
};

struct CCEntry_3aa160
{
    u64 pad0;
    ICCTex_3aa160* tex; // +0x08
};

struct CColorCorrectionSystem_3aa160
{
    u8 pad0[0x08];
    CCEntry_3aa160** entries; // +0x08
    u8 pad10[0x10];
    s32 count;                // +0x20
};

// Re-initializes and re-uploads every active color correction lookup texture.
// @decomp va=0x1403aa160 symbol=CColorCorrectionSystem_RestoreTextures status=cleaned name=CColorCorrectionSystem::RestoreTextures subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_RestoreTextures(CColorCorrectionSystem_3aa160* self)
{
    for (s32 i = 0; i < self->count; ++i)
    {
        CCEntry_3aa160* e = self->entries[i];
        e->tex->vtbl->Release(e->tex);
        e->tex->vtbl->Upload(e->tex, 0, 0, 0);
    }
}
