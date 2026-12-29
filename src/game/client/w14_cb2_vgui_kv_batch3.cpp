#include "tier0/platform.h"

extern "C"
{
    void KV_Clear_140473210(void* kv);
    bool KV_LoadFromFile_140473670(void* kv, void* fs, const char* name, const char* pathID, void* extra);
    void BaseLoadControl_1404A78C0(void* self, const char* res, const char* pathID, void* kv, void* overrides);
    void BuildApply_14048EB60(void* buildGroup, void* kv, void* overrides);

    extern void* g_pKeyValuesSystem_141F105C0;
    extern void* g_pFileSystem_14D40B390;
}

namespace ClientResPanelLoad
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
    u32      m_iKeyName;
    u32      m_pad04;
    void*    m_pSub;
    void*    m_pPeer;
    void*    m_pChain;
    u8       m_pad20[8];
    s8       m_iDataType;
    u8       m_pad29;
    u16      m_iKeySymHigh;
    u8       m_pad2c[4];
    KVEvent* m_pPeerNext;
    KVEvent* m_pSubHead;
};

static FORCEINLINE KVEvent* AllocKVEvent(const char* name)
{
    IKeyValuesSystem* kvSys = (IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0;
    KVEvent* kv = (KVEvent*)kvSys->AllocKeyValuesMemory(0x50);
    if (kv)
    {
        kv->m_iKeyName &= 0xff000000u;
        *((u8*)kv + 3) = 0;
        *(s32*)&kv->m_iDataType = 0;
        kv->m_pSubHead = nullptr;
        kv->m_pPeerNext = nullptr;
        *(void**)((u8*)kv + 0x40) = nullptr;
        kv->m_pSub = nullptr;
        kv->m_pPeer = nullptr;
        kv->m_pChain = nullptr;
        s32 hCase = -1;
        s32 sym = kvSys->GetSymbolForStringCaseSensitive(&hCase, name, true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xff000000u) | (hCase & 0x00ffffffu);
        *((u8*)kv + 3) = (u8)sym;
        kv->m_iKeySymHigh = (u16)(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    return kv;
}

struct ResPanel
{
    u8    m_pad00[0x3b8];
    void* m_p3b8;

    void LoadControlSettings(const char* res, const char* pathID, KVEvent* kv, KVEvent* overrides);
};

// @decomp va=0x140928ff0 symbol=?LoadControlSettings@ResPanel@ClientResPanelLoad@@QEAAXPEBD0PEAUKVEvent@2@1@Z status=cleaned name=ResPanel::LoadControlSettings subsys=client_entities
DECOMP_NOINLINE void ResPanel::LoadControlSettings(const char* res, const char* pathID, KVEvent* kv, KVEvent* overrides)
{
    m_p3b8 = nullptr;
    KVEvent* useKv = kv;
    if (!kv)
    {
        useKv = AllocKVEvent(res);
        void* fs = g_pFileSystem_14D40B390 ? (u8*)g_pFileSystem_14D40B390 + 8 : nullptr;
        if (KV_LoadFromFile_140473670(useKv, fs, res, pathID, nullptr) && overrides && overrides->m_pSubHead)
        {
            typedef void* (*GetBuildFn)(ResPanel*);
            void* bg = (*(GetBuildFn**)this)[0x7a0 / 8](this);
            BuildApply_14048EB60(bg, useKv, overrides);
        }
    }
    BaseLoadControl_1404A78C0(this, res, pathID, useKv, overrides);
    if (useKv != kv && useKv)
    {
        KV_Clear_140473210(useKv);
        ((IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0)->FreeKeyValuesMemory(useKv);
    }
}

} // namespace ClientResPanelLoad
