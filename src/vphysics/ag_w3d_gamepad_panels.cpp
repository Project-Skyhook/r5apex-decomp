// @decomp-ltcg
// VGUI GamepadCurvePanel and GamepadDeadzonesPanel factory constructors.

#include <stddef.h>
#include <stdint.h>
#include <new>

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
