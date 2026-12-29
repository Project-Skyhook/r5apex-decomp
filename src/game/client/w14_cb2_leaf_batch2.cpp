#include "tier0/platform.h"

extern "C"
{
    void LogDiff_140907930(void* a, void* b, void* c, const char* fmt, ...);
    void LogVal_140908670(void* a, void* b, void* c, s32 mode, const char* fmt, ...);

    extern void* g_pKeyValuesSystem_141F105C0;
}

namespace ClientColorAndGridList
{

struct Color4 { u8 r, g, b, a; };

// @decomp va=0x1409084d0 symbol=?DescribeColor@ClientColorAndGridList@@YAXPEAX00HPEBUColor4@1@1@Z status=cleaned name=DescribeColor subsys=client_entities
DECOMP_NOINLINE void DescribeColor(void* a, void* b, void* c, s32 same, const Color4* net, const Color4* pred)
{
    if (!same)
    {
        LogDiff_140907930(a, b, c,
            "color differs (net %d %d %d %d pred %d %d %d %d)\n",
            net->r, net->g, net->b, net->a,
            pred->r, pred->g, pred->b, pred->a);
    }
    LogVal_140908670(a, b, c, same, "color (%d %d %d %d)\n", net->r, net->g, net->b, net->a);
}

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

struct GridButtonListPanel
{
    void OnSelectionChanged();
};

// @decomp va=0x14092fd20 symbol=?OnSelectionChanged@GridButtonListPanel@ClientColorAndGridList@@QEAAXXZ status=cleaned name=GridButtonListPanel::OnSelectionChanged subsys=client_entities
DECOMP_NOINLINE void GridButtonListPanel::OnSelectionChanged()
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
        s32 sym = kvSys->GetSymbolForStringCaseSensitive(&hCase, "ButtonSelectionChanged", true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xff000000u) | (hCase & 0x00ffffffu);
        *((u8*)kv + 3) = (u8)sym;
        *(u16*)((u8*)kv + 0x2a) = (u16)(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    typedef void (*PostFn)(GridButtonListPanel*, KVEvent*);
    (*(PostFn**)this)[0x1c0 / 8](this, kv);
}

} // namespace ClientColorAndGridList
