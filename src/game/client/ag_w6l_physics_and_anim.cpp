// Client entity physics creation, bone transforms, animation layers, and panel scroll think.
#include "tier0/platform.h"
#include <math.h>
#include <string.h>

namespace AgW6lPhysicsAndAnim
{

struct Matrix3x4 { f32 m[3][4]; };
struct Vec3 { f32 x, y, z; };

struct ModelInfo
{
    struct
    {
        u8 p[0x08];
        void* (*GetModel)(void*, s32);
        u8 p2[0x28 - 0x10];
        u16* (*GetCollisionModel)(void*, s32);
        void* p30;
        void* (*GetShape)(void*, s32);
        u8 p3[0x60 - 0x40];
        s32 (*Classify)(void*, void*);
        u8 p4[0xf0 - 0x68];
        u32 (*GetPhysicsFlags)(void*, s32);
    }* vtbl;
};

struct SurfProps
{
    struct { u8 p[0x18]; s32 (*Lookup)(void*, const char*); }* vtbl;
};

struct PhysObj
{
    struct
    {
        u8 p[0x100];
        u32 (*GetFlags)(void*);
        void (*SetFlags)(void*, u32);
    }* vtbl;
};

struct PhysParams
{
    u8 pad[0x400];
    char surface[0x20c];
    s32 index;
    u8 pad2[8];
    u8 properties[0x40];
};

struct RenderableVtbl
{
    u8 p00[0x10];
    Vec3* (*GetOrigin)(void*);
    u8 p18[0x40];
    void* (*GetStudioHdr)(void*);
    u8 p60[0x20];
    void (*SetupBones)(void*, s32, s32, s32, f32);
};
struct Renderable { RenderableVtbl* vtbl; };

struct StudioHdr
{
    u8 p00[0x48];
    u32 boneFlags[1];
};

struct BoneEnt
{
    u8 p00[0x10];
    Renderable renderable;
    u8 p18[0xee0 - 0x18];
    Matrix3x4* boneCache;
    u8 pEE8[0x10e0 - 0xee8];
    StudioHdr* hdr;
};

struct ScopedCountGuard
{
    u8* state;
    u32 saved;
    ~ScopedCountGuard()
    {
        if (state)
            *reinterpret_cast<u32*>(state + 0x12c) = saved;
    }
};

struct ScrollBar
{
    struct { u8 p[0x778]; void (*SetVal)(void*, s32); s32 (*GetVal)(void*); }* vtbl;
};

struct ListPanel
{
    u8 p[0x300];
    ScrollBar* scrollBar;
    u8 p2[0x334 - 0x308];
    f32 scrollDir;
    f32 maxScrollVel;
    f32 scrollAccum;
    u8 p3[0x348 - 0x340];
    double lastTime;
};

struct InputSys
{
    struct { u8 p[0x50]; void (*GetCursorPos)(void*, s32&, s32&); }* vtbl;
};

struct TimeSys
{
    struct { u8 p[0x28]; double (*GetTime)(void*); }* vtbl;
};

struct UIObjC
{
    struct
    {
        void* (*Handle)(void*);
        u8 p[0x238];
        void (*Fn240)(void*, s32, bool);
        u8 p2[0x530];
        void (*Fn778)(void*, void*, s32, s32, void*);
    }* vtbl;
};

struct UIMgrC
{
    struct { u8 p[0x380]; void (*Fn380)(void*, void*, bool); }* vtbl;
};

extern "C"
{
    extern ModelInfo* g_pModelInfo_14d413e20;
    extern SurfProps* g_pSurfProps_14171f278;
    bool LoadPhysParams_140852B80(PhysParams*, void*, u16*);
    PhysObj* CreatePhysObj_140A89B30(void*, s32, s32, const void*, const void*, void*);

    void LockBone_1407CA870(BoneEnt*);

    u64 CollectMods_140A25FB0(u8*, s32*);
    void* MemMove_14119E100(void*, const void*, size_t);
    bool CheckLayer_14091E1F0(u8*, s32, s32);
    void ResetLayer_1408700B0(u8*, s32);
    void StartLayer_14086FF40(u8*, s32, s32, f32, f32, f32, u8);
    extern f32 g_DefDur_1415bc4b8;

    void PanelOnThink_1404C6A70(ListPanel*);
    extern InputSys* g_pInput_14d40b3b8;
    extern TimeSys* g_pTime_14d40b370;
    extern u8 g_bSkipThink_14d410873;
    bool IsWithin_1404C7F00(ListPanel*, s32, s32);

    void CallC9710_1404C9710(UIObjC*);
    extern UIMgrC* g_pUIMgrC_14d40b3b0;

    extern s32 g_CsomState_1655b9644;
    extern s32 g_CsomEnt_1655b9660;
    void CsomAdd_14095B480(char*);
    void CsomFlush_140956660(s32);
}

} // namespace AgW6lPhysicsAndAnim

using namespace AgW6lPhysicsAndAnim;

extern "C" {

// @decomp va=0x140852ec0 symbol=CreateModelPhysicsObject_140852EC0 status=cleaned name=sub_140852ec0 subsys=client_entities
DECOMP_NOINLINE PhysObj* CreateModelPhysicsObject_140852EC0(void* entity, s32 modelIndex, const void* origin, const void* angles, PhysParams* params)
{
    u16* model = g_pModelInfo_14d413e20->vtbl->GetCollisionModel(g_pModelInfo_14d413e20, modelIndex);
    if (!model || !(*model & 0x7fffu))
        return nullptr;
    void* shape = g_pModelInfo_14d413e20->vtbl->GetShape(g_pModelInfo_14d413e20, modelIndex);
    if (!shape)
        return nullptr;
    PhysParams fallback;
    if (!params)
    {
        params = &fallback;
        if (!LoadPhysParams_140852B80(params, entity, model))
            return nullptr;
    }
    s32 surface = -1;
    if (params->surface[0])
        surface = g_pSurfProps_14171f278->vtbl->Lookup(g_pSurfProps_14171f278, params->surface);
    PhysObj* obj = CreatePhysObj_140A89B30(shape, params->index, surface, origin, angles, params->properties);
    if (obj)
    {
        auto* vt = g_pModelInfo_14d413e20->vtbl;
        void* mainModel = vt->GetModel(g_pModelInfo_14d413e20, modelIndex);
        if (vt->Classify(g_pModelInfo_14d413e20, mainModel) == 1)
        {
            u32 flags = g_pModelInfo_14d413e20->vtbl->GetPhysicsFlags(g_pModelInfo_14d413e20, modelIndex);
            if (static_cast<u8>(flags) & 0x30u)
                flags |= 1u;
            if (flags != obj->vtbl->GetFlags(obj) && flags)
                obj->vtbl->SetFlags(obj, flags);
        }
    }
    return obj;
}

// @decomp va=0x1405ec3e0 symbol=GetBoneWorldTransform_1405EC3E0 status=cleaned name=sub_1405ec3e0 subsys=client_entities
DECOMP_NOINLINE void GetBoneWorldTransform_1405EC3E0(BoneEnt* self, s32 bone, Matrix3x4* out)
{
    if (!self->hdr && self->renderable.vtbl->GetStudioHdr(&self->renderable))
        LockBone_1407CA870(self);
    u32 flags = self->hdr->boneFlags[bone];
    s32 mask = (flags & 0x200u) ? 0x200 : ((flags & 0x100u) ? 0x100 : 0x80000);
    self->renderable.vtbl->SetupBones(&self->renderable, 0, -1, mask, 0.0f);
    *out = self->boneCache[bone];
    Vec3 o = *self->renderable.vtbl->GetOrigin(&self->renderable);
    reinterpret_cast<volatile Matrix3x4*>(out)->m[0][3] += o.x;
    reinterpret_cast<volatile Matrix3x4*>(out)->m[1][3] += o.y;
    reinterpret_cast<volatile Matrix3x4*>(out)->m[2][3] += o.z;
}

// @decomp va=0x14086fd30 symbol=StartWeaponAnimLayer_14086FD30 status=cleaned name=sub_14086fd30 subsys=client_entities
DECOMP_NOINLINE void StartWeaponAnimLayer_14086FD30(u8* self, u8* pWep, s32 nAct, f32 flA, f32 flB, u8 bFlag)
{
    u8* pState = *reinterpret_cast<u8**>(self + 0x3068);
    if (!pState)
        return;
    s32 arrMods[3];
    *reinterpret_cast<u64*>(&arrMods[0]) = 0xffffffffffffffffull;
    arrMods[2] = -1;
    u64 nNumMods = CollectMods_140A25FB0(pWep, arrMods);
    u32 nSavedCount = *reinterpret_cast<u32*>(pState + 0x12c);
    ScopedCountGuard guard{pState, nSavedCount};
    MemMove_14119E100(pState + 0xe2 + static_cast<u64>(nSavedCount) * 2, arrMods, nNumMods * 2);
    *reinterpret_cast<u32*>(pState + 0x12c) += static_cast<u32>(nNumMods);
    s32 nSlot = *reinterpret_cast<s32*>(pWep + 0x29c0);
    if (!(CheckLayer_14091E1F0(pState, nSlot + 1, nAct) && 0.0f >= *reinterpret_cast<f32*>(self + static_cast<s64>(nSlot) * 4 + 0x259c)))
    {
        ResetLayer_1408700B0(self, nSlot + 1);
        StartLayer_14086FF40(self, nSlot + 1, nAct, flA, flB, g_DefDur_1415bc4b8, bFlag);
    }
}

#pragma float_control(precise, on, push)
// @decomp va=0x1409308d0 symbol=ListPanel_OnThinkScroll_1409308D0 status=cleaned name=sub_1409308d0 subsys=client_entities
DECOMP_NOINLINE void ListPanel_OnThinkScroll_1409308D0(ListPanel* self)
{
    PanelOnThink_1404C6A70(self);
    s32 x, y;
    g_pInput_14d40b3b8->vtbl->GetCursorPos(g_pInput_14d40b3b8, x, y);
    if (!IsWithin_1404C7F00(self, x, y) || g_bSkipThink_14d410873)
    {
        self->scrollAccum = 0.0f;
        self->scrollDir = 0.0f;
        return;
    }
    double curTime = g_pTime_14d40b370->vtbl->GetTime(g_pTime_14d40b370);
    f32 vel = self->maxScrollVel * self->scrollDir;
    f32 dt = static_cast<f32>(static_cast<double>(static_cast<f32>(curTime)) - self->lastTime);
    self->scrollAccum += dt * vel;
    if (static_cast<f32>(fabs(static_cast<double>(self->scrollAccum))) > 1.0f)
    {
        s32 cur = self->scrollBar->vtbl->GetVal(self->scrollBar);
        self->scrollBar->vtbl->SetVal(self->scrollBar, static_cast<s32>(static_cast<f32>(cur) + self->scrollAccum));
        self->scrollAccum = 0.0f;
    }
    self->lastTime = curTime;
}
#pragma float_control(pop)

// @decomp va=0x140927b60 symbol=Panel_ResetAndNotify_140927B60 status=cleaned name=sub_140927b60 subsys=client_entities
DECOMP_NOINLINE void Panel_ResetAndNotify_140927B60(UIObjC* self)
{
    self->vtbl->Fn778(self, reinterpret_cast<u8*>(self) + 0x3ce, 0, 0, nullptr);
    self->vtbl->Fn240(self, 0, true);
    CallC9710_1404C9710(self);
    UIMgrC* mgr = g_pUIMgrC_14d40b3b0;
    mgr->vtbl->Fn380(mgr, self->vtbl->Handle(self), true);
}

// @decomp va=0x14063d500 symbol=RecvProxy_EntityString_14063D500 status=cleaned name=sub_14063d500 subsys=client_entities
DECOMP_NOINLINE void RecvProxy_EntityString_14063D500(const char* const* src, char* dst)
{
    const char* s = src[4];
    g_CsomState_1655b9644 = 3;
    g_CsomEnt_1655b9660 = *reinterpret_cast<s32*>(dst + 0x38);
    CsomAdd_14095B480(dst + 0xb03);
    CsomFlush_140956660(2);
    strcpy(dst + 0xb03, s);
}

} // extern "C"
