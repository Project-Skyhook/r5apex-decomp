// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Source Engine: Engine core jump-table dispatchers for VGui panels and region rating lookup (/fp:precise).

#include "tier0/platform.h"

extern "C"
{
    struct CEngineVGui
    {
        u8 pad00[0x48];
        void* m_pDefault;       // +0x48
        void* m_pPanel1;        // +0x50
        void* m_pPanel5;        // +0x58
        void* m_pPanel2;        // +0x60
        void* m_pPanel6;        // +0x68
        void* m_pPanel4;        // +0x70
        void* m_pPanel3;        // +0x78
        void* m_pPanel8;        // +0x80
        void* m_pUnused88;      // +0x88
        void* m_pPanel7;        // +0x90
    };

    struct PanelVtbl
    {
        void (__fastcall *fn0)(void* self);
    };

    struct IPanel
    {
        PanelVtbl* vtbl;
    };

    extern u8 g_bVGuiDisabled;  // 0x162c61208
}

// @decomp va=0x140282db0 symbol=CEngineVGui_vfunc_2 status=cleaned name=CEngineVGui__vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineVGui_vfunc_2(CEngineVGui* self, s32 id)
{
    if (g_bVGuiDisabled)
        return nullptr;
    switch (id)
    {
    case 1: return self->m_pPanel1;
    case 2: return self->m_pPanel2;
    case 3: return self->m_pPanel3;
    case 4: return self->m_pPanel4;
    case 5: return self->m_pPanel5;
    case 6: return self->m_pPanel6;
    case 7: return self->m_pPanel7;
    case 9: return self->m_pPanel8;
    default: return self->m_pDefault;
    }
}

static inline void* CEngineVGui_GetPanel(CEngineVGui* self, s32 id)
{
    if (g_bVGuiDisabled)
        return nullptr;
    switch (id)
    {
    case 1: return self->m_pPanel1;
    case 2: return self->m_pPanel2;
    case 3: return self->m_pPanel3;
    case 4: return self->m_pPanel4;
    case 5: return self->m_pPanel5;
    case 6: return self->m_pPanel6;
    case 7: return self->m_pPanel7;
    case 9: return self->m_pPanel8;
    default: return self->m_pDefault;
    }
}

// @decomp va=0x140282e40 symbol=CEngineVGui_vfunc_1 status=cleaned name=CEngineVGui__vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_vfunc_1(CEngineVGui* self, s32 id)
{
    IPanel* p = (IPanel*)CEngineVGui_GetPanel(self, id);
    p->vtbl->fn0(p);
}

// @decomp va=0x1402979b0 symbol=GetRatingBoardForRegion status=cleaned name=sub_1402979b0 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* GetRatingBoardForRegion(s32 regionId)
{
    switch (regionId)
    {
    case 0x0c: return "ESRB";
    case 0x0e:
    case 0x15:
    case 0x3d:
    case 0x44:
    case 0x4b:
    case 0x4d:
    case 0x54:
    case 0x62:
    case 0x76:
    case 0x8f:
    case 0xb0:
    case 0xb1:
    case 0xbf:
    case 0xc1:
    case 0xd9:
    case 0xdd:
    case 0xdf:
    case 0xf2: return "PEGI";
    case 0x20:
    case 0x2d:
    case 0x2e:
    case 0x33:
    case 0x68:
    case 0x6d:
    case 0x71:
    case 0xa6:
    case 0xd1:
    case 0xd7:
    case 0xed: return "USK";
    case 0x27:
    case 0xf4: return "CERO";
    case 0x5e: return "GRAC";
    case 0x7a: return "ACB";
    case 0x86: return "OFLC";
    case 0xb7: return "";
    default: return nullptr;
    }
}
