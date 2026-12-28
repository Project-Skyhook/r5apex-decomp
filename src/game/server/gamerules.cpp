// Server game DLL, game rules, save/restore handlers, soundscape, player move, and Squirrel bindings.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct ServerEdictBlock_GR
{
    u8 pad_00[0x3c040];
    void* m_pEntities[1];       // +0x3c040
};

struct CGlobalVarsServer_GR
{
    u8 pad_00[0x58];
    const char* mapname;        // +0x58
    u8 pad_60[0x18];
    ServerEdictBlock_GR* m_pEdicts; // +0x78
};

struct IUniformRandomStream_GR
{
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual f32 RandomFloat(f32 minVal, f32 maxVal) = 0; // +0x10
    virtual s32 RandomInt(s32 minVal, s32 maxVal) = 0;   // +0x18
    virtual f32 RandomFloatExp(f32 minVal, f32 maxVal, f32 exponent) = 0; // +0x20
};

struct CServerRandomStream_GR
{
    void* vtable;               // +0x00
    u8 m_Inner[8];              // +0x08
};

struct SQString_GR
{
    u8 pad_00[0x40];
    char val[1];                // +0x40
};

struct SQObject_GR
{
    u32 type;                   // +0x00
    u32 pad_04;
    SQString_GR* pStr;          // +0x08
};

struct SQSharedState_GR
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_nErrorFlag;           // +0x4438
};

struct HSQUIRRELVM_GR
{
    u8 pad_00[0x58];
    SQObject_GR* m_pStackBase;  // +0x58
    SQSharedState_GR* m_pShared;// +0x60
};

struct CConVarInt_GR
{
    u8 pad_00[0x6c];
    s32 m_nValue;               // +0x6c
};

struct ISave_GR
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void WriteInt(void* pData, s32 count) = 0; // +0x60
};

struct SaveFieldInfo_GR
{
    void* pField;               // +0x00
};

struct ServerSlotRecord_GR
{
    u8 pad_00[0x284];
};

struct ServerEntSerial_GR
{
    u32 serial;
    u8 pad_04[0x2c];
};

struct CPhysicsHook_GR
{
    u8 pad_00[0x68];
    u32 m_nCounter;             // +0x68
    u8 pad_6c;
    u8 m_bActive;               // +0x6d
};

struct IMoveHelper_GR
{
    virtual void v00() = 0;
    virtual void SetHost(void* pHost) = 0; // +0x08
};

struct CMoveData_GR
{
    u8 pad_00[0x184];
    s32 m_nMoveType;            // +0x184
};

struct CPlayerMoveHost_GR
{
    u8 pad_00[0x6578];
    CMoveData_GR* m_pMoveData;  // +0x6578
};

struct CSoundscapeState_GR
{
    u8 pad_00[0x18];
    void* m_pBuffer;            // +0x18
    u32 m_nCount;               // +0x20
    u8 pad_24[0x1c];
    u32 m_nFlagA;               // +0x40
    u32 pad_44;
    u32 m_nFlagB;               // +0x48
};

struct CScriptErrorState_GR
{
    u8 pad_00[0x34];
    s32 m_nErrorCount;          // +0x34
};

struct CSingleVTableObj_GR
{
    void* vtable;               // +0x00
};

struct CDualVTableObj_GR
{
    void* vtable0;              // +0x00
    u64 pad_08;                 // +0x08
    void* vtable1;              // +0x10
};

extern "C" CGlobalVarsServer_GR* g_pGlobalsServerGR;
extern "C" u8 g_bRandomStreamWarnGR;
extern "C" char g_szLowercaseMapName[64];
extern "C" s32 g_nPlaylistIndex;
extern "C" const char* g_PlaylistNamesA[];
extern "C" const char* g_PlaylistNamesB[];
extern "C" CConVarInt_GR* g_pConVarBoolA;
extern "C" CConVarInt_GR* g_pConVarBoolB;
extern "C" CConVarInt_GR* g_pConVarBoolC;
extern "C" u8 g_bServerFlagA;
extern "C" u8 g_bServerFlagB;
extern "C" u8 g_ServerStringPoolObj[];
extern "C" void* g_pServerIface0;
extern "C" void* g_pServerIface1;
extern "C" void* g_pServerIface2;
extern "C" void* g_pServerIface3;
extern "C" void* g_pServerIface4;
extern "C" void* g_pServerIface5;
extern "C" void* g_pServerIface6;
extern "C" void* g_pServerIface7;
extern "C" void* g_pServerIface8;
extern "C" void* g_pServerIface9;
extern "C" void* g_pServerIface10;
extern "C" void* g_pServerIface11;
extern "C" void* g_pServerIface12;
extern "C" ServerSlotRecord_GR g_ServerSlotRecords[100];
extern "C" ServerEntSerial_GR g_ServerEntSerials[65536];
extern "C" u8 g_ServerSaveBlob[0x14640];
extern "C" u8 g_PlayerRTTISrc[];
extern "C" u8 g_PlayerRTTIDst[];
extern "C" void* g_pPhysicsEnv;
extern "C" void* g_pPhysCallbackA;
extern "C" void* g_pPhysCallbackB;
extern "C" void* g_pPhysCallbackC;
extern "C" u8 g_PhysCallbackTargetA[];
extern "C" u8 g_PhysCallbackTargetB[];
extern "C" u8 g_PhysCallbackTargetC[];
extern "C" s32 g_nMoveGlobalA;
extern "C" s32 g_nMoveGlobalB;
extern "C" s32 g_nMoveGlobalType;
extern "C" CPlayerMoveHost_GR* g_pMoveHostPlayer;
extern "C" CSoundscapeState_GR g_SoundscapeState;
extern "C" CScriptErrorState_GR* g_pScriptErrorState;
extern "C" void* g_vtable_VoiceGameMgr[];
extern "C" void* g_vtable_BaseTempEntity[];
extern "C" void* g_vtable_FunctorBase[];
extern "C" void* g_vtable_FunctorSub[];

extern "C" void Script_RaiseError(const char* fmt, ...);
extern "C" void V_strncpy_Raw(char* dst, const char* src, size_t n);
extern "C" void Crt_Strlwr(char* s);
extern "C" void sq_pushstring(HSQUIRRELVM_GR* vm, const char* str, s32 len);
extern "C" void sq_pushbool(HSQUIRRELVM_GR* vm, u32 bVal);
extern "C" void SQ_ReportScriptError(void* pHandler, HSQUIRRELVM_GR* vm);
extern "C" void ServerScript_ActionStrA(const char* str);
extern "C" void ServerScript_ActionPoolStr(void* pool, const char* str);
extern "C" s32 ServerScript_DispatchMode(HSQUIRRELVM_GR* vm, HSQUIRRELVM_GR* vm2, u8 bFlagA, u8 bFlagB);
extern "C" void* Crt_MemsetGR(void* dst, s32 val, size_t sz);
extern "C" void ServerSave_WriteInt(void* pSave, u32 val, s32 bits);
extern "C" void ServerSave_WriteBytes(void* pSave, void* src, s32 len);
extern "C" void* Crt_RTDynamicCastGR(void* ptr, s32 vfDelta, void* srcType, void* dstType, s32 isRef);
extern "C" void PhysicsHook_InitCallbacks();
extern "C" void CSoundscapeBuf_Free(void* pBuf);
extern "C" void CSoundscapeSystem_LevelInit(void* pState);
extern "C" void Crt_OperatorDeleteSized(void* ptr, size_t sz);
extern "C" void Script_DumpErrorLog(void* self, char* outBuf);

// @decomp va=0x140d54f40 symbol=CServerRandomStream_RandomFloatExp status=cleaned name=CServerRandomStream::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerRandomStream_RandomFloatExp(
    CServerRandomStream_GR* self,
    f32 minVal,
    f32 maxVal,
    f32 exponent)
{
    if (g_bRandomStreamWarnGR)
    {
        Script_RaiseError("blah");
    }
    return ((IUniformRandomStream_GR*)self->m_Inner)->RandomFloatExp(minVal, maxVal, exponent);
}

// @decomp va=0x140d54ea0 symbol=CServerRandomStream_RandomFloat status=cleaned name=CServerRandomStream::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CServerRandomStream_RandomFloat(
    CServerRandomStream_GR* self,
    f32 minVal,
    f32 maxVal)
{
    if (g_bRandomStreamWarnGR)
    {
        Script_RaiseError("blah");
    }
    return ((IUniformRandomStream_GR*)self->m_Inner)->RandomFloat(minVal, maxVal);
}

// @decomp va=0x140d54ef0 symbol=CServerRandomStream_RandomInt status=cleaned name=CServerRandomStream::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CServerRandomStream_RandomInt(
    CServerRandomStream_GR* self,
    s32 minVal,
    s32 maxVal)
{
    if (g_bRandomStreamWarnGR)
    {
        Script_RaiseError("blah");
    }
    return ((IUniformRandomStream_GR*)self->m_Inner)->RandomInt(minVal, maxVal);
}

// @decomp va=0x140c45c00 symbol=Server_GetLowercaseMapName status=cleaned name=Server_GetLowercaseMapName subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* Server_GetLowercaseMapName()
{
    const char* name = g_pGlobalsServerGR->mapname;
    V_strncpy_Raw(g_szLowercaseMapName, name ? name : "", 64);
    g_szLowercaseMapName[63] = '\0';
    Crt_Strlwr(g_szLowercaseMapName);
    return g_szLowercaseMapName;
}

static FORCEINLINE s32 SQ_FinishBinding(HSQUIRRELVM_GR* vm, s32 retVal)
{
    SQSharedState_GR* shared = vm->m_pShared;
    if (shared->m_nErrorFlag == 0)
        return retVal;
    SQ_ReportScriptError(shared->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x140c821e0 symbol=Script_GetPlaylistNameA status=cleaned name=Script_GetPlaylistNameA subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_GetPlaylistNameA(HSQUIRRELVM_GR* vm)
{
    sq_pushstring(vm, g_PlaylistNamesA[g_nPlaylistIndex], -1);
    return SQ_FinishBinding(vm, 1);
}

// @decomp va=0x140c82240 symbol=Script_GetPlaylistNameB status=cleaned name=Script_GetPlaylistNameB subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_GetPlaylistNameB(HSQUIRRELVM_GR* vm)
{
    sq_pushstring(vm, g_PlaylistNamesB[g_nPlaylistIndex], -1);
    return SQ_FinishBinding(vm, 1);
}

// @decomp va=0x140c82330 symbol=Script_GetConVarBoolA status=cleaned name=Script_GetConVarBoolA subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_GetConVarBoolA(HSQUIRRELVM_GR* vm)
{
    sq_pushbool(vm, g_pConVarBoolA->m_nValue != 0);
    return SQ_FinishBinding(vm, 1);
}

// @decomp va=0x140c84d00 symbol=Script_GetConVarBoolB status=cleaned name=Script_GetConVarBoolB subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_GetConVarBoolB(HSQUIRRELVM_GR* vm)
{
    sq_pushbool(vm, g_pConVarBoolB->m_nValue != 0);
    return SQ_FinishBinding(vm, 1);
}

// @decomp va=0x140e62df0 symbol=Script_GetConVarBoolC status=cleaned name=Script_GetConVarBoolC subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_GetConVarBoolC(HSQUIRRELVM_GR* vm)
{
    sq_pushbool(vm, g_pConVarBoolC->m_nValue != 0);
    return SQ_FinishBinding(vm, 1);
}

// @decomp va=0x140d26020 symbol=Script_GetServerFlagA status=cleaned name=Script_GetServerFlagA subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_GetServerFlagA(HSQUIRRELVM_GR* vm)
{
    sq_pushbool(vm, g_bServerFlagA);
    return SQ_FinishBinding(vm, 1);
}

// @decomp va=0x140d26070 symbol=Script_GetServerFlagB status=cleaned name=Script_GetServerFlagB subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_GetServerFlagB(HSQUIRRELVM_GR* vm)
{
    sq_pushbool(vm, g_bServerFlagB);
    return SQ_FinishBinding(vm, 1);
}

// @decomp va=0x140c824b0 symbol=Script_DispatchStringActionA status=cleaned name=Script_DispatchStringActionA subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_DispatchStringActionA(HSQUIRRELVM_GR* vm)
{
    ServerScript_ActionStrA(vm->m_pStackBase[1].pStr->val);
    return SQ_FinishBinding(vm, 0);
}

// @decomp va=0x140c82b40 symbol=Script_DispatchPoolStringAction status=cleaned name=Script_DispatchPoolStringAction subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_DispatchPoolStringAction(HSQUIRRELVM_GR* vm)
{
    ServerScript_ActionPoolStr(g_ServerStringPoolObj, vm->m_pStackBase[1].pStr->val);
    return SQ_FinishBinding(vm, 0);
}

// @decomp va=0x140e5f840 symbol=Script_DispatchMode10 status=cleaned name=Script_DispatchMode10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_DispatchMode10(HSQUIRRELVM_GR* vm)
{
    s32 ret = ServerScript_DispatchMode(vm, vm, 1, 0);
    SQSharedState_GR* shared = vm->m_pShared;
    if (shared->m_nErrorFlag != 0)
    {
        SQ_ReportScriptError(shared->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140e5f880 symbol=Script_DispatchMode00 status=cleaned name=Script_DispatchMode00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_DispatchMode00(HSQUIRRELVM_GR* vm)
{
    s32 ret = ServerScript_DispatchMode(vm, vm, 0, 0);
    SQSharedState_GR* shared = vm->m_pShared;
    if (shared->m_nErrorFlag != 0)
    {
        SQ_ReportScriptError(shared->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140e5f8c0 symbol=Script_DispatchMode01 status=cleaned name=Script_DispatchMode01 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Script_DispatchMode01(HSQUIRRELVM_GR* vm)
{
    s32 ret = ServerScript_DispatchMode(vm, vm, 0, 1);
    SQSharedState_GR* shared = vm->m_pShared;
    if (shared->m_nErrorFlag != 0)
    {
        SQ_ReportScriptError(shared->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

// @decomp va=0x140d26800 symbol=CVarBitVecSaveRestoreOps_Save status=cleaned name=CVarBitVecSaveRestoreOps::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CVarBitVecSaveRestoreOps_Save(
    void* self,
    SaveFieldInfo_GR* pFieldInfo,
    ISave_GR* pSave)
{
    (void)self;
    void* pField = pFieldInfo->pField;
    s32 numBits = 8;
    pSave->WriteInt(&numBits, 1);
    pSave->WriteInt(pField, 1);
}

// @decomp va=0x140d572d0 symbol=CServerGameDLL_ClearSlotRecords status=cleaned name=CServerGameDLL::vfunc_48 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_ClearSlotRecords(void* self)
{
    (void)self;
    for (s32 i = 0; i < 100; i++)
    {
        Crt_MemsetGR(&g_ServerSlotRecords[i], -1, 0x200);
    }
}

// @decomp va=0x140d58b40 symbol=CServerGameDLL_DLLShutdown status=cleaned name=CServerGameDLL::vfunc_17 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_DLLShutdown(void* self)
{
    (void)self;
    g_pServerIface0 = NULL;
    g_pServerIface1 = NULL;
    g_pServerIface2 = NULL;
    g_pServerIface3 = NULL;
    g_pServerIface4 = NULL;
    g_pServerIface5 = NULL;
    g_pServerIface6 = NULL;
    g_pServerIface7 = NULL;
    g_pServerIface8 = NULL;
    g_pServerIface9 = NULL;
    g_pServerIface10 = NULL;
    g_pServerIface11 = NULL;
    g_pServerIface12 = NULL;
}

// @decomp va=0x140d5a4c0 symbol=CServerGameDLL_WriteSaveState status=cleaned name=CServerGameDLL::vfunc_64 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_WriteSaveState(void* self, void* pSave)
{
    (void)self;
    for (s32 i = 0; i < 65536; i++)
    {
        ServerSave_WriteInt(pSave, g_ServerEntSerials[i].serial, 32);
    }
    ServerSave_WriteBytes(pSave, g_ServerSaveBlob, 0x14640);
}

// @decomp va=0x140d5fba0 symbol=CServerGameClients_GetPlayerState status=cleaned name=CServerGameClients::vfunc_13 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CServerGameClients_GetPlayerState(void* self, s16 entIdx)
{
    (void)self;
    void* ent = (entIdx == -1) ? NULL : g_pGlobalsServerGR->m_pEdicts->m_pEntities[entIdx];
    u8* player = (u8*)Crt_RTDynamicCastGR(ent, 0, g_PlayerRTTISrc, g_PlayerRTTIDst, 0);
    return player + 0x5960;
}

// @decomp va=0x140d771a0 symbol=CPhysicsHook_Init status=cleaned name=CPhysicsHook::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CPhysicsHook_Init(CPhysicsHook_GR* self)
{
    if (!g_pPhysicsEnv)
        return false;
    g_pPhysCallbackA = g_PhysCallbackTargetA;
    g_pPhysCallbackB = g_PhysCallbackTargetB;
    g_pPhysCallbackC = g_PhysCallbackTargetC;
    PhysicsHook_InitCallbacks();
    self->m_bActive = 1;
    self->m_nCounter = 0;
    return true;
}

// @decomp va=0x140de2600 symbol=CPlayerMove_SetupMove status=cleaned name=CPlayerMove::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayerMove_SetupMove(
    void* self,
    CPlayerMoveHost_GR* player,
    IMoveHelper_GR* moveHelper,
    CMoveData_GR* moveData)
{
    (void)self;
    moveHelper->SetHost(player);
    g_nMoveGlobalA = -1;
    g_nMoveGlobalB = 0;
    player->m_pMoveData = moveData;
    g_nMoveGlobalType = moveData->m_nMoveType;
    g_pMoveHostPlayer = player;
}

// @decomp va=0x140e0a490 symbol=CSoundscapeSystem_LevelShutdownPostEntity status=cleaned name=CSoundscapeSystem::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSoundscapeSystem_LevelShutdownPostEntity(void* self)
{
    (void)self;
    g_SoundscapeState.m_nCount = 0;
    CSoundscapeBuf_Free(g_SoundscapeState.m_pBuffer);
    g_SoundscapeState.m_nFlagA = 0;
    g_SoundscapeState.m_nFlagB = 0;
    CSoundscapeSystem_LevelInit(&g_SoundscapeState);
}

// @decomp va=0x140e0a460 symbol=CSoundscapeSystem_Shutdown status=cleaned name=CSoundscapeSystem::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSoundscapeSystem_Shutdown(CSoundscapeState_GR* self)
{
    self->m_nCount = 0;
    CSoundscapeBuf_Free(self->m_pBuffer);
    self->m_nFlagA = 0;
    self->m_nFlagB = 0;
}

// @decomp va=0x140c92a30 symbol=CVoiceGameMgr_ScalarDeletingDtor status=cleaned name=CVoiceGameMgr::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE CSingleVTableObj_GR* CVoiceGameMgr_ScalarDeletingDtor(CSingleVTableObj_GR* self, u32 flags)
{
    self->vtable = g_vtable_VoiceGameMgr;
    if (flags & 1)
    {
        Crt_OperatorDeleteSized(self, 0x18);
    }
    return self;
}

// @decomp va=0x140d0c560 symbol=CBaseTempEntity_ScalarDeletingDtor status=cleaned name=CBaseTempEntity::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE CSingleVTableObj_GR* CBaseTempEntity_ScalarDeletingDtor(CSingleVTableObj_GR* self, u32 flags)
{
    self->vtable = g_vtable_BaseTempEntity;
    if (flags & 1)
    {
        Crt_OperatorDeleteSized(self, 0x18);
    }
    return self;
}

// @decomp va=0x140d87470 symbol=CFunctor3_ScalarDeletingDtor status=cleaned name=CFunctor3::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE CDualVTableObj_GR* CFunctor3_ScalarDeletingDtor(CDualVTableObj_GR* self, u32 flags)
{
    self->vtable1 = g_vtable_FunctorSub;
    self->vtable0 = g_vtable_FunctorBase;
    if (flags & 1)
    {
        Crt_OperatorDeleteSized(self, 0x48);
    }
    return self;
}

// @decomp va=0x140e7da50 symbol=CMemberFunctor3_ScalarDeletingDtor status=cleaned name=CMemberFunctor3::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE CDualVTableObj_GR* CMemberFunctor3_ScalarDeletingDtor(CDualVTableObj_GR* self, u32 flags)
{
    self->vtable1 = g_vtable_FunctorSub;
    self->vtable0 = g_vtable_FunctorBase;
    if (flags & 1)
    {
        Crt_OperatorDeleteSized(self, 0x60);
    }
    return self;
}

// @decomp va=0x140d5ab40 symbol=CServerGameDLL_FlushScriptErrors status=cleaned name=CServerGameDLL::vfunc_67 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_FlushScriptErrors(void* self)
{
    char buf[0x1000];
    if (g_pScriptErrorState->m_nErrorCount > 0)
    {
        buf[0] = '\0';
        Script_DumpErrorLog(self, buf);
    }
}
