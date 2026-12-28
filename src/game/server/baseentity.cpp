// Server-side entity, precaching, scripting, and world utility functions.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct IP4
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0;
    virtual bool OpenFileForAdd(const char* filename) = 0;    // +0xa8
    virtual bool OpenFileForEdit(const char* filename) = 0;   // +0xb0
    virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0;
    virtual void v1b() = 0; virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0;
    virtual void v1f() = 0; virtual void v20() = 0;
    virtual bool IsFileInPerforce(const char* filename) = 0;  // +0x108
};

struct CP4File
{
    void* vtable;               // +0x00
    char* m_pBuffer;            // +0x08
    s64 m_nAllocationCount;     // +0x10
    s64 m_nGrowSize;            // +0x18
    s64 m_nLength;              // +0x20
};

struct IResourcePrecacher
{
    virtual void Cache(s32 type, const char* name, bool bPrecache, void* extra) = 0; // +0x00
};

struct C_TraceFilterSimple
{
    void* vtable;               // +0x00
    void* pad_08;               // +0x08
    void* m_pPassEnt;           // +0x10
    void* m_pExtraShouldHit;    // +0x18
    s32 m_collisionGroup;       // +0x20
};

struct ServerEdictArray
{
    u8 pad_00[0x3c040];
    void* m_pEntities[1];       // +0x3c040
};

struct CGlobalVarsServer
{
    f64 realtime;               // +0x00
    u8 pad_08[8];
    f32 curtime;                // +0x10
    u8 pad_14[0x28];
    s32 gameMode;               // +0x3c
    u8 pad_40[0x38];
    ServerEdictArray* m_pEdicts;// +0x78
};

struct ConVarFloat
{
    u8 pad_00[0x68];
    f32 m_fValue;               // +0x68
};

struct CBreakParser
{
    u8 pad_00[8];
    s32 m_nSkin;                // +0x08
    s32 m_nHealth;              // +0x0c
    u8 m_bParsedEntry;          // +0x10
};

struct CBreakableChunk
{
    Vector m_vOrigin;           // +0x00
    char m_szName[0x200];       // +0x0c
    char m_szPlacement[0x200];  // +0x20c
    f32 m_flFadeTime;           // +0x40c
    u32 m_uFadePad;             // +0x410
    f32 m_flScale;              // +0x414
    s32 m_nHealth;              // +0x418
    s32 m_nSkin;                // +0x41c
    u16 m_uFlags;               // +0x420
    u8 m_uByteFlag;             // +0x422
    u8 pad_423;
    s32 m_nExtra;               // +0x424
};

struct SQRefCounted
{
    virtual void v0() = 0;
    virtual void Release() = 0; // +0x08
    s32 refCount;               // +0x08
};

struct SQObject
{
    u32 type;                   // +0x00
    u32 pad_04;
    union
    {
        f32 fVal;
        s32 iVal;
        void* pVal;
        SQRefCounted* pRef;
    };                          // +0x08
};

struct SQUserDataHeader
{
    u8 pad_00[0x58];
    u64 typeTag;                // +0x58
    u8 payload[8];              // +0x60
};

struct SQSharedState
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[8];
    s32 m_nErrorFlag;           // +0x4438
};

struct HSQUIRRELVM
{
    u8 pad_00[0x58];
    SQObject* m_pStackBase;     // +0x58
    SQSharedState* m_pShared;   // +0x60
};

struct CServerEntity_Minimal
{
    u8 pad_00[0x58];
    u16 m_nEntIndex;            // +0x58
};

struct CScriptNetData_Global
{
    u8 pad_00[0xbe0];
    s32 m_Values[1];
};

struct CScriptNetData_PlayerGlobal
{
    u8 pad_00[0xba8];
    s32 m_Values[1];
};

struct CScriptNetData_PlayerExclusive
{
    u8 pad_00[0xba0];
    s32 m_Values[1];
};

struct CScriptNetData_TitanSoul
{
    u8 pad_00[0xb60];
    s32 m_Values[1];
};

struct CScriptNetData_DeathBox
{
    u8 pad_00[0xb3c];
    s32 m_Values[1];
};

struct IEntitySaveUtilsTarget
{
    virtual void v0() = 0;
    virtual void OnEntityChanged(void* a, void* b) = 0; // +0x08
};

struct CEntitySaveUtils
{
    void* vtable;
    IEntitySaveUtilsTarget* m_pTarget; // +0x08
};

struct IRopeDelegate
{
    virtual void GetNodePosition(void* a, void* b, Vector* outPos) = 0; // +0x00
};

struct CRopePhysics
{
    void* vtable;
    IRopeDelegate* m_pDelegate; // +0x08
};

struct CPhysBox
{
    u8 pad_00[0xc28];
    Vector m_vCenter;           // +0xc28
};

struct IRestoreStream
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0;
    virtual u32 ReadInt() = 0;  // +0x70
};

struct ISaveRestoreAllocator
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void ReleaseBlock(void* pBlock) = 0; // +0x48
};

struct CEntitySaveRestoreBlockHandler
{
    void* vtable;
    u8 pad_08[8];
    void* m_pBlock;             // +0x10
};

struct CTriggerHurt
{
    u8 pad_00[0x38];
    void* m_pfnThink;           // +0x38
};

struct CTriggerProximity
{
    u8 pad_00[0xcf0];
    f32 m_flRadius;             // +0xcf0
};

struct CWaterLODControl
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void BaseSpawn() = 0; // +0xc0

    u8 pad_08[0x320];
    u8 m_CollisionProp[8];        // +0x328
};

struct CPropDynamicCheck
{
    u8 pad_00[0x78];
    const char* m_pszClassname; // +0x78
};

struct IStringPoolServer
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual s32 FindOrAddString(const char* str) = 0; // +0x10
};

struct CLinkedNode
{
    u8 pad_00[0x28];
    CLinkedNode* next;          // +0x28
};

struct CDebounceSettings
{
    u8 pad_00[0x224];
    f32 m_flDebounce;           // +0x224
};

struct CSimpleTimer
{
    u8 pad_00[0x10];
    f32 m_flExpireTime;         // +0x10
    u8 pad_14[0x10];
    u8 m_bActive;               // +0x24
};

extern "C" IP4* g_pP4;
extern "C" CGlobalVarsServer* g_pGlobalsServer;
extern "C" ConVarFloat* g_pTickIntervalConVarMode3;
extern "C" ConVarFloat* g_pTickIntervalConVarDefault;
extern "C" Vector g_vecBreakDefaultOrigin;
extern "C" s32 g_nMaxDefinedXPLevel;
extern "C" s32 g_LevelXPTable[1002];
extern "C" Vector g_MilesWavDefaultA;
extern "C" Vector g_MilesWavDefaultB;
extern "C" ISaveRestoreAllocator* g_pSaveRestoreAllocator;
extern "C" IStringPoolServer* g_pServerStringPool;

extern "C" bool StandardFilterRules(void* pHandleEntity, void* pPassEnt, void* pExtra, s32 contentsMask, s32 collisionGroup);
extern "C" void MilesRegisterChunkA(void* ctx, Vector* v);
extern "C" void MilesRegisterChunkB(void* ctx, Vector* v);
extern "C" void Script_RaiseError(const char* fmt, ...);
extern "C" void DebugOverlay_ScreenTextWithColor(f32 x, f32 y, const char* text, void* pColor);
extern "C" void DebugOverlay_ScreenText(f32 x, f32 y, const char* text, s32 r, s32 g, s32 b);
extern "C" void SQ_ReportScriptError(void* pHandler, HSQUIRRELVM* v);
extern "C" void SQVM_PrintObjVal(HSQUIRRELVM* v, SQObject* obj, SQObject* outStr);
extern "C" void SQVM_RaiseError(HSQUIRRELVM* v, const char* fmt, const char* expected, const char* got);
extern "C" void CTriggerHurt_RadiationThink();
extern "C" void CBaseEntity_SetNextThink(CTriggerHurt* self, f32 thinkTime, const char* context);
extern "C" void CTriggerProximity_BaseSpawn(CTriggerProximity* self);
extern "C" void CCollisionProperty_SetSolid(void* collProp, s32 solidType);
extern "C" bool StringEqualCaseInsensitive(const char* a, const char* b);

// @decomp va=0x140c95750 symbol=CP4File_Edit status=cleaned name=CP4File::Edit subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CP4File_Edit(CP4File* self)
{
    const char* name = "";
    if (self->m_nLength)
        name = self->m_pBuffer;
    return g_pP4->OpenFileForEdit(name);
}

// @decomp va=0x140c95780 symbol=CP4File_Add status=cleaned name=CP4File::Add subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CP4File_Add(CP4File* self)
{
    const char* name = "";
    if (self->m_nLength)
        name = self->m_pBuffer;
    return g_pP4->OpenFileForAdd(name);
}

// @decomp va=0x140c957b0 symbol=CP4File_IsFileInPerforce status=cleaned name=CP4File::IsFileInPerforce subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CP4File_IsFileInPerforce(CP4File* self)
{
    const char* name = "";
    if (self->m_nLength)
        name = self->m_pBuffer;
    return g_pP4->IsFileInPerforce(name);
}

// @decomp va=0x140c0c640 symbol=ResourcePrecacher_Cache_PrecacheLocatorTarget_WriteZ status=cleaned name=ResourcePrecacher_Cache_PrecacheLocatorTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResourcePrecacher_Cache_PrecacheLocatorTarget_WriteZ(IResourcePrecacher* precacher, bool bPrecache)
{
    precacher->Cache(0, "engine/writez", bPrecache, NULL);
}

// @decomp va=0x140c0c720 symbol=ResourcePrecacher_Cache_PrecacheLocatorTarget_ArrowDown status=cleaned name=ResourcePrecacher_Cache_PrecacheLocatorTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResourcePrecacher_Cache_PrecacheLocatorTarget_ArrowDown(IResourcePrecacher* precacher, bool bPrecache)
{
    precacher->Cache(0, "vgui/hud/icon_arrow_down", bPrecache, NULL);
}

// @decomp va=0x140c0c750 symbol=ResourcePrecacher_Cache_PhysFrictionEffect status=cleaned name=ResourcePrecacher_Cache_PhysFrictionEffect subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResourcePrecacher_Cache_PhysFrictionEffect(IResourcePrecacher* precacher, bool bPrecache)
{
    precacher->Cache(2, "impact_physics_dust", bPrecache, NULL);
    precacher->Cache(2, "impact_physics_sparks", bPrecache, NULL);
}

// @decomp va=0x140c0c6a0 symbol=ResourcePrecacher_Cache_FX_Splash status=cleaned name=ResourcePrecacher_Cache_FX_Splash subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResourcePrecacher_Cache_FX_Splash(IResourcePrecacher* precacher, bool bPrecache)
{
    precacher->Cache(2, "water_splash_01", bPrecache, NULL);
    precacher->Cache(2, "water_splash_02", bPrecache, NULL);
    precacher->Cache(2, "water_splash_03", bPrecache, NULL);
}

// @decomp va=0x140c0c610 symbol=ResourcePrecacher_Cache_BreakSurfGlass status=cleaned name=ResourcePrecacher_Cache_BreakSurfGlass subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResourcePrecacher_Cache_BreakSurfGlass(IResourcePrecacher* precacher, bool bPrecache)
{
    precacher->Cache(2, "func_breaksurf_glass", bPrecache, NULL);
}

// @decomp va=0x140c0c670 symbol=ResourcePrecacher_Cache_WaterSplash2 status=cleaned name=ResourcePrecacher_Cache_WaterSplash2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResourcePrecacher_Cache_WaterSplash2(IResourcePrecacher* precacher, bool bPrecache)
{
    precacher->Cache(2, "water_splash_02_surface2", bPrecache, NULL);
}

// @decomp va=0x140c0c7b0 symbol=ResourcePrecacher_Cache_GrappleHook status=cleaned name=ResourcePrecacher_Cache_GrappleHook subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResourcePrecacher_Cache_GrappleHook(IResourcePrecacher* precacher, bool bPrecache)
{
    precacher->Cache(3, "grapple_hook", bPrecache, NULL);
}

// @decomp va=0x140c0c7e0 symbol=ResourcePrecacher_Cache_Player status=cleaned name=ResourcePrecacher_Cache_Player subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResourcePrecacher_Cache_Player(IResourcePrecacher* precacher, bool bPrecache)
{
    precacher->Cache(3, "player", bPrecache, NULL);
}

// @decomp va=0x140c0c810 symbol=ResourcePrecacher_Cache_VguiScreen status=cleaned name=ResourcePrecacher_Cache_VguiScreen subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResourcePrecacher_Cache_VguiScreen(IResourcePrecacher* precacher, bool bPrecache)
{
    precacher->Cache(3, "vgui_screen", bPrecache, NULL);
}

// @decomp va=0x140c41360 symbol=C_TraceFilterSimple_ShouldHitEntity_140C41360 status=cleaned name=C_TraceFilterSimple::ShouldHitEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE bool C_TraceFilterSimple_ShouldHitEntity_140C41360(
    C_TraceFilterSimple* self,
    void* pHandleEntity,
    s32 contentsMask)
{
    return StandardFilterRules(
        pHandleEntity,
        self->m_pPassEnt,
        self->m_pExtraShouldHit,
        contentsMask,
        self->m_collisionGroup);
}

// @decomp va=0x140d2d290 symbol=MilesInternalRegisterWav status=cleaned name=MilesInternalRegisterWav subsys=server_and_world
extern "C" DECOMP_NOINLINE void MilesInternalRegisterWav(void* ctx)
{
    MilesRegisterChunkA(ctx, &g_MilesWavDefaultA);
    MilesRegisterChunkB(ctx, &g_MilesWavDefaultB);
}

// @decomp va=0x140c0e250 symbol=CBreakParser_SetDefaults status=cleaned name=CBreakParser::SetDefaults subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBreakParser_SetDefaults(CBreakParser* self, CBreakableChunk* chunk)
{
    chunk->m_szName[0] = '\0';
    chunk->m_vOrigin.x = g_vecBreakDefaultOrigin.x;
    chunk->m_vOrigin.y = g_vecBreakDefaultOrigin.y;
    chunk->m_vOrigin.z = g_vecBreakDefaultOrigin.z;
    chunk->m_flScale = 1.0f;
    chunk->m_flFadeTime = 20.0f;
    chunk->m_uFadePad = 0;
    chunk->m_nHealth = self->m_nHealth;
    chunk->m_nSkin = self->m_nSkin;
    chunk->m_uFlags = 0;
    chunk->m_uByteFlag = 0;
    chunk->m_szPlacement[0] = '\0';
    chunk->m_nExtra = 0;
    self->m_bParsedEntry = 0;
}

// @decomp va=0x140c86020 symbol=ServerScript_DebugScreenTextWithColor status=cleaned name=ServerScript_DebugScreenTextWithColor subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 ServerScript_DebugScreenTextWithColor(HSQUIRRELVM* v)
{
    SQObject* stack = v->m_pStackBase;
    f32 y = (stack[2].type == 0x5000004u) ? stack[2].fVal : (f32)stack[2].iVal;
    f32 x = (stack[1].type == 0x5000004u) ? stack[1].fVal : (f32)stack[1].iVal;
    const char* text = (const char*)stack[3].pVal + 0x40;
    DebugOverlay_ScreenTextWithColor(x, y, text, (u8*)&stack[4] + 4);
    if (v->m_pShared->m_nErrorFlag == 0)
        return 0;
    SQ_ReportScriptError(v->m_pShared->m_pErrorHandler, v);
    return -1;
}

// @decomp va=0x140c860b0 symbol=ServerScript_DebugScreenText status=cleaned name=ServerScript_DebugScreenText subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 ServerScript_DebugScreenText(HSQUIRRELVM* v)
{
    SQObject* stack = v->m_pStackBase;
    f32 y = (stack[2].type == 0x5000004u) ? stack[2].fVal : (f32)stack[2].iVal;
    f32 x = (stack[1].type == 0x5000004u) ? stack[1].fVal : (f32)stack[1].iVal;
    const char* text = (const char*)stack[3].pVal + 0x40;
    DebugOverlay_ScreenText(x, y, text, 255, 255, 255);
    if (v->m_pShared->m_nErrorFlag == 0)
        return 0;
    SQ_ReportScriptError(v->m_pShared->m_pErrorHandler, v);
    return -1;
}

// @decomp va=0x140c617e0 symbol=Script_SetXPForLevel status=cleaned name=Script_SetXPForLevel subsys=server_and_world
extern "C" DECOMP_NOINLINE void Script_SetXPForLevel(s32 level, s32 xp)
{
    if (level == 1)
    {
        if (xp != 0)
        {
            Script_RaiseError("XP required for level 1 must be 0", level);
            return;
        }
        g_nMaxDefinedXPLevel = 1;
    }
    else
    {
        s32 expected = g_nMaxDefinedXPLevel + 1;
        if (level < expected)
        {
            Script_RaiseError("Cannot set XP required for level %d more than once", level);
            return;
        }
        if (level > expected)
        {
            Script_RaiseError("Cannot set XP required for level %d until XP has been set for all levels below it", level);
            return;
        }
        if (level > 1001)
        {
            Script_RaiseError("Too many levels, max %d", 1001);
            return;
        }
    }

    s32 prevXP = g_LevelXPTable[level - 1];
    if (xp <= prevXP && level > 1)
    {
        Script_RaiseError(
            "Cannot set %d XP required for level %d because is is not greater than the %d XP required for level %d",
            xp,
            level,
            prevXP,
            level - 1);
        return;
    }

    g_LevelXPTable[level] = xp;
    g_nMaxDefinedXPLevel = level;
}

// @decomp va=0x140d5ae00 symbol=CServerGameEnts_GetEntIndex status=cleaned name=CServerGameEnts::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerGameEnts_GetEntIndex(void* self, CServerEntity_Minimal* ent)
{
    (void)self;
    if (ent)
        return ent->m_nEntIndex;
    return -1;
}

// @decomp va=0x140d55c10 symbol=CServerGameDLL_GetTickInterval status=cleaned name=CServerGameDLL::vfunc_11 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerGameDLL_GetTickInterval(void* self)
{
    (void)self;
    if (g_pGlobalsServer && g_pGlobalsServer->gameMode == 3)
        return g_pTickIntervalConVarMode3->m_fValue;
    return g_pTickIntervalConVarDefault->m_fValue;
}

// @decomp va=0x140c15850 symbol=CScriptNetData_Global_GetInt status=cleaned name=CScriptNetData_SNDC_GLOBAL::vfunc_285 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32* CScriptNetData_Global_GetInt(CScriptNetData_Global* self, s32* outVal, s32 idx)
{
    *outVal = self->m_Values[idx];
    return outVal;
}

// @decomp va=0x140c16130 symbol=CScriptNetData_PlayerGlobal_GetInt status=cleaned name=CScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_285 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32* CScriptNetData_PlayerGlobal_GetInt(CScriptNetData_PlayerGlobal* self, s32* outVal, s32 idx)
{
    *outVal = self->m_Values[idx];
    return outVal;
}

// @decomp va=0x140c16990 symbol=CScriptNetData_PlayerExclusive_GetInt status=cleaned name=CScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_285 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32* CScriptNetData_PlayerExclusive_GetInt(CScriptNetData_PlayerExclusive* self, s32* outVal, s32 idx)
{
    *outVal = self->m_Values[idx];
    return outVal;
}

// @decomp va=0x140c17110 symbol=CScriptNetData_TitanSoul_GetInt status=cleaned name=CScriptNetData_SNDC_TITAN_SOUL::vfunc_285 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32* CScriptNetData_TitanSoul_GetInt(CScriptNetData_TitanSoul* self, s32* outVal, s32 idx)
{
    *outVal = self->m_Values[idx];
    return outVal;
}

// @decomp va=0x140c17950 symbol=CScriptNetData_DeathBox_GetInt status=cleaned name=CScriptNetData_SNDC_DEATH_BOX::vfunc_285 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32* CScriptNetData_DeathBox_GetInt(CScriptNetData_DeathBox* self, s32* outVal, s32 idx)
{
    *outVal = self->m_Values[idx];
    return outVal;
}

// @decomp va=0x140e190a0 symbol=CNPCProwlerSpawnPoint_GetDefaultOffset status=cleaned name=CNPCProwlerSpawnPoint::vfunc_277 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* CNPCProwlerSpawnPoint_GetDefaultOffset(void* self, Vector* outVec)
{
    (void)self;
    outVec->x = 0.0f;
    outVec->y = 0.0f;
    outVec->z = 72.0f;
    return outVec;
}

// @decomp va=0x140e19280 symbol=CDropPodSpawnPoint_GetDefaultOffset status=cleaned name=CDropPodSpawnPoint::vfunc_277 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* CDropPodSpawnPoint_GetDefaultOffset(void* self, Vector* outVec)
{
    (void)self;
    outVec->x = 0.0f;
    outVec->y = 0.0f;
    outVec->z = 100.0f;
    return outVec;
}

// @decomp va=0x140c110e0 symbol=CEntitySaveUtils_NotifyChanged status=cleaned name=CEntitySaveUtils::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEntitySaveUtils_NotifyChanged(CEntitySaveUtils* self, void* a, void* b)
{
    if (a != b)
    {
        self->m_pTarget->OnEntityChanged(a, b);
    }
}

// @decomp va=0x140c14e70 symbol=CRopePhysics_GetNodePosition status=cleaned name=CRopePhysics::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CRopePhysics_GetNodePosition(CRopePhysics* self, void* a, void* b, Vector* outPos)
{
    if (self->m_pDelegate)
    {
        self->m_pDelegate->GetNodePosition(a, b, outPos);
        return;
    }
    outPos->x = 0.0f;
    outPos->y = 0.0f;
    outPos->z = 0.0f;
}

// @decomp va=0x140d8a7a0 symbol=CPhysBox_GetCenter status=cleaned name=CPhysBox::vfunc_277 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* CPhysBox_GetCenter(CPhysBox* self, Vector* outVec)
{
    Vector v = self->m_vCenter;
    *outVec = v;
    return outVec;
}

// @decomp va=0x140d74e80 symbol=CPrefDataOps_Restore status=cleaned name=CPrefDataOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPrefDataOps_Restore(void* self, u32** ppField, IRestoreStream* stream)
{
    (void)self;
    u32* field = *ppField;
    *field = stream->ReadInt();
}

// @decomp va=0x140e293a0 symbol=CTriggerHurt_EnableThink status=cleaned name=CTriggerHurt::vfunc_130 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerHurt_EnableThink(CTriggerHurt* self)
{
    if (!self->m_pfnThink)
    {
        self->m_pfnThink = (void*)&CTriggerHurt_RadiationThink;
        CBaseEntity_SetNextThink(self, g_pGlobalsServer->curtime, NULL);
    }
}

// @decomp va=0x140c11360 symbol=CEntitySaveRestoreBlockHandler_PostRestore status=cleaned name=CEntitySaveRestoreBlockHandler::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEntitySaveRestoreBlockHandler_PostRestore(CEntitySaveRestoreBlockHandler* self)
{
    g_pSaveRestoreAllocator->ReleaseBlock(self->m_pBlock);
    self->m_pBlock = NULL;
}

// @decomp va=0x140e54e80 symbol=CWaterLODControl_Spawn status=cleaned name=CWaterLODControl::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CWaterLODControl_Spawn(CWaterLODControl* self)
{
    self->BaseSpawn();
    CCollisionProperty_SetSolid(&self->m_CollisionProp, 0);
}

// @decomp va=0x140df8d30 symbol=CBaseEntity_IsPropDynamicOverride status=cleaned name=CBaseEntity::IsPropDynamicOverride subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CBaseEntity_IsPropDynamicOverride(CPropDynamicCheck* self)
{
    const char* cls = self->m_pszClassname;
    if (cls == "prop_dynamic_override")
        return true;
    if (!cls)
        return false;
    return StringEqualCaseInsensitive("prop_dynamic_override", cls);
}

// @decomp va=0x140c46040 symbol=Server_LookupPooledString status=cleaned name=Server_LookupPooledString subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Server_LookupPooledString(const char* str)
{
    if (!str || str[0] == '\0')
        return -1;
    return g_pServerStringPool->FindOrAddString(str);
}

// @decomp va=0x140cb73b0 symbol=CSimpleTimer_IsActiveAndPending status=cleaned name=CSimpleTimer::IsActiveAndPending subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CSimpleTimer_IsActiveAndPending(CSimpleTimer* self)
{
    return self->m_bActive && g_pGlobalsServer->curtime < self->m_flExpireTime;
}
