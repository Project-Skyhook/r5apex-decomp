// @decomp-ltcg
// HUD confirmation dialog, image scale, and multi-vector destructor helpers.

#include <stdint.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;

namespace AgW5dHudMisc {

struct IMemAlloc_hm {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
};

struct alignas(16) ConfirmData_hm {
    u8 pad00[0x08];
    void* m_pArg8;       // +0x08
    void* m_pArg10;      // +0x10
    u8 m_b18;            // +0x18
    u8 pad19[0x17];
    u8 m_b30;            // +0x30
    u8 pad31[0x2F];
}; // size 0x60

struct ConfirmDlg_hm {
    u8 pad00[0x3C9];
    u8 m_b3C9;           // +0x3C9
    u8 m_b3CA;           // +0x3CA
    u8 pad3CB[0x355];
    void** m_pLabel;     // +0x720
    u8 m_dataRaw[0x60];  // +0x728..+0x788
    s32 m_nId788;        // +0x788
};

struct ImgPanel_hm {
    void** vtbl;
    u8 pad08[0x2C4];
    float m_flA2CC;      // +0x2CC
    float m_flB2D0;      // +0x2D0
};

struct ImgElem_hm {
    u8 pad00[0x28];
    ImgPanel_hm* m_pPanel; // +0x28
};

extern "C" {
    IMemAlloc_hm* g_pMemAlloc_hm;
    IMemAlloc_hm* CreateGlobalMemAlloc_hm();
    void* Ctor_4aae00_hm(void* mem, void* parent, const char* name, void* arg);
    void* Ctor_4aaa00_hm(void* mem, void* parent, const char* name, void* arg);
    void Call_940290_hm(void* self);
    void Call_940160_hm(void* self);
    s32 g_nConfirmId_hm;

    void ClientWarning_hm(const char* fmt, ...);
    void* g_pVGuiInput_hm;
    void Scale_3184d0_hm(float scale, float* b, float* a);

    u8 g_vtbl_SubVec_hm;
    void Purge_9c4ae0_hm(void* vec);
}

static __forceinline IMemAlloc_hm* EnsureMem_hm() {
    IMemAlloc_hm* p = g_pMemAlloc_hm;
    if (!p) {
        p = CreateGlobalMemAlloc_hm();
        g_pMemAlloc_hm = p;
    }
    return p;
}

struct UtlMem_hm {
    u8 m_mem[0x18];
    ~UtlMem_hm() { Purge_9c4ae0_hm(this); }
};

struct UtlVec_hm {
    UtlMem_hm m_mem08;
    s32 m_nCount20;
    u32 pad24;
    ~UtlVec_hm() {
        m_nCount20 = 0;
        Purge_9c4ae0_hm(&m_mem08);
    }
};

struct SubVec_hm {
    void* vtbl;
    UtlVec_hm m_vec;
    ~SubVec_hm() { vtbl = &g_vtbl_SubVec_hm; }
};

struct FourVecs_hm {
    SubVec_hm a, b, c, d;
};

} // namespace AgW5dHudMisc

using namespace AgW5dHudMisc;

// @decomp va=0x1409406f0 size=331 status=cleaned symbol=GenericConfirmation__SetUsageText_hm
extern "C" DECOMP_NOINLINE void GenericConfirmation__SetUsageText_hm(ConfirmDlg_hm* self, const ConfirmData_hm* data) {
    *reinterpret_cast<__unaligned ConfirmData_hm*>(self->m_dataRaw) = *data;
    if (self->m_pLabel) {
        using Fn = void (__fastcall*)(void*);
        reinterpret_cast<Fn>((*reinterpret_cast<void***>(self->m_pLabel))[0xE8 / 8])(self->m_pLabel);
        self->m_pLabel = nullptr;
    }
    void* lbl;
    if (data->m_pArg10) {
        void* mem = EnsureMem_hm()->Alloc(0x318);
        lbl = mem ? Ctor_4aae00_hm(mem, self, "LblMessage", data->m_pArg10) : nullptr;
    } else {
        void* mem = EnsureMem_hm()->Alloc(0x318);
        lbl = mem ? Ctor_4aaa00_hm(mem, self, "LblMessage", data->m_pArg8) : nullptr;
    }
    self->m_pLabel = static_cast<void**>(lbl);
    self->m_b3C9 = data->m_b18;
    self->m_b3CA = data->m_b30;
    Call_940290_hm(self);
    Call_940160_hm(self);
    s32 id = ++g_nConfirmId_hm;
    self->m_nId788 = id;
}

// @decomp va=0x140982ff0 size=163 status=cleaned symbol=HudElem_SetImageScale_hm
extern "C" DECOMP_NOINLINE void HudElem_SetImageScale_hm(ImgElem_hm* self, float scale) {
    using IsImgFn = bool (__fastcall*)(ImgPanel_hm*);
    using GetNameFn = const char* (__fastcall*)(ImgPanel_hm*);
    using GetVpFn = void* (__fastcall*)(ImgPanel_hm*);
    using SetScaleFn = void (__fastcall*)(void*, void*, float);
    if (!reinterpret_cast<IsImgFn>(self->m_pPanel->vtbl[0x628 / 8])(self->m_pPanel)) {
        ImgPanel_hm* p = self->m_pPanel;
        ClientWarning_hm("No ImagePanel element with name '%s'.", reinterpret_cast<GetNameFn>(p->vtbl[0xC0 / 8])(p));
        return;
    }
    ImgPanel_hm* p = self->m_pPanel;
    void* input = g_pVGuiInput_hm;
    void** ivtbl = *reinterpret_cast<void***>(input);
    void* vp = reinterpret_cast<GetVpFn>(p->vtbl[0])(p);
    reinterpret_cast<SetScaleFn>(ivtbl[0x68 / 8])(input, vp, scale);
    Scale_3184d0_hm(scale * 0.017453292f, &p->m_flB2D0, &p->m_flA2CC);
}

// @decomp va=0x1409a3d20 size=157 status=cleaned symbol=FourVecs_Dtor_hm
extern "C" DECOMP_NOINLINE void FourVecs_Dtor_hm(FourVecs_hm* self) {
    self->~FourVecs_hm();
}
