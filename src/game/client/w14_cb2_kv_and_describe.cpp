#include "tier0/platform.h"

extern "C"
{
    extern void* g_pKeyValuesSystem_141F105C0;
}

namespace ClientCvarControls
{

struct IKeyValuesSystem
{
    virtual void* Unused0() = 0;
    virtual void* AllocKeyValuesMemory(s32 size) = 0;
    virtual void  FreeKeyValuesMemory(void* pMem) = 0;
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
    u32   m_iKeyName;
    u32   m_pad04;
    void* m_pSub;
    void* m_pPeer;
    void* m_pChain;
    u8    m_pad20[8];
    s32   m_iDataType;
    u8    m_pad2c[4];
    void* m_p30;
    void* m_p38;
    void* m_p40;
    void* m_p48;
};

static FORCEINLINE KVEvent* AllocKVEvent(const char* name)
{
    IKeyValuesSystem* kvSys = (IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0;
    KVEvent* kv = (KVEvent*)kvSys->AllocKeyValuesMemory(0x50);
    if (kv)
    {
        kv->m_iKeyName &= 0xff000000u;
        *((u8*)kv + 3) = 0;
        kv->m_iDataType = 0;
        kv->m_p38 = nullptr;
        kv->m_p30 = nullptr;
        kv->m_p40 = nullptr;
        kv->m_pSub = nullptr;
        kv->m_pPeer = nullptr;
        kv->m_pChain = nullptr;
        s32 hCase = -1;
        s32 sym = kvSys->GetSymbolForStringCaseSensitive(&hCase, name, true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xff000000u) | (hCase & 0x00ffffffu);
        *((u8*)kv + 3) = (u8)sym;
        *(u16*)((u8*)kv + 0x2a) = (u16)(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    return kv;
}

struct CCvarSlider
{
    u8    m_pad00[0x2fe];
    u8    m_bModified;
    u8    m_pad2ff[5];
    s32   m_nPrevValue;
    s32   m_nCurValue;
    float m_flCurValue;

    void UpdateValue();
};

#pragma float_control(precise, on, push)
// @decomp va=0x140922fd0 symbol=?UpdateValue@CCvarSlider@ClientCvarControls@@QEAAXXZ status=cleaned name=CCvarSlider::UpdateValue subsys=client_entities
DECOMP_NOINLINE void CCvarSlider::UpdateValue()
{
    typedef s32 (*GetValFn)(CCvarSlider*);
    typedef void (*PostFn)(CCvarSlider*, KVEvent*);
    s32 val = (*(GetValFn**)this)[0x780 / 8](this);
    if (val != m_nPrevValue)
        m_bModified = 1;
    else if (!m_bModified)
        return;

    s32 cur = (*(GetValFn**)this)[0x780 / 8](this);
    if (m_nCurValue != cur)
    {
        s32 v = (*(GetValFn**)this)[0x780 / 8](this);
        m_nCurValue = v;
        m_flCurValue = (float)v / 100.0f;
    }
    KVEvent* kv = AllocKVEvent("ControlModified");
    (*(PostFn**)this)[0x1c0 / 8](this, kv);
}
#pragma float_control(pop)

struct CCvarToggleCheckButton
{
    u8 m_pad00[0x4a0];
    u8 m_bPrevState;

    void OnCheckModified();
};

// @decomp va=0x140923800 symbol=?OnCheckModified@CCvarToggleCheckButton@ClientCvarControls@@QEAAXXZ status=cleaned name=CCvarToggleCheckButton::OnCheckModified subsys=client_entities
DECOMP_NOINLINE void CCvarToggleCheckButton::OnCheckModified()
{
    typedef u8 (*IsSelectedFn)(CCvarToggleCheckButton*);
    typedef void (*PostFn)(CCvarToggleCheckButton*, KVEvent*);
    if ((*(IsSelectedFn**)this)[0x8f8 / 8](this) != m_bPrevState)
    {
        KVEvent* kv = AllocKVEvent("ControlModified");
        (*(PostFn**)this)[0x1c0 / 8](this, kv);
    }
}

} // namespace ClientCvarControls
