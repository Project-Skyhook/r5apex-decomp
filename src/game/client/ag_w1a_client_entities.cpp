// Client entities: verified entity accessors, UI handlers, and constructors (16-199B).
#include "tier0/platform.h"

namespace AgW1aClientEntities
{

struct CGlobalVarsFloat
{
    u8 m_pad00[0x10];
    float m_flCurTime; // +0x10
};

struct ClientEntVtbl
{
    u8 m_pad00[0x550];
    void* (*GetBasePlayer)(void* self); // +0x550
};

struct ClientEnt
{
    ClientEntVtbl* vtbl;
    u8 m_pad08[0x150];
    float m_vecViewOrigin[3]; // +0x158
    u8 m_pad164[0x191E];
    u8 m_bUseFlag;            // +0x1A82
    u8 m_pad1A83[0x705];
    float m_angLocalView[3];  // +0x2188
    u8 m_pad2194[0xDB4];
    u32 m_nMoveFlags;         // +0x2F48
};

struct EntHandleEntry
{
    ClientEnt* m_pEnt;
    u32 m_nSerial;
    u8 m_pad[0x14];
};

struct TriggerMove
{
    u8 m_pad00[0x94];
    u32 m_fFlags; // +0x94
};

struct EntVarBase
{
    u8 m_pad00[0x98];
    u32 m_nFlags;          // +0x98
    u8 m_pad9C[0x21A4];
    u8* m_pNetData;        // +0x2240
    u8 m_pad2248[0x3F0];
    u8 m_data2638[0x0C];   // +0x2638
    u8 m_data2644[0x0C];   // +0x2644
    u8 m_data2650[0x0C];   // +0x2650
    u8 m_data265C[0x0C];   // +0x265C
};

struct PersSysVtbl
{
    u8 m_pad00[0xAC8];
    bool (*IsReady)(void* self, s32 idx);                                     // +0xAC8
    bool (*FindVar)(void* self, s32 idx, const char* name, void** outHandle); // +0xAD0
    s32 (*GetVarType)(void* self, s32 idx, void* handle);                     // +0xAD8
    void* m_padAE0;
    s32 (*GetInt)(void* self, s32 idx, void* handle);                         // +0xAE8
};

struct PersSys
{
    PersSysVtbl* vtbl;
};

struct MoveEnt
{
    u8 m_pad00[0x98];
    u32 m_nFlags; // +0x98
};

struct GameMovement
{
    u8 m_pad00[0x08];
    MoveEnt* m_pPlayer; // +0x08
};

struct ParticleSysV97
{
    u8 m_pad00[0x3EC];
    u32 m_fFlags;   // +0x3EC
    u8 m_pad3F0[0x61B];
    bool m_bFlagA0B; // +0xA0B
};

struct BitEnt394
{
    u8 m_pad00[0x394];
    u32 m_fFlags;   // +0x394
    u8 m_pad398[0x398];
    u8 m_bFlag730;  // +0x730
};

struct RopeItem
{
    u8 m_pad00[0x408];
    s32 m_nFlag; // +0x408
    s32 m_nPad;
};

struct RopeMgr
{
    void* m_pVtbl;     // +0x00
    RopeItem* m_pData; // +0x08
    u8 m_pad10[0x10];
    s32 m_nCount;      // +0x20
};

struct Ent62BBaseVtbl
{
    u8 m_pad00[0x3A0];
    void (*SetNextThink)(void* self, float time); // +0x3A0
};

struct Ent62B
{
    u8 m_pad00[0xA4];
    float m_flA4;    // +0xA4
    u8 m_padA8[0x2CC];
    u32 m_nFlags374; // +0x374
    u8 m_pad378[0x696];
    u8 m_bA0E;       // +0xA0E
};

struct MsgCharNode
{
    MsgCharNode* m_pNext; // +0x00
    u8 m_pad08[0x1C];
    float m_flTime;       // +0x24
    s32 m_nId;            // +0x28
};

struct MsgCharsInner
{
    u8 m_pad00[0xC280];
    MsgCharNode* m_pHead; // +0xC280
};

struct MsgChars
{
    u8 m_pad00[0x08];
    MsgCharsInner* m_pInner; // +0x08
};

struct PlayerV91
{
    u8 m_pad00[0x194];
    u8 m_b194;   // +0x194
    u8 m_pad195[0x38FD];
    u8 m_b3A92;  // +0x3A92
};

struct ShadowSysVtbl
{
    u8 m_pad00[0x180];
    void* (*GetA)(void* self);
    u8 m_pad188[0x68];
    void (*GetSize)(void* self, s32* w, s32* h, void* ctx);
};

struct ShadowSys
{
    ShadowSysVtbl* vtbl;
};

struct KvAllocVtbl
{
    u8 m_pad00[0x08];
    void* (*Alloc)(void* self, size_t size);
};

struct KvAlloc
{
    KvAllocVtbl* vtbl;
};

struct UrlBtn131Vtbl
{
    u8 m_pad00[0x380];
    void (*OnKey380)(void* self, s32 code);  // +0x380
    u8 m_pad388[0x540];
    void (*SetFlag)(void* self, bool state); // +0x8C8
};

struct UrlBtn131
{
    UrlBtn131Vtbl* vtbl;
    u8 m_pad08[0x316];
    u16 m_nFlags; // +0x31E
};

struct Ent84FVtbl
{
    u8 m_pad00[0x488];
    s32 (*GetMask)(void* self); // +0x488
};

struct Ent84F
{
    Ent84FVtbl* vtbl;
};

struct CShadowMgrVtbl
{
    u8 m_pad00[0xE8];
    u8* (*GetInfo)(void* self); // +0xE8
};

struct CShadowMgr
{
    CShadowMgrVtbl* vtbl;
};

extern "C" u32 g_hEntB_141732B04;
extern "C" EntHandleEntry g_EntList_141F33F58[];
extern "C" u32 g_nEntFieldBase_1423864AC;
extern "C" u32 g_nEntFieldOffA_142387D60;
extern "C" u32 g_nEntFieldOffB_142387E38;
extern "C" PersSys* g_pPersSys_14D415040;
extern "C" CGlobalVarsFloat* g_pGlobals_14171F448;
extern "C" ShadowSys* g_pShadowSys_14D40B378;
extern "C" KvAlloc g_KvAlloc_141F105C0;
extern "C" CShadowMgr* g_pVGuiInput_14D40B320;
extern "C" u8 g_ShadowTable_164734D20[];
extern "C" void* g_pEngineClient_14D415040;
extern "C" u8 g_ImpactTable_1681A1398[];
extern "C" void* g_pSleepFn_1412968F8;
extern "C" u8 g_bStateA_1655B9606;
extern "C" u8 g_bStateB_1655B9607;
extern "C" u8 g_bStateC_1655B9608;
extern "C" u64 g_nTick_1655B9610;
extern "C" void* g_Vt_1413F4520;
extern "C" void* g_Vt_1413FEF18;
extern "C" void* g_Vt_1413FCB30;
extern "C" void* g_Vt_1413FFCB0;
extern "C" void* g_Vt_1413F1FF0;

extern "C" s32 EntVar_GetKind_14066D190(EntVarBase* ent);
extern "C" void Error(const char* fmt, ...);
extern "C" void Sub_1407C17F0(void* base, float time, bool flag);
extern "C" s32 Player_GetState_140672250(PlayerV91* self, s32 arg);
extern "C" void* Kv_InitInt_140472FB0(void* mem, const char* name, const char* key, s32 val);
extern "C" void Panel_PostMsg_1404C4FB0(void* self, void* kv);
extern "C" void Sub_1408AEEC0(void* self, void* a, void* b, s32 mask, void* self2, s32 flag, void* out);
extern "C" void Impact_Reparse_1406E8B00(s32 idx, void* entry);
extern "C" void BaseCtor_1406161B0(void* self);
extern "C" void Sub_14090D200(void* vec, s32 idx);
extern "C" void Sub_140B18DF0(void* item, s32 a, bool b, s32 c, u8 d);
extern "C" void Shared_Vfunc_1405EC2D0(void* self);

static DECOMP_FORCEINLINE ClientEnt* ResolveEntHandle(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    EntHandleEntry* entry = &g_EntList_141F33F58[handle & 0xFFFFu];
    if (entry->m_nSerial == (handle >> 16))
        return entry->m_pEnt;
    return nullptr;
}

} // namespace AgW1aClientEntities

using namespace AgW1aClientEntities;

// @decomp va=0x14071b700 symbol=CPrediction_GetViewOrigin_14071B700 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_GetViewOrigin_14071B700(void*, float* out)
{
    ClientEnt* player = ResolveEntHandle(g_hEntB_141732B04);
    if (!player)
    {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        return;
    }
    out[0] = player->m_vecViewOrigin[0];
    out[1] = player->m_vecViewOrigin[1];
    out[2] = player->m_vecViewOrigin[2];
}

// @decomp va=0x14071b950 symbol=CPrediction_GetLocalViewAngles_14071B950 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CPrediction_GetLocalViewAngles_14071B950(void*, float* out)
{
    ClientEnt* player = ResolveEntHandle(g_hEntB_141732B04);
    if (!player)
    {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        return;
    }
    out[0] = player->m_angLocalView[0];
    out[1] = player->m_angLocalView[1];
    out[2] = player->m_angLocalView[2];
}

// @decomp va=0x1408a5680 symbol=TriggerMove_Enable_1408A5680 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void TriggerMove_Enable_1408A5680(TriggerMove* self, ClientEnt* ent)
{
    if (!ent)
        return;
    ClientEnt* player = static_cast<ClientEnt*>(ent->vtbl->GetBasePlayer(ent));
    if (!player)
        return;
    u32* pFlags = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x94);
    bool b11 = (*pFlags >> 11) & 1;
    if (b11)
        player->m_nMoveFlags |= 4;
    bool b12 = (*pFlags >> 12) & 1;
    if (b12)
        player->m_nMoveFlags |= 0x8000;
    bool b7 = (*pFlags >> 7) & 1;
    if (b7)
        player->m_bUseFlag = 0;
}

// @decomp va=0x1408a56f0 symbol=TriggerMove_Disable_1408A56F0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void TriggerMove_Disable_1408A56F0(TriggerMove* self, ClientEnt* ent)
{
    if (!ent)
        return;
    ClientEnt* player = static_cast<ClientEnt*>(ent->vtbl->GetBasePlayer(ent));
    if (!player)
        return;
    u32* pFlags = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x94);
    bool b11 = (*pFlags >> 11) & 1;
    if (b11)
        player->m_nMoveFlags &= ~4u;
    bool b12 = (*pFlags >> 12) & 1;
    if (b12)
        player->m_nMoveFlags &= ~0x8000u;
    bool b7 = (*pFlags >> 7) & 1;
    if (b7)
        player->m_bUseFlag = 1;
}

// @decomp va=0x14086bc40 symbol=EntVar_GetFieldPtrA_14086BC40 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* EntVar_GetFieldPtrA_14086BC40(EntVarBase* ent)
{
    s32 kind = EntVar_GetKind_14066D190(ent);
    if ((kind & ~5) == 0 && kind != 1)
    {
        bool b = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(ent) + 0x98) >> 1) & 1;
        if (b)
            return ent->m_data2650;
        return ent->m_data2638;
    }
    return ent->m_pNetData + g_nEntFieldOffA_142387D60 + g_nEntFieldBase_1423864AC;
}

// @decomp va=0x14086bca0 symbol=EntVar_GetFieldPtrB_14086BCA0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* EntVar_GetFieldPtrB_14086BCA0(EntVarBase* ent)
{
    s32 kind = EntVar_GetKind_14066D190(ent);
    if ((kind & ~5) == 0 && kind != 1)
    {
        bool b = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(ent) + 0x98) >> 1) & 1;
        if (b)
            return ent->m_data265C;
        return ent->m_data2644;
    }
    return ent->m_pNetData + g_nEntFieldOffB_142387E38 + g_nEntFieldBase_1423864AC;
}

// @decomp va=0x1408ce4a0 symbol=Pers_GetGen_1408CE4A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Pers_GetGen_1408CE4A0(void*)
{
    if (!g_pPersSys_14D415040->vtbl->IsReady(g_pPersSys_14D415040, 0))
        return 0;

    void* handle;
    if (!g_pPersSys_14D415040->vtbl->FindVar(g_pPersSys_14D415040, 0, "gen", &handle))
    {
        Error("Couldn't find persistent var \"gen\"\n");
        return 0;
    }
    if (g_pPersSys_14D415040->vtbl->GetVarType(g_pPersSys_14D415040, 0, handle) != 1)
    {
        Error("Persistent var \"gen\" is not an int\n");
        return 0;
    }
    s32 val = g_pPersSys_14D415040->vtbl->GetInt(g_pPersSys_14D415040, 0, handle);
    return val < 0 ? 0 : val;
}

// @decomp va=0x1408ce550 symbol=Pers_GetCurrentRank_1408CE550 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Pers_GetCurrentRank_1408CE550(void*)
{
    if (!g_pPersSys_14D415040->vtbl->IsReady(g_pPersSys_14D415040, 0))
        return 0;

    void* handle;
    if (!g_pPersSys_14D415040->vtbl->FindVar(g_pPersSys_14D415040, 0, "ranked.currentRank", &handle))
    {
        Error("Couldn't find persistent var \"ranked.currentRank\"\n");
        return 0;
    }
    if (g_pPersSys_14D415040->vtbl->GetVarType(g_pPersSys_14D415040, 0, handle) != 1)
    {
        Error("Persistent var \"ranked.currentRank\" is not an int\n");
        return 0;
    }
    s32 val = g_pPersSys_14D415040->vtbl->GetInt(g_pPersSys_14D415040, 0, handle);
    return val < 0 ? 0 : val;
}

// @decomp va=0x1408060b0 symbol=CGameMovement_StartTrackPredictionErrors_1408060B0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameMovement_StartTrackPredictionErrors_1408060B0(GameMovement* self, MoveEnt* player)
{
    bool b = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(player) + 0x98) >> 7) & 1;
    if (!b)
        self->m_pPlayer = player;
}

// @decomp va=0x1406437c0 symbol=CParticleSystem_Vfunc97_1406437C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool CParticleSystem_Vfunc97_1406437C0(ParticleSysV97* self)
{
    bool b = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x3EC) >> 14) & 1;
    if (b)
        return true;
    return self->m_bFlagA0B;
}

// @decomp va=0x1406258b0 symbol=BitEnt_Check_1406258B0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool BitEnt_Check_1406258B0(BitEnt394* self)
{
    bool b = (*reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x394) >> 10) & 1;
    if (b)
        return true;
    return self->m_bFlag730 != 0;
}

// @decomp va=0x1406be9c0 symbol=CRopeManager_Vfunc1_1406BE9C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CRopeManager_Vfunc1_1406BE9C0(RopeMgr* self)
{
    s32 count = self->m_nCount;
    for (s32 i = 0; i < count; ++i)
        self->m_pData[i].m_nFlag = 0;
    self->m_nCount = 0;
}

// @decomp va=0x14062b8a0 symbol=Shared_Vfunc_14062B8A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Shared_Vfunc_14062B8A0(Ent62B* self)
{
    if (self->m_bA0E)
    {
        bool b = (self->m_nFlags374 >> 2) & 1;
        if (!b)
        {
            Sub_1407C17F0(reinterpret_cast<u8*>(self) - 0x20, self->m_flA4, true);
            return;
        }
    }
    u8* base = reinterpret_cast<u8*>(self) - 0x20;
    reinterpret_cast<Ent62BBaseVtbl**>(base)[0]->SetNextThink(base, -1.0f);
}

// @decomp va=0x14074eb60 symbol=CMessageChars_Vfunc6_14074EB60 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CMessageChars_Vfunc6_14074EB60(MsgChars* self, s32 id)
{
    MsgCharNode* n = self->m_pInner->m_pHead;
    if (!n)
        return;
    CGlobalVarsFloat* globals = g_pGlobals_14171F448;
    const float kOffset = 1000.0f;
    do
    {
        if (n->m_nId == id)
            n->m_flTime = globals->m_flCurTime - kOffset;
        n = n->m_pNext;
    } while (n);
}

// @decomp va=0x140681300 symbol=CPlayer_Vfunc91_140681300 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool CPlayer_Vfunc91_140681300(PlayerV91* self)
{
    if (!self->m_b3A92)
        return true;
    if (self->m_b194)
        return true;
    return Player_GetState_140672250(self, 0) == 2;
}

// @decomp va=0x140634760 symbol=Shadow_QuerySize_140634760 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Shadow_QuerySize_140634760(void*)
{
    void* ctx = g_pShadowSys_14D40B378->vtbl->GetA(g_pShadowSys_14D40B378);
    s32 w = 0;
    s32 h = 0;
    g_pShadowSys_14D40B378->vtbl->GetSize(g_pShadowSys_14D40B378, &w, &h, ctx);
}

// @decomp va=0x1409263e0 symbol=URLButton_Vfunc131_1409263E0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_Vfunc131_1409263E0(UrlBtn131* self, s32 code)
{
    bool bit5 = (self->m_nFlags >> 5) & 1;
    if (bit5 && (code == 0x40 || code == 0x41))
    {
        self->vtbl->SetFlag(self, true);
        self->vtbl->OnKey380(self, 0x6C);
    }
    else
    {
        void* mem = g_KvAlloc_141F105C0.vtbl->Alloc(&g_KvAlloc_141F105C0, 0x50);
        void* kv = mem ? Kv_InitInt_140472FB0(mem, "KeyCodeReleased", "code", code) : nullptr;
        Panel_PostMsg_1404C4FB0(self, kv);
    }
    self->m_nFlags &= ~0x20u;
    self->vtbl->SetFlag(self, false);
}

// @decomp va=0x14084f5f0 symbol=Ent84F_Check_14084F5F0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool Ent84F_Check_14084F5F0(Ent84F* self, u8* arg)
{
    if (arg[0x38])
        return false;
    u8 out[0x180];
    Sub_1408AEEC0(self, arg + 0x10, arg + 0x10, self->vtbl->GetMask(self), self, 8, out);
    return out[0x39] == 0;
}

// @decomp va=0x1405d2730 symbol=CClientShadowMgr_Vfunc24_1405D2730 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* CClientShadowMgr_Vfunc24_1405D2730(u8* self)
{
    u8* info = g_pVGuiInput_14D40B320->vtbl->GetInfo(g_pVGuiInput_14D40B320);
    bool b = (*reinterpret_cast<u32*>(info + 0x14) >> 0x19) & 1;
    if (b && self[0x290])
    {
        s64 idx = *reinterpret_cast<u32*>(self + 8) & 0xF;
        return *reinterpret_cast<void**>(g_ShadowTable_164734D20 + idx * 0x8028);
    }
    return nullptr;
}

// @decomp va=0x1406e9a20 symbol=FxImpactReparse_1406E9A20 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void FxImpactReparse_1406E9A20()
{
    typedef void (*Fn)(void*, const char*, u8);
    reinterpret_cast<Fn>((*reinterpret_cast<void***>(g_pEngineClient_14D415040))[0xB0 / 8])(
        g_pEngineClient_14D415040, "fx_impact_reparse_server", 1);
    u8* entry = g_ImpactTable_1681A1398;
    for (s32 i = 0; i != 0x100; ++i, entry += 0x3EF8)
    {
        if (entry[0])
            Impact_Reparse_1406E8B00(i, entry);
    }
}

// @decomp va=0x1407387c0 symbol=Shared_Vfunc_1407387C0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Shared_Vfunc_1407387C0(u8* self, void* a, void* b)
{
    typedef void (*Fn)(void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self + 0x718);
    if (fn)
        fn(self + *reinterpret_cast<s32*>(self + 0x720), a, b);
}

// @decomp va=0x1405c2810 symbol=CHLClient_Vfunc126_1405C2810 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Vfunc126_1405C2810(void*, u8 val)
{
    u8 prev = g_bStateC_1655B9608;
    g_bStateB_1655B9607 = val;
    u8 next = (g_bStateA_1655B9606 || val) ? 1 : 0;
    g_bStateC_1655B9608 = next;
    if (next != prev)
    {
        typedef void (*SleepFn)(s32);
        u64 end = g_nTick_1655B9610 + 4;
        while (g_nTick_1655B9610 < end)
            reinterpret_cast<SleepFn>(g_pSleepFn_1412968F8)(1);
    }
}

// @decomp va=0x1406e6e20 symbol=Ent6E6_Ctor_1406E6E20 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ent6E6_Ctor_1406E6E20(u8* self)
{
    BaseCtor_1406161B0(self);
    *reinterpret_cast<void***>(self) = &g_Vt_1413F4520;
    *reinterpret_cast<void***>(self + 0x10) = &g_Vt_1413FEF18;
    *reinterpret_cast<void***>(self + 0x18) = &g_Vt_1413FCB30;
    *reinterpret_cast<void***>(self + 0x20) = &g_Vt_1413FFCB0;
    *reinterpret_cast<void***>(self + 0x28) = &g_Vt_1413F1FF0;
    *reinterpret_cast<s32*>(self + 0xA00) = -1;
    s64* arr = reinterpret_cast<s64*>(self + 0xE04);
    for (s32 i = 0; i < 0x10 * 8; ++i)
        arr[i] = -1;
    return self;
}

// @decomp va=0x140680a10 symbol=C_Player_Vfunc73_140680A10 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Player_Vfunc73_140680A10(u8* self)
{
    s32 count = *reinterpret_cast<s32*>(self + 0x848);
    for (s32 i = count - 1; i >= 0; --i)
    {
        u8* arr = *reinterpret_cast<u8**>(self + 0x830);
        u8* item = *reinterpret_cast<u8**>(arr + static_cast<s64>(i) * 0x28 + 0x20);
        Sub_14090D200(self + 0x830, i);
        *reinterpret_cast<s32*>(item + 0x7B0) = -1;
        Sub_140B18DF0(item, 0, true, 0, 0);
        item[0x7A0] |= 0x20;
    }
    Shared_Vfunc_1405EC2D0(self);
}
