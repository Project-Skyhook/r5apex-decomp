#include "tier0/platform.h"

extern "C"
{
    void  SelectItem_1409304F0(void* self, s32 idx);
    void* KV_InitInt_140472FB0(void* mem, const char* name, const char* key, s32 val);
    void  PanelSound_140945050(void* panel, s32 soundId);

    extern void* g_pKeyValuesSystem_141F105C0;
}

namespace ClientGridButtonEvents
{

struct IKeyValuesSystem
{
    virtual void* Unused0() = 0;
    virtual void* AllocKeyValuesMemory(s32 size) = 0;
    virtual void  FreeKeyValuesMemory(void* pMem) = 0;
    virtual void* Unused3() = 0;
    virtual const char* GetStringForSymbol(s32 symbol) = 0;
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

struct GridButtonListPanel
{
    void OnItemSelected(s32 idx);
};

// @decomp va=0x140930630 symbol=?OnItemSelected@GridButtonListPanel@ClientGridButtonEvents@@QEAAXH@Z status=cleaned name=GridButtonListPanel::OnItemSelected subsys=client_entities
DECOMP_NOINLINE void GridButtonListPanel::OnItemSelected(s32 idx)
{
    typedef void (*FocusFn)(GridButtonListPanel*, s32);
    typedef void (*PostFn)(GridButtonListPanel*, KVEvent*);
    (*(FocusFn**)this)[0x848 / 8](this, idx);
    SelectItem_1409304F0(this, idx);
    KVEvent* kv = AllocKVEvent("ButtonSelectionChanged");
    (*(PostFn**)this)[0x1c0 / 8](this, kv);
}

struct GridButton
{
    u8    m_pad00[0x18];
    s32   m_nState;
    u8    m_pad1c[0x134];
    void* m_pAnim[2];
    u8    m_pad160[0x618];
    s32   m_nIndex;
    u8    m_b77c;

    void OnMouseReleased();
};

// @decomp va=0x14092ef10 symbol=?OnMouseReleased@GridButton@ClientGridButtonEvents@@QEAAXXZ status=cleaned name=GridButton::OnMouseReleased subsys=client_entities
DECOMP_NOINLINE void GridButton::OnMouseReleased()
{
    typedef void (*PostFn)(GridButton*, KVEvent*);
    typedef void (*RepaintFn)(GridButton*, s32, s32);
    typedef void (*VoidFn)(GridButton*);
    typedef bool (*BoolFn)(GridButton*);
    typedef void (*SetVisFn)(GridButton*, s32, bool);
    typedef void (*AnimFn)(void*, s32);

    if (m_nState != 5)
    {
        void* mem = ((IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0)->AllocKeyValuesMemory(0x50);
        KVEvent* kv = mem ? (KVEvent*)KV_InitInt_140472FB0(mem, "ItemClicked", "itemID", m_nIndex) : nullptr;
        (*(PostFn**)this)[0x1c0 / 8](this, kv);
        if (m_b77c)
        {
            PanelSound_140945050(this, 0x6c);
            void* mem2 = ((IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0)->AllocKeyValuesMemory(0x50);
            KVEvent* kv2 = mem2 ? (KVEvent*)KV_InitInt_140472FB0(mem2, "ItemClicked", "itemID", m_nIndex) : nullptr;
            (*(PostFn**)this)[0x1c0 / 8](this, kv2);
            for (int i = 0; i < 2; ++i)
            {
                if (m_pAnim[i])
                    (*(AnimFn**)m_pAnim[i])[1](m_pAnim[i], 2);
            }
        }
    }
    (*(RepaintFn**)this)[0x240 / 8](this, 0, 0);
    (*(VoidFn**)this)[0x28 / 8](this);
    if (!(*(BoolFn**)this)[0x920 / 8](this))
        (*(VoidFn**)this)[0x908 / 8](this);
    if ((*(BoolFn**)this)[0x1f8 / 8](this))
    {
        (*(SetVisFn**)this)[0x9a8 / 8](this, 1, false);
        (*(SetVisFn**)this)[0x9a8 / 8](this, 3, true);
        (*(SetVisFn**)this)[0x9a8 / 8](this, 2, false);
    }
    else
    {
        (*(SetVisFn**)this)[0x9a8 / 8](this, 1, false);
        (*(SetVisFn**)this)[0x9a8 / 8](this, 3, false);
        (*(SetVisFn**)this)[0x9a8 / 8](this, 2, true);
    }
}

} // namespace ClientGridButtonEvents
