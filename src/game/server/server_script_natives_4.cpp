// Server-side Squirrel entity and global native wrappers: entity state mutators,
// network variable setters, player queries, random number generators, and script registration.

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

struct SQString_SSN4
{
    u8 pad_00[0x40];
    char m_szVal[1];            // +0x40
};

struct SQObject_SSN4
{
    union
    {
        struct
        {
            u32 m_nType;        // +0x00
            u32 pad_04;
            union
            {
                s32 m_nInt;
                f32 m_flFloat;
                void* m_pPtr;
                SQString_SSN4* m_pStr;
            };                  // +0x08
        };
        struct
        {
            u32 m_nVecType;     // +0x00
            Vector m_vecVal;    // +0x04..+0x0f
        };
    };
};

struct SQSharedState_SSN4
{
    u8 pad_00[0x4050];
    u8 m_ScriptPool[0x3d8];     // +0x4050
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SSN4
{
    u8 pad_00[0x54];
    s32 m_nStackBaseIdx;        // +0x54
    SQObject_SSN4* m_pStackBase; // +0x58
    SQSharedState_SSN4* m_pShared; // +0x60
    u8 pad_68[0x10];
    s32 m_nTopIdx;              // +0x78
};

struct CGlobalVars_SSN4
{
    u8 pad_00[0x10];
    f32 curtime;                // +0x10
};

struct INetVarProxy_SSN4
{
    virtual void NetworkStateChanged(void* pVar) = 0; // +0x00
};

#define VPAD1_SSN4(id) virtual void _p_##id() = 0;
#define VPAD4_SSN4(id) VPAD1_SSN4(id##0) VPAD1_SSN4(id##1) VPAD1_SSN4(id##2) VPAD1_SSN4(id##3)
#define VPAD16_SSN4(id) VPAD4_SSN4(id##a) VPAD4_SSN4(id##b) VPAD4_SSN4(id##c) VPAD4_SSN4(id##d)
#define VPAD64_SSN4(id) VPAD16_SSN4(id##A) VPAD16_SSN4(id##B) VPAD16_SSN4(id##C) VPAD16_SSN4(id##D)

struct ICollisionProxy_SSN4
{
    VPAD16_SSN4(a) VPAD16_SSN4(b) VPAD1_SSN4(c0) VPAD1_SSN4(c1) // 34 slots = 0x110
    virtual void NetworkStateChanged(void* pVar) = 0; // +0x110
};

struct IServerEntVT_SSN4
{
    VPAD16_SSN4(a) VPAD4_SSN4(b) VPAD4_SSN4(c) VPAD4_SSN4(d) // 28 slots = 0xe0
    virtual u8 v0e0(const char* name, void* ctx, s32 flag) = 0; // +0xe0 (slot 28)
    VPAD64_SSN4(e) // 93 slots = 0x2e8
    virtual u8 IsPlayer() = 0; // +0x2e8 (slot 93)
    VPAD16_SSN4(f) VPAD4_SSN4(g) VPAD4_SSN4(h) VPAD4_SSN4(i) VPAD1_SSN4(j0) // +29 slots -> slot 123 = 0x3d8
    virtual u8 CheckMode3D8(s32 mode) = 0; // +0x3d8 (slot 123)
    VPAD64_SSN4(k) VPAD16_SSN4(l) VPAD16_SSN4(m) VPAD1_SSN4(n0) // +97 slots -> slot 221 = 0x6e8
    virtual u8 QueryFlag6E8() = 0; // +0x6e8 (slot 221)
    VPAD1_SSN4(o0)
    virtual void NetworkStateChanged6F8(void* pVar) = 0; // +0x6f8 (slot 223)
    VPAD16_SSN4(p) VPAD16_SSN4(q) VPAD4_SSN4(r) // +36 slots -> slot 260 = 0x820
    virtual void NetworkStateChanged820(void* pVar) = 0; // +0x820 (slot 260)
    VPAD16_SSN4(s) VPAD16_SSN4(t) VPAD1_SSN4(u0) // +33 slots -> slot 294 = 0x930
    virtual void OnModelChanged930() = 0; // +0x930 (slot 294)
};

struct IEngineServer_SSN4
{
    VPAD4_SSN4(a) VPAD4_SSN4(b) // 8 slots = 0x40
    virtual u8 CheckStr40(const char* s) = 0; // +0x40 (slot 8)
    VPAD4_SSN4(c) VPAD4_SSN4(d) VPAD1_SSN4(e0) // +9 slots -> slot 18 = 0x90
    virtual void ClientOp90(s32 idx) = 0; // +0x90 (slot 18)
    VPAD4_SSN4(f) VPAD1_SSN4(g0) // +5 slots -> slot 24 = 0xc0
    virtual u8 ServerCmdC0(const char* s) = 0; // +0xc0 (slot 24)
    VPAD4_SSN4(h) VPAD4_SSN4(i) VPAD4_SSN4(j) // +12 slots -> slot 37 = 0x128
    virtual void ClientIntOp128(u32 edict, s32 val) = 0; // +0x128 (slot 37)
    VPAD4_SSN4(k) VPAD4_SSN4(l) VPAD4_SSN4(m) VPAD1_SSN4(n0) VPAD1_SSN4(n1) // +14 slots -> slot 52 = 0x1a0
    virtual u8 BoolQuery1A0() = 0; // +0x1a0 (slot 52)
    VPAD4_SSN4(o) VPAD4_SSN4(p) VPAD4_SSN4(q) VPAD1_SSN4(r0) VPAD1_SSN4(r1) // +14 slots -> slot 67 = 0x218
    virtual void ClientBoolOp218(s32 idx, u8 flag) = 0; // +0x218 (slot 67)
    VPAD4_SSN4(s) // +4 slots -> slot 72 = 0x240
    virtual void Str3Op240(const char* a, const char* b, const char* c) = 0; // +0x240 (slot 72)
    VPAD16_SSN4(t) VPAD16_SSN4(u) VPAD4_SSN4(v) // +36 slots -> slot 109 = 0x368
    virtual u8 ClientCheck368(s32 idx) = 0; // +0x368 (slot 109)
    VPAD1_SSN4(w0)
    virtual u8 IsPrivateMatch378() = 0; // +0x378 (slot 111)
    VPAD16_SSN4(x) VPAD4_SSN4(y) // +20 slots -> slot 132 = 0x420
    virtual const char* GetClientStr420(u32 edict) = 0; // +0x420 (slot 132)
    VPAD16_SSN4(z) VPAD4_SSN4(aa) VPAD4_SSN4(ab) // +24 slots -> slot 157 = 0x4e8
    virtual const char* GetServerStr4E8() = 0; // +0x4e8 (slot 157)
    VPAD16_SSN4(ac) VPAD16_SSN4(ad) VPAD4_SSN4(ae) VPAD4_SSN4(af) VPAD1_SSN4(ag0) VPAD1_SSN4(ag1) // +42 slots -> slot 200 = 0x640
    virtual void PrivateMatchAction640() = 0; // +0x640 (slot 200)
    VPAD16_SSN4(ah) VPAD4_SSN4(ai) VPAD1_SSN4(aj0) VPAD1_SSN4(aj1) // +22 slots -> slot 223 = 0x6f8
    virtual void Str3Op6F8(const char* a, const char* b, const char* c) = 0; // +0x6f8 (slot 223)
};

struct IStringTable_SSN4
{
    VPAD4_SSN4(a) VPAD4_SSN4(b)
    virtual void AddString(bool isServer, const char* value, s32 len, void* userData) = 0; // +0x40
};

struct IRandomStream_SSN4
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual s32 RandomInt(s32 minVal, s32 maxVal) = 0; // +0x18
};

struct CRandomStreamConcrete_SSN4
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 RandomInt(s32 minVal, s32 maxVal);
};

struct CScriptVariant_SSN4
{
    union
    {
        void* m_pPtr;
        u64 m_qRaw;
    };                          // +0x00
    u32 m_nPad08;               // +0x08
    u16 m_nFlags0C;             // +0x0c
    u16 m_nType0E;              // +0x0e
};

struct CAINData_SSN4
{
    u8 pad_00[0x9c];
    s32 m_nScriptVersion;       // +0x9c
};

extern "C" {
extern CGlobalVars_SSN4* g_pGlobals_SSN4;
extern IEngineServer_SSN4* g_pEngineServer_SSN4;
extern IStringTable_SSN4* g_pStringTable_SSN4;
extern CRandomStreamConcrete_SSN4 g_RandomStream_SSN4;
extern u32 g_nPlayerStateOff_SSN4;
extern u32 g_nPlayerFloatOff_SSN4;
extern u32 g_nGlobalFlags_SSN4;
extern u8 g_bGlobalFlag94_SSN4;
extern s32 g_nRegPhase_SSN4;
extern u32 g_nRegHash_SSN4;
extern u64 g_qRegPtr_SSN4;
extern u32 g_nHashSeedA_SSN4;
extern u32 g_nHashSeedB_SSN4;
extern u8 g_KeyTableA_SSN4[];
extern u8 g_KeyTableB_SSN4[];
extern u8 g_StringPool_SSN4[];
extern u8 g_SquadMgr_SSN4[];
extern u8 g_EventCtx_SSN4[];
extern CAINData_SSN4* g_pAINData_SSN4;
extern CAINData_SSN4* g_pAINBuild_SSN4;
extern f32 g_flFocusTime_SSN4;
extern f32 g_flDefocusedMult_SSN4;
extern const char g_szEmpty_SSN4[];
extern const char g_szErrStr_SSN4[];
extern const char g_szErrMode_SSN4[];
extern const char g_szErrIdx_SSN4[];

u8 sq_getentity_SSN4(SQVM_SSN4* vm, void** outEnt);
void SQScript_ReportError_SSN4(void* handler, SQVM_SSN4* vm);
void sq_pushbool_SSN4(SQVM_SSN4* vm, u32 val);
void sq_pushentity_SSN4(SQVM_SSN4* vm, void* ent);
void sq_pushstring_SSN4(SQVM_SSN4* vm, const char* s, s32 len);
void sq_pushasset_SSN4(SQVM_SSN4* vm, const char* s, s32 len);
void sq_pushvector_SSN4(SQVM_SSN4* vm, const Vector* v);
void sq_pushinteger_SSN4(SQVM_SSN4* vm, s32 val);
void sq_pushvariant_SSN4(SQVM_SSN4* vm, const CScriptVariant_SSN4* v);
void sq_throwerror_SSN4(SQVM_SSN4* vm, const char* msg);
void WarnMsg_SSN4(const char* fmt, ...);
void UTIL_Remove_SSN4(void* pEnt);
void SetSolidFlags_SSN4(void* col, u32 flags);
void SetSolidType_SSN4(void* col, s32 type);
void SolidHelperA_SSN4(void* col);
void SolidHelperB_SSN4(void* col);
void CalcAbsOrigin_SSN4(void* ent);
void CalcAbsVelocity_SSN4(void* ent);
void SetModelName_SSN4(void* ent, const char* name);
void UpdateModel_SSN4(void* ent);
void EntSetVec_SSN4(void* ent, const Vector* v);
void EntVoidInt_SSN4(void* ent, s32 a);
void EntVoidInt2_SSN4(void* ent, s32 a, s32 b);
void EntVoidInt64_SSN4(void* ent, s64 a);
f32 EntGetFloat_SSN4(void* ent);
u8 EntBoolInt_SSN4(void* ent, s32 a);
u8 EntCheckVec_SSN4(void* ent, const Vector* v, s32 zero);
void* GlobalStrEnt_SSN4(const char* s1, const Vector* v1, const Vector* v2);
u8 GlobalStr2Bool_SSN4(const char* s1, const char* s2);
const char** GlobalStr2Asset_SSN4(const char** outPtr, const char* s1, const char* s2);
void GlobalRegTblA_SSN4(SQVM_SSN4* vm, void* tbl, s32 count);
void GlobalRegTblB_SSN4(SQVM_SSN4* vm, void* tbl, s32 count);
u32 ComputeRegHash_SSN4();
void GlobalVMIntBool_SSN4(SQVM_SSN4* vm, s32 a, bool b);
void GlobalStrExec_SSN4(void* unused, const char* s);
void GlobalVM02_SSN4(SQVM_SSN4* vm, s32 a, s32 b);
void* FindEntityInSphere_SSN4(void* unused, const char* cls, const Vector* pos, f32 rad);
void* CreateEntityAt_SSN4(const char* cls, const Vector* pos, const char* name, s32 flags);
const char* InternString_SSN4(void* pool, const char* s);
void* FindSquad_SSN4(void* unused, const char* name);
void CreateSquad_SSN4(void* mgr, const char* name);
char* FormatErrBuf_SSN4(char* buf, const char* fmt, ...);
CScriptVariant_SSN4* QueryWeaponField1_SSN4(CScriptVariant_SSN4* outVar, const char* key);
CScriptVariant_SSN4* QueryWeaponField2_SSN4(CScriptVariant_SSN4* outVar, const char* wpn, const char* key);
CScriptVariant_SSN4* QueryWeaponField3_SSN4(CScriptVariant_SSN4* outVar, const char* wpn, void* mods, const char* key);
void ReleaseScriptPoolObj_SSN4(void* pool, void* obj);
void OperatorDelete_SSN4(void* ptr, size_t sz);
}

static FORCEINLINE s32 SQCheckError_SSN4(SQVM_SSN4* vm, s32 retCount)
{
    SQSharedState_SSN4* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_SSN4(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQGetInt_SSN4(SQObject_SSN4* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQGetFloat_SSN4(SQObject_SSN4* arg)
{
    return (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}

// ============================================================================
// Entity Script Natives (Mutators, Queries, NetworkVar Setters)
// ============================================================================

// @decomp va=0x140e73940 symbol=SQEnt_ClearHandle6D7C_SSN4 status=cleaned name=sub_140e73940 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQEnt_ClearHandle6D7C_SSN4(SQVM_SSN4* vm)
{
    u8* ent;
    if (!sq_getentity_SSN4(vm, (void**)&ent))
        return -1;
    *(u32*)(ent + 0x6d7c) = 0xffffffffu;
    return SQCheckError_SSN4(vm, 0);
}

// @decomp va=0x140d16660 symbol=SQEnt_QueryFlag6E8_SSN4 status=cleaned name=sub_140d16660 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQEnt_QueryFlag6E8_SSN4(SQVM_SSN4* vm)
{
    IServerEntVT_SSN4* ent;
    if (!sq_getentity_SSN4(vm, (void**)&ent))
        return -1;
    sq_pushbool_SSN4(vm, ent->QueryFlag6E8());
    return SQCheckError_SSN4(vm, 1);
}

// @decomp va=0x140d23280 symbol=SQEnt_SetModel_SSN4 status=cleaned name=sub_140d23280 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQEnt_SetModel_SSN4(SQVM_SSN4* vm)
{
    u8* ent;
    if (!sq_getentity_SSN4(vm, (void**)&ent))
        return -1;
    SQObject_SSN4* arg = &vm->m_pStackBase[1];
    u8* p = ent;
    SetModelName_SSN4(p, arg->m_pStr->m_szVal);
    UpdateModel_SSN4(p);
    ((IServerEntVT_SSN4*)p)->OnModelChanged930();
    return SQCheckError_SSN4(vm, 0);
}

// @decomp va=0x140d12fb0 symbol=SQEnt_ClearAllFlagBits_SSN4 status=cleaned name=sub_140d12fb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQEnt_ClearAllFlagBits_SSN4(SQVM_SSN4* vm)
{
    void* ent;
    if (!sq_getentity_SSN4(vm, &ent))
        return -1;
    EntVoidInt64_SSN4(ent, -1);
    return SQCheckError_SSN4(vm, 0);
}

// @decomp va=0x140d1ad20 symbol=SQEnt_CheckMode3D8_SSN4 status=cleaned name=sub_140d1ad20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQEnt_CheckMode3D8_SSN4(SQVM_SSN4* vm)
{
    IServerEntVT_SSN4* ent;
    if (!sq_getentity_SSN4(vm, (void**)&ent))
        return -1;
    s32 mode = SQGetInt_SSN4(&vm->m_pStackBase[1]);
    u8 res;
    if ((u32)(mode + 2) > 1u)
    {
        res = ent->CheckMode3D8(mode);
    }
    else
    {
        WarnMsg_SSN4(g_szErrMode_SSN4);
        res = 0;
    }
    sq_pushbool_SSN4(vm, res);
    return SQCheckError_SSN4(vm, 1);
}

#define DEFINE_SQ_NETBOOL_PROXY_SSN4(sym, proxyOff, fieldOff) \
extern "C" DECOMP_NOINLINE s32 sym(SQVM_SSN4* vm) \
{ \
    u8* ent; \
    if (!sq_getentity_SSN4(vm, (void**)&ent)) \
        return -1; \
    u8 val = (vm->m_pStackBase[1].m_nInt != 0); \
    u8* p = ent; \
    if (*(u8*)(p + fieldOff) != val) \
    { \
        ((INetVarProxy_SSN4*)(p + proxyOff))->NetworkStateChanged(p + fieldOff); \
        *(u8*)(p + fieldOff) = val; \
    } \
    return SQCheckError_SSN4(vm, 0); \
}

// @decomp va=0x140d19c70 symbol=SQEnt_HasKeyValue_SSN4 status=cleaned name=sub_140d19c70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQEnt_HasKeyValue_SSN4(SQVM_SSN4* vm)
{
    IServerEntVT_SSN4* ent;
    if (!sq_getentity_SSN4(vm, (void**)&ent))
        return -1;
    SQObject_SSN4* arg = &vm->m_pStackBase[1];
    const char* name = arg->m_pStr->m_szVal;
    u8 res = ent->v0e0(name, g_EventCtx_SSN4, 1);
    sq_pushbool_SSN4(vm, res);
    return SQCheckError_SSN4(vm, 1);
}

// @decomp va=0x140e650d0 symbol=SQEnt_HasNonZeroFloat1218_SSN4 status=cleaned name=sub_140e650d0 subsys=server_and_world
#pragma float_control(precise, on)
extern "C" DECOMP_NOINLINE s32 SQEnt_HasNonZeroFloat1218_SSN4(SQVM_SSN4* vm)
{
    u8* ent;
    if (!sq_getentity_SSN4(vm, (void**)&ent))
        return -1;
    sq_pushbool_SSN4(vm, *(f32*)(ent + 0x1218) != 0.0f);
    return SQCheckError_SSN4(vm, 1);
}
#pragma float_control(precise, off)

// ============================================================================
// Global Server & World Script Natives
// ============================================================================

// @decomp va=0x140c84670 symbol=SQWorld_EngineQuery1A0_SSN4 status=cleaned name=sub_140c84670 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQWorld_EngineQuery1A0_SSN4(SQVM_SSN4* vm)
{
    sq_pushbool_SSN4(vm, g_pEngineServer_SSN4->BoolQuery1A0());
    return SQCheckError_SSN4(vm, 1);
}

// @decomp va=0x140e61810 symbol=SQWorld_GetServerStr4E8_SSN4 status=cleaned name=sub_140e61810 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQWorld_GetServerStr4E8_SSN4(SQVM_SSN4* vm)
{
    sq_pushstring_SSN4(vm, g_pEngineServer_SSN4->GetServerStr4E8(), -1);
    return SQCheckError_SSN4(vm, 1);
}

// @decomp va=0x140e61950 symbol=SQWorld_EngineCheckStr40_SSN4 status=cleaned name=sub_140e61950 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQWorld_EngineCheckStr40_SSN4(SQVM_SSN4* vm)
{
    SQObject_SSN4* arg = &vm->m_pStackBase[1];
    const char* name = arg->m_pStr->m_szVal;
    u8 res = g_pEngineServer_SSN4->CheckStr40(name);
    sq_pushbool_SSN4(vm, res);
    return SQCheckError_SSN4(vm, 1);
}

// @decomp va=0x140e62820 symbol=SQWorld_PrivateMatchOp_SSN4 status=cleaned name=sub_140e62820 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQWorld_PrivateMatchOp_SSN4(SQVM_SSN4* vm)
{
    if (!g_pEngineServer_SSN4->IsPrivateMatch378())
        WarnMsg_SSN4("Should only be called in private matches.");
    else
        g_pEngineServer_SSN4->PrivateMatchAction640();
    return SQCheckError_SSN4(vm, 0);
}

// @decomp va=0x140e61790 symbol=SQWorld_ServerCommand_SSN4 status=cleaned name=sub_140e61790 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQWorld_ServerCommand_SSN4(SQVM_SSN4* vm)
{
    SQString_SSN4* str = vm->m_pStackBase[1].m_pStr;
    if (!g_pEngineServer_SSN4->ServerCmdC0(str->m_szVal))
        WarnMsg_SSN4("Unable to execute server command '%s'. See console for more info.", str->m_szVal);
    return SQCheckError_SSN4(vm, 0);
}

// @decomp va=0x140c862f0 symbol=SQWorld_PrecacheString_SSN4 status=cleaned name=sub_140c862f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQWorld_PrecacheString_SSN4(SQVM_SSN4* vm)
{
    const char* s = vm->m_pStackBase[1].m_pStr->m_szVal;
    if (s && s[0] != '\0')
        g_pStringTable_SSN4->AddString(true, s, -1, NULL);
    else
        WarnMsg_SSN4(g_szErrStr_SSN4);
    return SQCheckError_SSN4(vm, 0);
}

