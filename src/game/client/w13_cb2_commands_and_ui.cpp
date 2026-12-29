#include "tier0/platform.h"

namespace GameUIDisconnect
{

struct UIPanel
{
    u8  pad[0x46c];
    s32 m_nState;       // +0x46c
    u8  pad470[7];
    u8  m_bActive;      // +0x477
};

struct IKeyValuesSystem
{
    virtual void* Unused0() = 0;
    virtual void* AllocKeyValuesMemory(s32 size) = 0;
    virtual void* Unused2() = 0;
    virtual void* Unused3() = 0;
    virtual void* Unused4() = 0;
    virtual void* Unused5() = 0;
    virtual void* Unused6() = 0;
    virtual void* Unused7() = 0;
    virtual void* Unused8() = 0;
    virtual void* Unused9() = 0;
    virtual s32 GetSymbolForStringCaseSensitive(s32* pHCaseInsensitive, const char* name, bool bCreate) = 0;
};

struct KVEvent
{
    u32   m_iKeyName;    // +0x00
    u32   m_pad04;       // +0x04
    void* m_pSub;        // +0x08
    void* m_pPeer;       // +0x10
    void* m_pChain;      // +0x18
    u8    m_pad20[8];    // +0x20
    s32   m_iDataType;   // +0x28
    u8    m_pad2c[4];    // +0x2c
    void* m_p30;         // +0x30
    void* m_p38;         // +0x38
    void* m_p40;         // +0x40
    void* m_p48;         // +0x48
};

static_assert(sizeof(KVEvent) == 0x50, "KVEvent size");

struct CGameUI
{
    void OnDisconnect_OLD(void*, void*);
    void OnDisconnect_V26(void*);
};

} // namespace GameUIDisconnect

using namespace GameUIDisconnect;

extern "C"
{
    extern s32 g_nPanelCount_1647B4FD0;
    extern UIPanel** g_ppPanels_1647B4FB8;
    extern const char* g_pszDisconnectSound_1417200E8;
    extern void* g_pSoundSystem_14D4151F0;
    extern void* g_pGameUIRoot_14D4DCFB0;
    extern void* g_pKeyValuesSystem_141F105C0;
    extern void* g_pMatchFramework_14D40B3C0;

    void EmitSound_141055BF0(void* pSys, const char* pszSound, s32 a, s32 b, void* c, void* d);
}

static FORCEINLINE void OnDisconnectHelper(CGameUI* self)
{
    (void)self;
    for (s32 i = g_nPanelCount_1647B4FD0 - 1; i >= 0; --i)
    {
        UIPanel* p = g_ppPanels_1647B4FB8[i];
        if (p && p->m_bActive)
        {
            typedef void (*CloseFn)(UIPanel*, bool);
            CloseFn fn = (*(CloseFn**)p)[0x130 / 8];
            fn(p, false);
            p->m_nState = 1;
            const char* pszSound = g_pszDisconnectSound_1417200E8;
            if (pszSound)
            {
                EmitSound_141055BF0(g_pSoundSystem_14D4151F0, pszSound, 0, 0, nullptr, nullptr);
            }
        }
    }
    if (g_pGameUIRoot_14D4DCFB0)
    {
        IKeyValuesSystem* kvSys = (IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0;
        KVEvent* kv = (KVEvent*)kvSys->AllocKeyValuesMemory(0x50);
        if (kv)
        {
            kv->m_iKeyName &= 0xff000000;
            *((u8*)kv + 3) = 0;
            kv->m_iDataType = 0;
            kv->m_p38 = nullptr;
            kv->m_p30 = nullptr;
            kv->m_p40 = nullptr;
            kv->m_pSub = nullptr;
            kv->m_pPeer = nullptr;
            kv->m_pChain = nullptr;
            s32 hCase = -1;
            s32 sym = kvSys->GetSymbolForStringCaseSensitive(&hCase, "DisconnectedFromGame", true);
            kv->m_iKeyName = (kv->m_iKeyName & 0xff000000) | (hCase & 0x00ffffff);
            *((u8*)kv + 3) = (u8)sym;
            *(u16*)((u8*)kv + 0x2a) = (u16)(sym >> 8);
        }
        else
        {
            kv = nullptr;
        }
        typedef void (*PostMsgFn)(void*, void*, void*, s32, float);
        void* pMF = g_pMatchFramework_14D40B3C0;
        PostMsgFn fn = (*(PostMsgFn**)pMF)[0xb8 / 8];
        fn(pMF, g_pGameUIRoot_14D4DCFB0, kv, 0, 0.0f);
    }
}

// @decomp va=0x140923200 symbol=?OnDisconnect_OLD@CGameUI@GameUIDisconnect@@QEAAXPEAX0@Z status=cleaned name=CGameUI::OnDisconnectFromServer_OLD subsys=client_entities
DECOMP_NOINLINE void CGameUI::OnDisconnect_OLD(void*, void*)
{
    OnDisconnectHelper(this);
}

// @decomp va=0x1409240a0 symbol=?OnDisconnect_V26@CGameUI@GameUIDisconnect@@QEAAXPEAX@Z status=cleaned name=CGameUI::OnDisconnectFromServer subsys=client_entities
DECOMP_NOINLINE void CGameUI::OnDisconnect_V26(void*)
{
    OnDisconnectHelper(this);
}
