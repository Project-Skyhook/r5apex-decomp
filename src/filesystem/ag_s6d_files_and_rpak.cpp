// Source Engine: File active pointer check, IME edit session release,
// color correction weight reset, material system init, and IME store update.
#include "tier0/platform.h"

extern "C" {
    void* Mem_FreeSized(void* ptr, u64 size);                      // 0x14117fcf0
    bool CMaterialSystem_ConnectInternal(void* self, void* cb);    // 0x1403bb880
    s32 CMaterialSystem_InitInternal(void* self);                  // 0x1403bbfd0
    void Ime_UpdateFromStore(void* self, void* store);             // 0x14039de50
}

extern u8* g_SysFlagObj_39e230;       // 0x141878d68
extern void* g_SysPtr_39e230;         // 0x14c199eb0
extern s32 g_MatSysInitMode;          // 0x14171a9b4
extern void* g_MatSysFactoryCb;       // 0x167174580
extern void* g_MatSysFactoryCtx;      // 0x167174578
extern void* MatSys_CreateInterface;  // 0x1403bbe00
extern u8 g_MatSysConnectCb;          // 0x1403bca30

struct ImeEditSessionObj
{
    u8 pad00[0x14];
    s32 refCount; // +0x14
};

struct ColorCorrectionEntry
{
    u8 pad00[0x1c];
    float weight; // +0x1c
    u8 disabled;  // +0x20
};

struct ColorCorrectionSys
{
    u64 pad00;
    ColorCorrectionEntry** entries; // +0x08
    u8 pad10[0x10];
    s32 count;                      // +0x20
};

// @decomp va=0x14039e230 symbol=File_GetPtrIfActive status=cleaned name=sub_14039e230 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* File_GetPtrIfActive()
{
    u8* obj = g_SysFlagObj_39e230;
    void* p = g_SysPtr_39e230;
    return (*(s32*)(obj + 0x6c) == 0) ? nullptr : p;
}

// @decomp va=0x14039bd20 symbol=ImeEditSession_Release status=cleaned name=ImeEditSession::Release subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 ImeEditSession_Release(ImeEditSessionObj* self)
{
    s32 rc = --self->refCount;
    if (rc <= 0)
        Mem_FreeSized(self, 0x18);
    return --self->refCount;
}

// @decomp va=0x1403aa000 symbol=CColorCorrectionSystem_ResetLookupWeights status=cleaned name=CColorCorrectionSystem::ResetLookupWeights subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CColorCorrectionSystem_ResetLookupWeights(ColorCorrectionSys* self)
{
    for (s32 i = 0; i < self->count; ++i)
    {
        ColorCorrectionEntry* e = self->entries[i];
        if (e->disabled)
            e->weight = 0.0f;
        else
            e->weight = 1.0f;
    }
}

// @decomp va=0x1403bca70 symbol=CMaterialSystem_Init status=cleaned name=CMaterialSystem::vfunc_8 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialSystem_Init(u8* self, s32 mode, void* adapter, void* ctx, void* cb)
{
    g_MatSysInitMode = mode;
    g_MatSysFactoryCb = cb;
    g_MatSysFactoryCtx = ctx;
    if (!CMaterialSystem_ConnectInternal(self, &g_MatSysConnectCb))
        return nullptr;
    if (CMaterialSystem_InitInternal(self) != 1)
        return nullptr;
    *(void**)(self + 0x918) = adapter;
    return &MatSys_CreateInterface;
}

// @decomp va=0x14039dbb0 symbol=Ime_OnUpdateStore status=cleaned name=sub_14039dbb0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Ime_OnUpdateStore(u8* self, void* store)
{
    s32 dummy;
    if (((s32 (*)(void*, s32*))(*(void***)store)[0x48 / 8])(store, &dummy) < 0)
    {
        u8* buf = self + 0x2c8 + (u64)self[0x17e9] * 0x8b8;
        *(u64*)(buf + 0x00) = 0;
        *(u64*)(buf + 0x10) = 0;
        *(u64*)(buf + 0x08) = 0;
        return;
    }
    Ime_UpdateFromStore(self, store);
    u8 idx = self[0x17ec];
    if (idx < 0x20)
    {
        *(u32*)(self + 0x173c + (u64)idx * 4) = 0xd1;
        self[0x17ec]++;
    }
}
