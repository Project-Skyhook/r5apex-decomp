#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine HUD geometry, layout, and scale helpers (batch 2)
// ---------------------------------------------------------------------------

struct HudRect2
{
    u64 m_uLow;
    u32 m_nPad;
    u32 m_nHigh;
};

struct HudVGuiTarget2
{
    u8 pad_000[0x2e8];
    u16 m_nMsgX; // +0x2e8
    u16 m_nMsgY; // +0x2ea
    u16 m_nMsgW; // +0x2ec
    u16 m_nMsgH; // +0x2ee
};

struct HudPanelData2
{
    void** vtbl;
    u8 pad_008[0x134];
    int m_nX; // +0x13c
    int m_nY; // +0x140
    int m_nW; // +0x144
    int m_nH; // +0x148
};

struct HudCtx2
{
    u8 pad_0000[0xfa20];
    void* m_pRectMgr; // +0xfa20
};

struct HudWrap2
{
    u8 pad_00[0x28];
    HudPanelData2* m_pPanel; // +0x28
    u8 pad_30[0x08];
    HudCtx2* m_pCtx;         // +0x38
};

struct HudKvVal2
{
    u32 m_uVal;
    u32 m_pad;
    u32 m_uType;
};

extern "C"
{
    extern void* g_pHudVGui2;
    extern void* g_pHudCVar2;
    extern bool g_bHudCVarInit2;
    extern const char g_szHudCVarA[];
    extern const char g_szHudCVarB[];

    HudVGuiTarget2* H2_GetMsgTarget();
    void H2_DispatchMsg(HudVGuiTarget2* pTarget, HudPanelData2* pPanel, u16 nMsg, u16 nFlags);
    void H2_SetPos(HudWrap2* pThis, int x, int y);
    void H2_SetSize(HudWrap2* pThis, int w, int h);
    void H2_InitRect(void* pMgr, HudRect2* pOut, bool bFlag);
    void H2_SetRectWH(void* pMgr, HudRect2* pOut, int w, int h);
    void H2_PushKv(void* pMgr, u64 key, const HudKvVal2* pVal);
    float H2_GetProgress(void* pThis);
    void H2_RegCmd(void* pThis, const char* name, void* fn);
    void H2_Cb1();
    void H2_Cb2();
    void H2_Cb3();
    void H2_MemZero(void* p, int val, size_t n);
    void H2_InitTail(void* p);
    extern u8 g_H2Buf0[];
    extern u8 g_H2Buf1[];
    extern u8 g_H2Buf2[];
    extern u8 g_H2Buf3[];
    extern u8 g_H2TailCtx[];
    extern int g_H2TailFlag;
    extern const char g_szH2Cmd1[];
    extern const char g_szH2Cmd2[];
    extern const char g_szH2Cmd3[];
}

extern "C" {

// @decomp va=0x1409816a0 symbol=HudPanel_ApplyBasePos status=cleaned name=HudPanel_ApplyBasePos subsys=hud_and_rui
void HudPanel_ApplyBasePos(HudWrap2* pThis)
{
    H2_SetPos(pThis, pThis->m_pPanel->m_nX, pThis->m_pPanel->m_nY);
    HudPanelData2* p = pThis->m_pPanel;
    HudVGuiTarget2* t = H2_GetMsgTarget();
    H2_DispatchMsg(t, p, t->m_nMsgX, 0xffff);
    p = pThis->m_pPanel;
    t = H2_GetMsgTarget();
    H2_DispatchMsg(t, p, t->m_nMsgY, 0xffff);
}

// @decomp va=0x140981760 symbol=HudPanel_ApplyBaseSize status=cleaned name=HudPanel_ApplyBaseSize subsys=hud_and_rui
void HudPanel_ApplyBaseSize(HudWrap2* pThis)
{
    H2_SetSize(pThis, pThis->m_pPanel->m_nW, pThis->m_pPanel->m_nH);
    HudPanelData2* p = pThis->m_pPanel;
    HudVGuiTarget2* t = H2_GetMsgTarget();
    H2_DispatchMsg(t, p, t->m_nMsgW, 0xffff);
    p = pThis->m_pPanel;
    t = H2_GetMsgTarget();
    H2_DispatchMsg(t, p, t->m_nMsgH, 0xffff);
}

// @decomp va=0x14097f860 symbol=HudPanel_GetBasePosRect status=cleaned name=HudPanel_GetBasePosRect subsys=hud_and_rui
HudRect2* HudPanel_GetBasePosRect(HudWrap2* pThis, HudRect2* pOut)
{
    pOut->m_nHigh = 0;
    pOut->m_uLow = 0;
    H2_InitRect(pThis->m_pCtx->m_pRectMgr, pOut, true);
    H2_SetRectWH(pThis->m_pCtx->m_pRectMgr, pOut, pThis->m_pPanel->m_nX, pThis->m_pPanel->m_nY);
    return pOut;
}

// @decomp va=0x14097f910 symbol=HudPanel_GetBaseSizeRect status=cleaned name=HudPanel_GetBaseSizeRect subsys=hud_and_rui
HudRect2* HudPanel_GetBaseSizeRect(HudWrap2* pThis, HudRect2* pOut)
{
    pOut->m_nHigh = 0;
    pOut->m_uLow = 0;
    H2_InitRect(pThis->m_pCtx->m_pRectMgr, pOut, true);
    H2_SetRectWH(pThis->m_pCtx->m_pRectMgr, pOut, pThis->m_pPanel->m_nW, pThis->m_pPanel->m_nH);
    return pOut;
}

struct HudCmdItem2
{
    void (*fn)(void*, float, float, float, float, float, float, float);
    void* ctx;
    float args[7];
};

struct HudCmdQueue2
{
    u8 pad_00[0x08];
    u8* m_pBase; // +0x08
    u8 pad_10[0x04];
    int m_nOff;  // +0x14
};

struct H2SlotBlock
{
    u8 data[0x50];
    u64 a;
    u32 b;
    u32 c;
};

} // extern "C"
