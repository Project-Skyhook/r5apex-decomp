// @decomp-flags /fp:precise
// Server game interface entity lookup and activation vfuncs.

#include <intrin.h>
#include "tier0/platform.h"

namespace AgW2BWorldServerIf
{
struct CBaseEntity
{
    u8 pad00[0x58];
    s16 m_nEdict;               // +0x58
    u8 pad5a[0x62a6];
    s32 m_nState6300;           // +0x6300
    u8 pad6304[0xb35];
    u8 m_bFlag6e39;             // +0x6e39
    u8 pad6e3a[0xa9e];
    void* m_pSub78d8;           // +0x78d8
};

struct EdictTable
{
    u8 pad00[0x3c040];
    CBaseEntity* m_ents[1];     // +0x3c040
};

struct CGlobalVarsBase
{
    u8 pad00[0x34];
    s32 m_nMaxClients;          // +0x34
    u8 pad38[0x40];
    EdictTable* m_pEdicts;      // +0x78
};

extern "C"
{
    extern CGlobalVarsBase* gpGlobals_14D4EC368;
    extern void* g_pMapObj_14D4EC360;
    extern void* g_pEngineServer_14D4EC388;
    extern char g_EmptyStr_141324120[];
    extern s32 g_bFlag_14D4ECC74;

    void ServerGameClientsDo_140D31060(void* ent, void* arg);
    s32 ServerGameDLLDo_140C61770(u32 val);
    void ServerGameEntsAlt_140E37010(void* sub);
    void ClientFinalize_140DD8BD0(CBaseEntity* ent);
    void ClientFinalizeSub_140DD93E0(CBaseEntity* ent);
    void ServerGameEntsAfter_140E3F020();
}

static __forceinline void* EdictToEntity(s16 idx)
{
    return (idx == -1) ? nullptr : gpGlobals_14D4EC368->m_pEdicts->m_ents[idx];
}

static __forceinline CBaseEntity* GetPlayerByIndex(s32 idx)
{
    if (idx <= 0 || idx > gpGlobals_14D4EC368->m_nMaxClients)
        return nullptr;
    return static_cast<CBaseEntity*>(EdictToEntity(static_cast<s16>(idx)));
}

typedef bool (*FnBool)(void*);
typedef bool (*FnBoolInt)(void*, s32);
typedef void (*FnVoid)(void*);
typedef void (*FnVoidInt)(void*, s32);
typedef void* (*FnPtrInt)(void*, s32);
typedef const char* (*FnStrPtr)(void*, void*);

// @decomp va=0x140d5f330 size=86 symbol=CServerGameClients_vfunc_6_140D5F330 status=cleaned name=CServerGameClients::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameClients_vfunc_6_140D5F330(void* self, s16 edictIdx, void* arg3)
{
    void* ent = EdictToEntity(edictIdx);
    if (!ent || !reinterpret_cast<FnBool>((*reinterpret_cast<void***>(ent))[0x2e8 / 8])(ent))
        ent = nullptr;
    ServerGameClientsDo_140D31060(ent, arg3);
}

// @decomp va=0x140d56d10 size=94 symbol=CServerGameDLL_vfunc_32_140D56D10 status=cleaned name=CServerGameDLL::vfunc_32 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameDLL_vfunc_32_140D56D10(void* self, s16 edictIdx)
{
    u8* ent = reinterpret_cast<u8*>(EdictToEntity(edictIdx));
    if (!ent)
        return -1;
    if (!reinterpret_cast<FnBool>((*reinterpret_cast<void***>(ent))[0x2e8 / 8])(ent))
        return -2;
    return ServerGameDLLDo_140C61770(*reinterpret_cast<u32*>(ent + 0x634c));
}

// @decomp va=0x140d5ae40 size=99 symbol=CServerGameEnts_vfunc_7_140D5AE40 status=cleaned name=CServerGameEnts::vfunc_7 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* CServerGameEnts_vfunc_7_140D5AE40(void* self, s16 edictIdx)
{
    u8* ent = reinterpret_cast<u8*>(EdictToEntity(edictIdx));
    s32 modelIdx = *reinterpret_cast<s16*>(ent + 0xde);
    if (modelIdx > 0)
    {
        void* p = reinterpret_cast<FnPtrInt>((*reinterpret_cast<void***>(g_pMapObj_14D4EC360))[0x08 / 8])(g_pMapObj_14D4EC360, modelIdx);
        if (!p)
            return g_EmptyStr_141324120;
        return reinterpret_cast<FnStrPtr>((*reinterpret_cast<void***>(g_pMapObj_14D4EC360))[0x18 / 8])(g_pMapObj_14D4EC360, p);
    }
    return g_EmptyStr_141324120;
}

// @decomp va=0x140d5ea00 size=111 symbol=CServerGameEnts_vfunc_22_140D5EA00 status=cleaned name=CServerGameEnts::vfunc_22 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameEnts_vfunc_22_140D5EA00(void* self, s16 edictIdx)
{
    u8* ent = reinterpret_cast<u8*>(gpGlobals_14D4EC368->m_pEdicts->m_ents[edictIdx]);
    if (!ent)
        return;
    if ((*reinterpret_cast<u8*>(ent + 0x230) & 1) != 0)
        return;
    if (g_bFlag_14D4ECC74 != 0)
    {
        ServerGameEntsAlt_140E37010(ent + 0x40);
        return;
    }
    *reinterpret_cast<u32*>(ent + 0x230) |= 1;
    void** vt = *reinterpret_cast<void***>(ent);
    reinterpret_cast<FnVoid>(vt[0x430 / 8])(ent);
    reinterpret_cast<FnVoidInt>((*reinterpret_cast<void***>(ent))[0x08 / 8])(ent, 1);
}

// @decomp va=0x140d5bfb0 size=208 symbol=CServerGameEnts_vfunc_12_140D5BFB0 status=cleaned name=CServerGameEnts::vfunc_12 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameEnts_vfunc_12_140D5BFB0(void* self)
{
    for (s32 i = 1; i <= gpGlobals_14D4EC368->m_nMaxClients; ++i)
    {
        CBaseEntity* ent = GetPlayerByIndex(i);
        if (!ent || ent->m_nState6300 == 2)
            continue;
        if (!reinterpret_cast<FnBoolInt>((*reinterpret_cast<void***>(g_pEngineServer_14D4EC388))[0x208 / 8])(
                g_pEngineServer_14D4EC388, ent->m_nEdict - 1))
            continue;
        if (!ent->m_bFlag6e39)
            continue;
        if (reinterpret_cast<FnBoolInt>((*reinterpret_cast<void***>(g_pEngineServer_14D4EC388))[0x1f0 / 8])(
                g_pEngineServer_14D4EC388, ent->m_nEdict - 1))
            continue;
        ClientFinalize_140DD8BD0(ent);
        if (ent->m_pSub78d8)
            ClientFinalizeSub_140DD93E0(ent);
    }
    ServerGameEntsAfter_140E3F020();
}

} // namespace AgW2BWorldServerIf
