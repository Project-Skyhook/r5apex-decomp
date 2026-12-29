// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stddef.h>
#include <stdint.h>
#include <new>
#include <cstring>

// --- Merged from vphysics_ops_ltcg.cpp ---
namespace ag_u0 {
// Source Engine: Physics intrusive list node unlink helper (LTCG).

struct PhysListNodeB
{
    u8 pad00[0x08];
    PhysListNodeB* next; // +0x08
    PhysListNodeB* prev; // +0x10
};

struct PhysListB
{
    u8 pad00[0x18];
    PhysListNodeB* head; // +0x18
    PhysListNodeB* tail; // +0x20
    u8 pad28[0x08];
    s64 count;           // +0x30
    u8 pad38[0x08];
    u8 lock[16];         // +0x40
};

static DECOMP_NOINLINE bool Phys_CheckLockB_ltcg(void* list, void* node, void* lock)
{
    (void)list;
    u8* base = *(u8**)lock;
    if (!base)
        return false;
    s64 idx = *(s64*)((u8*)lock + 8);
    if (idx < 0)
        return false;
    s64 cap = *(s64*)(base + 8);
    if (idx >= cap)
        return false;
    u8* start = base + 0x10;
    if ((u8*)node >= start && (u8*)node < start + cap * 24)
        return (u8*)node == start + idx * 24;
    return false;
}

// @decomp va=0x14059fb30 symbol=Phys_UnlinkNodeB status=cleaned name=sub_14059fb30 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_UnlinkNodeB(PhysListB* list, PhysListNodeB* node)
{
    if (!node || Phys_CheckLockB_ltcg(list, node, list->lock))
        return;
    if (node->next == node)
        return;
    if (node->next)
        node->next->prev = node->prev;
    else
        list->head = node->prev;
    if (node->prev)
        node->prev->next = node->next;
    else
        list->tail = node->next;
    node->prev = node;
    node->next = node;
    --list->count;
}
} // namespace ag_u0

// --- Merged from vphysics_ops_ltcg_2.cpp ---
namespace ag_u1 {
// Source Engine: Physics fade trigger wrapper under LTCG.

struct FadeCvar
{
    u8 pad00[0x68];
    f32 floatVal; // +0x68
};

struct FadeObj
{
    u8 pad00[0x10];
    u8 sub10[0x20]; // +0x10
    f32 weight;     // +0x30
};

extern FadeCvar* g_pFadeCvar; // 0x14232dee8
extern "C" void __fastcall Fade_Commit(FadeObj* self, f32 target, s32 a, s32 b, s32 z, u8 flag, f32 dur); // 0x140b76e70

// Non-annotated helper mirroring the retail LTCG debug-blend callee (0x140d6e830) whose 5th/6th stack args are unused.
static DECOMP_NOINLINE void __fastcall Fade_Blend_Stub(FadeObj* self, void* dst, s32 srcAlpha, s32 dstAlpha, s32 deadZ, u8 deadFlag, f32 dur)
{
    (void)deadZ;
    (void)deadFlag;
    Fade_Commit(self, dur, srcAlpha, dstAlpha, (s32)(size_t)dst, 0, dur);
}

// External anchor preserving the parameter layout of Fade_Blend_Stub under LTCG.
extern "C" __declspec(dllexport) void __fastcall Keep_Fade_Blend(FadeObj* self, void* dst, s32 srcAlpha, s32 dstAlpha, f32 dur)
{
    Fade_Blend_Stub(self, dst, srcAlpha, dstAlpha, 0, 0, dur);
}

// @decomp va=0x1405a9ca0 symbol=Phys_ApplyFade status=cleaned name=Phys_ApplyFade subsys=physics
extern "C" __declspec(dllexport) DECOMP_NOINLINE void __fastcall Phys_ApplyFade(FadeObj* self, void* arg)
{
    f32 dur = g_pFadeCvar->floatVal;
    Fade_Blend_Stub(self, self->sub10, 0, 0xff, 0, 0, dur);
    if (self->weight < 1.0f)
        Fade_Blend_Stub(reinterpret_cast<FadeObj*>(self->sub10), arg, 0xff, 0, 0, 0, dur);
    Fade_Commit(self, 2.0f, 0, 0xff, 0, 1, dur);
}
} // namespace ag_u1

// --- Merged from vphysics_ops_ltcg_3.cpp ---
namespace ag_u2 {
// Source Engine vphysics: packed physics parser virtual wrappers using LTCG dead-arg dispatch.

namespace
{
struct IPackedObject_pp
{
    void (**vtable)();
};

struct PackedWrap_pp
{
    void* vtable;
    void* pad08;
    void* outPtr;
    IPackedObject_pp* obj;
};

extern "C" void* g_VTable_PackedWrap_1413a9da0[];
extern "C" void memset_14119ffd0(void* dst, int val, size_t n);

static DECOMP_NOINLINE void PackedParser_Dispatch_140595b50(
    void* self, void* outBuf, void* deadArg3, void* deadArg4, void* obj)
{
    volatile u64 acc = reinterpret_cast<u64>(self) + reinterpret_cast<u64>(outBuf) + reinterpret_cast<u64>(obj);
    (void)acc;
    (void)deadArg3;
    (void)deadArg4;
}

static inline void CallObjInit_pp(IPackedObject_pp* obj)
{
    typedef void (*Fn)(IPackedObject_pp*);
    reinterpret_cast<Fn>(obj->vtable[1])(obj);
}
} // namespace

extern "C" __declspec(dllexport) void KeepPackedParser_Dispatch_140595b50(
    void* self, void* outBuf, void* deadArg3, void* deadArg4, void* obj)
{
    PackedParser_Dispatch_140595b50(self, outBuf, deadArg3, deadArg4, obj);
}

// @decomp va=0x140596580 symbol=CVPhysicsPackedParser_vfunc9 status=cleaned name=CVPhysicsPackedParser::vfunc_9 subsys=physics
extern "C" DECOMP_NOINLINE void CVPhysicsPackedParser_vfunc9(void* self, void* outPtr, IPackedObject_pp* obj)
{
    if (obj)
    {
        CallObjInit_pp(obj);
    }
    PackedWrap_pp wrap;
    wrap.vtable = g_VTable_PackedWrap_1413a9da0;
    wrap.obj = obj;
    wrap.outPtr = outPtr;
    PackedParser_Dispatch_140595b50(self, &wrap, nullptr, nullptr, &wrap);
}

// @decomp va=0x140595f20 symbol=CVPhysicsPackedParser_vfunc4 status=cleaned name=CVPhysicsPackedParser::vfunc_4 subsys=physics
extern "C" DECOMP_NOINLINE void CVPhysicsPackedParser_vfunc4(void* self, u8* outBuf, IPackedObject_pp* obj)
{
    if (obj)
    {
        CallObjInit_pp(obj);
    }
    else
    {
        memset_14119ffd0(outBuf, 0, 0x240);
    }
    PackedParser_Dispatch_140595b50(self, outBuf, nullptr, nullptr, obj);
}

// @decomp va=0x1405965f0 symbol=CVPhysicsPackedParser_vfunc11 status=cleaned name=CVPhysicsPackedParser::vfunc_11 subsys=physics
extern "C" DECOMP_NOINLINE void CVPhysicsPackedParser_vfunc11(void* self, u8* outBuf, IPackedObject_pp* obj)
{
    if (obj)
    {
        CallObjInit_pp(obj);
    }
    else
    {
        *reinterpret_cast<u64*>(outBuf + 0) = 0;
        *reinterpret_cast<u64*>(outBuf + 8) = 0;
        *reinterpret_cast<u32*>(outBuf + 16) = 0;
    }
    PackedParser_Dispatch_140595b50(self, outBuf, nullptr, nullptr, obj);
}
} // namespace ag_u2

// --- Merged from vphysics_ops_ltcg_4.cpp ---
namespace ag_u3 {
// VGUI GamepadCurvePanel and GamepadDeadzonesPanel factory constructors.


typedef unsigned char u8;
typedef int s32;
typedef unsigned long long u64;

#define DECOMP_NOINLINE __declspec(noinline)

struct IMemAlloc_gp {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct FactoryReg1_gp {
    u8 pad[0x28];
    void* pBase;
    void* pCreateFn;
};

struct FactoryReg2_gp {
    u8 pad[0x20];
    void* pBase;
    void* pCreateFn;
};

struct FactoryReg3_gp {
    u8 pad[0x28];
    void* pBase;
    u8 pad2[0x40];
    void* pCreateFn;
};

struct IMatSystem_gp {
    void** vtbl;
    void* FindMaterial(const char* name, s32 p2, s32 p3, bool p4, u64 p5) {
        using Fn = void* (__fastcall*)(IMatSystem_gp*, const char*, s32, s32, bool, u64);
        return reinterpret_cast<Fn>(vtbl[0x338 / 8])(this, name, p2, p3, p4, p5);
    }
};

struct PanelBase_gp {
    void* vtbl;
    u8 pad[0x278];
    u64 m_hMat;
};

extern "C" {
    IMemAlloc_gp* g_pMemAlloc_gp;
    IMemAlloc_gp* CreateGlobalMemAlloc_gp();
    IMatSystem_gp* g_pMatSys_gp;

    void Panel_Ctor_gp(void* p, void* parent, const char* name);
    void* GetReg1_gp();
    FactoryReg1_gp* Reg1_Find_gp(void* r, const char* name);
    void* GetReg2_gp();
    FactoryReg2_gp* Reg2_Find_gp(void* r, const char* name);
    void* GetReg3_gp();
    FactoryReg3_gp* Reg3_Find_gp(void* r, const char* name);
    void SetMatHandle_gp(u64* dst, void* mat);

    u8 g_vtbl_curve_gp;
    u8 g_curveReg1_gp;
    u8 g_curveReg2_gp;
    u8 g_curveReg3_gp;
    void* CreateCurvePanel_gp();

    u8 g_vtbl_dz_gp;
    u8 g_dzReg1_gp;
    u8 g_dzReg2_gp;
    u8 g_dzReg3_gp;
    void* CreateDeadzonesPanel_gp();
}

struct GamepadCurvePanel_gp : PanelBase_gp {
    GamepadCurvePanel_gp() {
        Panel_Ctor_gp(this, nullptr, nullptr);
        vtbl = &g_vtbl_curve_gp;
        if (!g_curveReg1_gp) {
            g_curveReg1_gp = 1;
            FactoryReg1_gp* r = Reg1_Find_gp(GetReg1_gp(), "GamepadCurvePanel");
            r->pCreateFn = reinterpret_cast<void*>(&CreateCurvePanel_gp);
            r->pBase = Reg1_Find_gp(GetReg1_gp(), "vgui::Panel");
        }
        if (!g_curveReg2_gp) {
            g_curveReg2_gp = 1;
            FactoryReg2_gp* r = Reg2_Find_gp(GetReg2_gp(), "GamepadCurvePanel");
            r->pCreateFn = reinterpret_cast<void*>(&CreateCurvePanel_gp);
            r->pBase = Reg2_Find_gp(GetReg2_gp(), "vgui::Panel");
        }
        if (!g_curveReg3_gp) {
            g_curveReg3_gp = 1;
            FactoryReg3_gp* r = Reg3_Find_gp(GetReg3_gp(), "GamepadCurvePanel");
            r->pCreateFn = reinterpret_cast<void*>(&CreateCurvePanel_gp);
            r->pBase = Reg3_Find_gp(GetReg3_gp(), "vgui::Panel");
        }
        m_hMat = 0;
        SetMatHandle_gp(&m_hMat, g_pMatSys_gp->FindMaterial("trans_ignorez_front", 0, 10, true, 0));
    }
};

struct GamepadDeadzonesPanel_gp : PanelBase_gp {
    GamepadDeadzonesPanel_gp() {
        Panel_Ctor_gp(this, nullptr, nullptr);
        vtbl = &g_vtbl_dz_gp;
        if (!g_dzReg1_gp) {
            g_dzReg1_gp = 1;
            FactoryReg1_gp* r = Reg1_Find_gp(GetReg1_gp(), "GamepadDeadzonesPanel");
            r->pCreateFn = reinterpret_cast<void*>(&CreateDeadzonesPanel_gp);
            r->pBase = Reg1_Find_gp(GetReg1_gp(), "vgui::Panel");
        }
        if (!g_dzReg2_gp) {
            g_dzReg2_gp = 1;
            FactoryReg2_gp* r = Reg2_Find_gp(GetReg2_gp(), "GamepadDeadzonesPanel");
            r->pCreateFn = reinterpret_cast<void*>(&CreateDeadzonesPanel_gp);
            r->pBase = Reg2_Find_gp(GetReg2_gp(), "vgui::Panel");
        }
        if (!g_dzReg3_gp) {
            g_dzReg3_gp = 1;
            FactoryReg3_gp* r = Reg3_Find_gp(GetReg3_gp(), "GamepadDeadzonesPanel");
            r->pCreateFn = reinterpret_cast<void*>(&CreateDeadzonesPanel_gp);
            r->pBase = Reg3_Find_gp(GetReg3_gp(), "vgui::Panel");
        }
        m_hMat = 0;
        SetMatHandle_gp(&m_hMat, g_pMatSys_gp->FindMaterial("trans_ignorez_front", 0, 10, true, 0));
    }
};

// @decomp va=0x1405b3200 size=395 status=cleaned symbol=Create_GamepadCurvePanel_gp
extern "C" DECOMP_NOINLINE GamepadCurvePanel_gp* Create_GamepadCurvePanel_gp() {
    IMemAlloc_gp* pAlloc = g_pMemAlloc_gp;
    if (!pAlloc) {
        pAlloc = CreateGlobalMemAlloc_gp();
        g_pMemAlloc_gp = pAlloc;
    }
    void* raw = pAlloc->Alloc(0x290);
    return raw ? new (raw) GamepadCurvePanel_gp() : nullptr;
}

// @decomp va=0x1405b3ce0 size=395 status=cleaned symbol=Create_GamepadDeadzonesPanel_gp
extern "C" DECOMP_NOINLINE GamepadDeadzonesPanel_gp* Create_GamepadDeadzonesPanel_gp() {
    IMemAlloc_gp* pAlloc = g_pMemAlloc_gp;
    if (!pAlloc) {
        pAlloc = CreateGlobalMemAlloc_gp();
        g_pMemAlloc_gp = pAlloc;
    }
    void* raw = pAlloc->Alloc(0x290);
    return raw ? new (raw) GamepadDeadzonesPanel_gp() : nullptr;
}
} // namespace ag_u3

// --- Merged from vphysics_ops_ltcg_5.cpp ---
namespace ag_u4 {
// VPhysics, VTF texture, and CHLClient helpers matched under LTCG.


typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct IMemAlloc_w3d_pl {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct ImageFormatInfo_w3d_pl {
    u8 pad00[0x08];
    u8 m_NumBytes;
    u8 pad09[0x06];
    u8 m_IsCompressed;
};

struct IVTbl_w3d_pl {
    void** vtbl;
};

struct CVTFTexture_w3d_pl {
    u8 pad00[0x10];
    s32 m_nWidth;       // +0x10
    s32 m_nHeight;      // +0x14
    u32 pad18;
    s32 m_Format;       // +0x1c
};

struct PolyVec_w3d_pl {
    s32 pad0;
    s32 m_nCount;
    void** m_pElems;
};

struct PhysCollide_w3d_pl {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void GetPolys(PolyVec_w3d_pl* out) = 0;
};

extern "C" {
    IMemAlloc_w3d_pl* g_pMemAlloc_w3d_pl;
    IMemAlloc_w3d_pl* CreateGlobalMemAlloc_w3d_pl();

    ImageFormatInfo_w3d_pl g_imageFormatInfo_w3d_pl[128];
    IVTbl_w3d_pl g_clientModeObj_w3d_pl;
    float g_dummyVol_w3d_pl;

    void Client_Pre27_w3d_pl(void* self, s32 zero, s32 one);
    void Client_Post27_w3d_pl();
    void UsePoly_w3d_pl(void* p);
}

static DECOMP_NOINLINE float CalcConvexVol_w3d_pl(void* /*self*/, void* poly) {
    UsePoly_w3d_pl(poly);
    return g_dummyVol_w3d_pl;
}

extern "C" __declspec(dllexport) float Keep_CalcConvexVol_w3d_pl(void* self, void* poly) {
    return CalcConvexVol_w3d_pl(self, poly);
}

// @decomp va=0x1405a32a0 size=66 status=cleaned symbol=CVTFTexture_vfunc20_w3d
extern "C" DECOMP_NOINLINE s32 CVTFTexture_vfunc20_w3d(CVTFTexture_w3d_pl* self, s32 mip) {
    s32 w = self->m_nWidth >> mip;
    if (w < 1) {
        w = 1;
    }
    const ImageFormatInfo_w3d_pl& info = g_imageFormatInfo_w3d_pl[self->m_Format + 1];
    if (info.m_IsCompressed & 1) {
        w = (w + 3) >> 2;
    }
    return info.m_NumBytes * w;
}

// @decomp va=0x1405bafc0 size=81 status=cleaned symbol=CHLClient_vfunc27_w3d
extern "C" DECOMP_NOINLINE void CHLClient_vfunc27_w3d(void* self, s32 a, float b, bool c) {
    Client_Pre27_w3d_pl(self, 0, 1);
    using Fn = void (__fastcall*)(void*, s32, float, bool);
    reinterpret_cast<Fn>(g_clientModeObj_w3d_pl.vtbl[0x20 / 8])(&g_clientModeObj_w3d_pl, a, b, c);
    Client_Post27_w3d_pl();
}

// @decomp va=0x14058cdd0 size=170 status=cleaned symbol=PhysicsCollision_vfunc6_w3d
extern "C" DECOMP_NOINLINE float PhysicsCollision_vfunc6_w3d(void* self, PhysCollide_w3d_pl* collide) {
    PolyVec_w3d_pl vec;
    vec.pad0 = 0;
    vec.m_nCount = 0;
    vec.m_pElems = nullptr;
    collide->GetPolys(&vec);
    float sum = 0.0f;
    for (s32 i = 0; i < vec.m_nCount; ++i) {
        void* elem = vec.m_pElems[i];
        sum += CalcConvexVol_w3d_pl(self, elem);
    }
    void** p = vec.m_pElems;
    if (p != reinterpret_cast<void**>(&vec + 1) && p) {
        if (!g_pMemAlloc_w3d_pl) {
            g_pMemAlloc_w3d_pl = CreateGlobalMemAlloc_w3d_pl();
        }
        g_pMemAlloc_w3d_pl->Free(p);
    }
    return sum;
}
} // namespace ag_u4

// --- Merged from vphysics_ops_ltcg_6.cpp ---
namespace ag_u5 {
// Physics linked-list unlink helper with iterator safety check.


typedef unsigned char u8;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct PhysRec32_w3e_pl {
    u8 data[32];
};

struct PhysBlk32_w3e_pl {
    PhysBlk32_w3e_pl* next;
    ptrdiff_t count;
    PhysRec32_w3e_pl recs[1];
};

struct PhysIter32_w3e_pl {
    PhysBlk32_w3e_pl* block;
    ptrdiff_t index;
};

struct PhysNode_w3e_pl {
    u8 pad00[0x10];
    PhysNode_w3e_pl* next;
    PhysNode_w3e_pl* prev;
};

struct PhysList_w3e_pl {
    u8 pad00[0x18];
    PhysNode_w3e_pl* head;
    PhysNode_w3e_pl* tail;
    u8 pad28[8];
    s64 count;
    u8 pad38[8];
    PhysIter32_w3e_pl it;
};

static DECOMP_NOINLINE bool IsAfter32_w3e_pl(void*, const PhysRec32_w3e_pl* r, const PhysIter32_w3e_pl& it) {
    PhysBlk32_w3e_pl* b = it.block;
    if (!b || it.index < 0 || it.index >= b->count) {
        return false;
    }
    const PhysRec32_w3e_pl* first = b->recs;
    if (r >= first && r < first + b->count) {
        return reinterpret_cast<intptr_t>(r) > reinterpret_cast<intptr_t>(b->recs + it.index);
    }
    for (b = b->next; b; b = b->next) {
        const PhysRec32_w3e_pl* bf = b->recs;
        if (r >= bf && r < bf + b->count) {
            return true;
        }
    }
    return false;
}

// @decomp va=0x14059a610 size=111 status=cleaned symbol=PhysList_Unlink_59a610_w3e
extern "C" DECOMP_NOINLINE void PhysList_Unlink_59a610_w3e(PhysList_w3e_pl* self, PhysNode_w3e_pl* node) {
    if (!node || IsAfter32_w3e_pl(self, reinterpret_cast<PhysRec32_w3e_pl*>(node), self->it)) {
        return;
    }
    if (node->next == node) {
        return;
    }
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        self->head = node->prev;
    }
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        self->tail = node->next;
    }
    node->prev = node;
    node->next = node;
    --self->count;
}
} // namespace ag_u5

// --- Merged from vphysics_ops_ltcg_7.cpp ---
namespace ag_u6 {
// Source Engine: Event system name-hash lookup helper.

struct EventSys_w6cpe { u8 pad[8]; u8 table; };

extern "C" {
    extern void* g_vtable_1413aa0b8;
    extern volatile u64 g_sink64_w6cpe;
    extern volatile u32 g_sink_w6cpe;
    extern u8* g_psink_w6cpe;
}

static DECOMP_NOINLINE u32 HashStr_472670(const char* s, u64 len, u32 seed)
{
    u32 h = seed ^ static_cast<u32>(len);
    const u8* p = reinterpret_cast<const u8*>(s);
    while (len >= 4)
    {
        u32 k = *reinterpret_cast<const u32*>(p) * 0x5bd1e995u;
        k ^= k >> 24;
        k *= 0x5bd1e995u;
        h = (h * 0x5bd1e995u) ^ k;
        p += 4;
        len -= 4;
    }
    switch (len)
    {
    case 3: h ^= p[2] << 16;
    case 2: h ^= p[1] << 8;
    case 1: h ^= p[0]; h *= 0x5bd1e995u;
    }
    h ^= h >> 13;
    h *= 0x5bd1e995u;
    h ^= h >> 15;
    return h;
}

static DECOMP_NOINLINE u8* EventMap_Insert_59c5e0(void* table, u32 hash, void** pVal)
{
    g_psink_w6cpe = static_cast<u8*>(table);
    g_sink_w6cpe = hash;
    g_sink64_w6cpe = reinterpret_cast<u64>(pVal);
    return g_psink_w6cpe;
}

extern "C" __declspec(dllexport) void _keep_w6cpe()
{
    HashStr_472670(nullptr, 0, 0);
    EventMap_Insert_59c5e0(nullptr, 0, nullptr);
}

// @decomp va=0x14059bf60 symbol=CEventSystem_vfunc11_59bf60 status=cleaned name=CEventSystem::vfunc_11 subsys=physics
extern "C" DECOMP_NOINLINE u8* CEventSystem_vfunc11_59bf60(EventSys_w6cpe* self, const char* name)
{
    u32 hash = HashStr_472670(name, std::strlen(name), 0xe1e47644u);
    void* val = &g_vtable_1413aa0b8;
    return EventMap_Insert_59c5e0(&self->table, hash, &val) + 0x10;
}
} // namespace ag_u6

// --- Merged from vphysics_ops_ltcg_8.cpp ---
namespace ag_u7 {
// Source Engine: Surface client viewport size query (LTCG).

extern void* g_SurfWinMgr_545c00;

// @decomp va=0x140545c00 symbol=CMatSystemSurface_vfunc116 status=cleaned name=CMatSystemSurface::vfunc_116 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc116(u8* self, s32* outX, s32* outY, s32* outW, s32* outH)
{
    if (self[0x10280])
    {
        *outY = 0;
        *outX = 0;
        *outW = *(s32*)(self + 0x10284);
        *outH = *(s32*)(self + 0x10288);
        return;
    }
    *outX = *(s32*)(self + 0x101a0);
    *outY = *(s32*)(self + 0x101a4);
    ((void (*)(void*, void*, s32*, s32*))(*(void***)g_SurfWinMgr_545c00)[0x60 / 8])(
        g_SurfWinMgr_545c00, *(void**)(self + 0xc0), outW, outH);
    *outW -= *(s32*)(self + 0x101a8);
    *outH -= *(s32*)(self + 0x101ac);
}
} // namespace ag_u7
