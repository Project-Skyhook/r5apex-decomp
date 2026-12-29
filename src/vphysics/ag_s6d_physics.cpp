// Source Engine: Physics dispatch helpers, ID registration, sort comparator,
// async color correction polling, and system object binding.
#include "tier0/platform.h"

extern "C" {
    void* Phys_Dispatch3(void* a, void* b, void* c);     // 0x140556a10
    void* Phys_DispatchOther(void* obj);                 // 0x140555970
    s32 ColorCorr_PollHandle(void* mgr, void* handle);   // 0x1405aae20
    void ColorCorr_LogWarn(const char* msg);             // 0x1408ddb70
    void* Phys_GetSystem_72b670();                       // 0x14072b670
}

extern s32 g_PhysIdTable[28];   // 0x14d410bf0
extern u8 g_ColorCorrMgr[];     // 0x141f11fd0
extern u8 g_ColorCorrSlots[];   // 0x141f11fd8

struct PhysVariantObj
{
    u16 pad00;
    u16 kind;    // +0x02
    u32 pad04;
    void** args; // +0x08
};

struct PhysSortKey
{
    u32 pad00;
    u8 valid;   // +0x04
    u8 pad05[3];
    float dist; // +0x08
};

struct ColorCorrSlot
{
    void* handle; // +0x00
    u8 pad08[6];
    u8 ready;     // +0x0e
    u8 pad0f;
};

// @decomp va=0x140556c40 symbol=Phys_DispatchVariant status=cleaned name=sub_140556c40 subsys=physics
extern "C" DECOMP_NOINLINE void* Phys_DispatchVariant(PhysVariantObj* self)
{
    if (self->kind < 3)
        return nullptr;
    if (self->kind == 3)
    {
        void** args = self->args;
        void* c = args[2];
        void* b = args[1];
        void* a = args[0];
        return Phys_Dispatch3(a, b, c);
    }
    return Phys_DispatchOther(self);
}

// @decomp va=0x140561a70 symbol=Phys_RegisterId status=cleaned name=sub_140561a70 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_RegisterId(s32 id)
{
    for (s32 i = 0; i < 28; ++i)
    {
        if (g_PhysIdTable[i] == id)
            return;
        if (g_PhysIdTable[i] == 0)
        {
            g_PhysIdTable[i] = id;
            return;
        }
    }
}

// @decomp va=0x1405be4c0 symbol=Phys_CompareSortKey status=cleaned name=sub_1405be4c0 subsys=physics
extern "C" DECOMP_NOINLINE s32 Phys_CompareSortKey(const PhysSortKey* a, const PhysSortKey* b)
{
    if (a->valid && !b->valid)
        return -1;
    if (!a->valid && b->valid)
        return 1;
    if (a->dist > b->dist)
        return -1;
    if (b->dist > a->dist)
        return 1;
    return 0;
}

// @decomp va=0x1405abfb0 symbol=ColorCorr_PollAsync status=cleaned name=sub_1405abfb0 subsys=physics
extern "C" DECOMP_NOINLINE bool ColorCorr_PollAsync(void* self, s32 idx)
{
    (void)self;
    ColorCorrSlot* slot = &((ColorCorrSlot*)g_ColorCorrSlots)[idx];
    switch (ColorCorr_PollHandle(g_ColorCorrMgr, slot->handle))
    {
    case 0:
        return false;
    case 1:
        slot->ready = 1;
        return true;
    case 2:
        ColorCorr_LogWarn("CColorCorrectionMgr::ScriptColorCorrection_PollAsync: Got AsyncResult_Error.");
        break;
    }
    return true;
}

// @decomp va=0x1405bd7e0 symbol=Phys_CreateAndBind status=cleaned name=sub_1405bd7e0 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_CreateAndBind(void* a1, void* a2, void* a3, void* name)
{
    (void)a1; (void)a2; (void)a3;
    void* sys = Phys_GetSystem_72b670();
    void* obj = ((void* (*)(void*, void*, s32, s32, void*, void*))(*(void***)sys)[0x10 / 8])(
        sys, name, 0x64, 0, nullptr, nullptr);
    if (obj)
    {
        void* sys2 = Phys_GetSystem_72b670();
        ((void (*)(void*, void*))(*(void***)sys2)[0x18 / 8])(sys2, obj);
    }
}
