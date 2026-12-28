#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine vgui & BaseModUI control virtual method implementations
// ---------------------------------------------------------------------------

struct VG_VObj
{
    void* vtbl;
};

extern VG_VObj* g_pVGCvar;
extern VG_VObj* g_pVGInput;
extern VG_VObj* g_pVGSurface;
extern VG_VObj* g_pVGScheme;
extern VG_VObj* g_pVGPanel;
extern VG_VObj* g_pVGEngine;
extern VG_VObj  g_VGKeyValuesPool;
extern u8       g_VGStaticCvar[0x40];
extern u8       g_VGStaticCvarBody[];
extern u8       g_bVGStaticCvarFlag;
extern u8       g_bVGDialogFlag;
extern void*    g_pVGPanelTypeInfo;
extern u8*      g_pVGActiveDialog;
extern u8*      g_pVGFlyout;

extern "C" void VG_Shutdown4980F0(u8* self);
extern "C" void VG_CloseFlyout93BD40(u8* pFlyout, u32 a);






// @decomp va=0x1409283a0 symbol=BaseModUI_CBaseModFrame_vfunc309 status=cleaned name=BaseModUI::CBaseModFrame::vfunc_309 subsys=client_entities
extern "C" DECOMP_NOINLINE void BaseModUI_CBaseModFrame_vfunc309(u8* self)
{
    u8* pDlg = g_pVGActiveDialog;
    if (pDlg)
    {
        s64 hPanel = *(s64*)(pDlg + 0x328);
        if (hPanel != -1)
        {
            typedef void* (__fastcall* GetPanelFn)(VG_VObj*, s64);
            void* vp = (*(GetPanelFn*)((u8*)g_pVGScheme->vtbl + 0x98))(g_pVGScheme, hPanel);
            if (vp)
            {
                typedef u8* (__fastcall* GetObjFn)(VG_VObj*, void*, void*);
                u8* pObj = (*(GetObjFn*)((u8*)g_pVGPanel->vtbl + 0x270))(g_pVGPanel, vp, &g_pVGPanelTypeInfo);
                if (pObj)
                {
                    typedef bool (__fastcall* BoolFn)(u8*);
                    typedef void (__fastcall* SetVisFn)(u8*, bool);
                    typedef void (__fastcall* VoidFn)(u8*);
                    if ((*(BoolFn*)(*(u8**)self + 0x9c8))(self))
                    {
                        (*(SetVisFn*)(*(u8**)pObj + 0x130))(pObj, true);
                        (*(VoidFn*)(*(u8**)pObj + 0x208))(pObj);
                    }
                    else
                    {
                        (*(SetVisFn*)(*(u8**)pObj + 0x130))(pObj, false);
                    }
                }
            }
        }
    }
    *(float*)(self + 0x204) = 255.0f;
    typedef void (__fastcall* VoidFn)(u8*);
    (*(VoidFn*)(*(u8**)self + 0x850))(self);
    u8* pChild = *(u8**)(self + 0x3b8);
    if (pChild)
        (*(VoidFn*)(*(u8**)pChild + 0x5d8))(pChild);
    if (g_pVGFlyout)
    {
        typedef bool (__fastcall* BoolFn)(u8*);
        if ((*(BoolFn*)(*(u8**)g_pVGFlyout + 0x138))(g_pVGFlyout))
        {
            u8* pFly = g_pVGFlyout;
            g_pVGFlyout = nullptr;
            VG_CloseFlyout93BD40(pFly, 0);
        }
    }
}

