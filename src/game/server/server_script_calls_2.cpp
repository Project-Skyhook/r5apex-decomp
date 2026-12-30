// Server-side Squirrel multi-argument entity and world native call wrappers.

#include "tier0/platform.h"
#include "vscript/native_calls.h"
#include "mathlib/vector.h"
#include <string.h>

struct SQString_SSC2
{
    u8 pad_00[0x40];
    char m_szVal[1];            // +0x40
};

struct SQObject_SSC2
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
                SQString_SSC2* m_pStr;
            };                  // +0x08
        };
        struct
        {
            u32 m_nVecType;     // +0x00
            Vector m_vecVal;    // +0x04..+0x0f
        };
    };
};

struct SQSharedState_SSC2
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SSC2
{
    u8 pad_00[0x58];
    SQObject_SSC2* m_pStackBase;  // +0x58
    SQSharedState_SSC2* m_pShared; // +0x60
};

struct CGlobalVars_SSC2
{
    u8 pad_00[0x10];
    f32 curtime;                // +0x10
};

struct IPhysObj_SSC2
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0;
    virtual void SetDamping(const f32* speed, const f32* rot) = 0; // +0xe8
};

struct IEntAction_SSC2
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v2a() = 0; virtual void v2b() = 0;
    virtual void v2c() = 0; virtual void v2d() = 0; virtual void v2e() = 0; virtual void v2f() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v3a() = 0; virtual void v3b() = 0;
    virtual void v3c() = 0; virtual void v3d() = 0; virtual void v3e() = 0; virtual void v3f() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v4a() = 0; virtual void v4b() = 0;
    virtual void v4c() = 0; virtual void v4d() = 0; virtual void v4e() = 0; virtual void v4f() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0;
    virtual void v58() = 0; virtual void v59() = 0; virtual void v5a() = 0; virtual void v5b() = 0;
    virtual void v5c() = 0; virtual void v5d() = 0; virtual void v5e() = 0; virtual void v5f() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v6a() = 0; virtual void v6b() = 0;
    virtual void v6c() = 0; virtual void v6d() = 0; virtual void v6e() = 0; virtual void v6f() = 0;
    virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0;
    virtual void v74() = 0; virtual void v75() = 0; virtual void v76() = 0; virtual void v77() = 0;
    virtual void v78() = 0; virtual void v79() = 0; virtual void v7a() = 0; virtual void v7b() = 0;
    virtual void v7c() = 0; virtual void v7d() = 0; virtual void v7e() = 0; virtual void v7f() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v8a() = 0; virtual void v8b() = 0;
    virtual void v8c() = 0; virtual void v8d() = 0; virtual void v8e() = 0; virtual void v8f() = 0;
    virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0; virtual void v93() = 0;
    virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0; virtual void v97() = 0;
    virtual void v98() = 0; virtual void v99() = 0; virtual void v9a() = 0; virtual void v9b() = 0;
    virtual void v9c() = 0; virtual void v9d() = 0; virtual void v9e() = 0; virtual void v9f() = 0;
    virtual void va0() = 0; virtual void va1() = 0; virtual void va2() = 0; virtual void va3() = 0;
    virtual void va4() = 0; virtual void va5() = 0; virtual void va6() = 0; virtual void va7() = 0;
    virtual void va8() = 0; virtual void va9() = 0; virtual void vaa() = 0; virtual void vab() = 0;
    virtual void vac() = 0; virtual void vad() = 0;
    virtual void OnScriptTrigger() = 0; // +0x570
};

struct IEngineSrv_SSC2
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void ClientSetSlotInt(u16 idx, s32 val) = 0; // +0x128
    virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v2a() = 0; virtual void v2b() = 0; virtual void v2c() = 0; virtual void v2d() = 0;
    virtual void v2e() = 0; virtual void v2f() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v3a() = 0; virtual void v3b() = 0; virtual void v3c() = 0; virtual void v3d() = 0;
    virtual void v3e() = 0; virtual void v3f() = 0; virtual void v40() = 0; virtual void v41() = 0;
    virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0; virtual void v45() = 0;
    virtual void v46() = 0; virtual void v47() = 0;
    virtual void SendStr3_240(const char* a, const char* b, const char* c) = 0; // +0x240
    virtual void v49() = 0; virtual void v4a() = 0; virtual void v4b() = 0; virtual void v4c() = 0;
    virtual void v4d() = 0; virtual void v4e() = 0; virtual void v4f() = 0; virtual void v50() = 0;
    virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0;
    virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0;
    virtual void v59() = 0; virtual void v5a() = 0; virtual void v5b() = 0; virtual void v5c() = 0;
    virtual void v5d() = 0; virtual void v5e() = 0; virtual void v5f() = 0; virtual void v60() = 0;
    virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0;
    virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0; virtual void v68() = 0;
    virtual void v69() = 0; virtual void v6a() = 0; virtual void v6b() = 0; virtual void v6c() = 0;
    virtual void v6d() = 0; virtual void v6e() = 0; virtual void v6f() = 0; virtual void v70() = 0;
    virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0;
    virtual void v75() = 0; virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0;
    virtual void v79() = 0; virtual void v7a() = 0; virtual void v7b() = 0; virtual void v7c() = 0;
    virtual void v7d() = 0; virtual void v7e() = 0; virtual void v7f() = 0; virtual void v80() = 0;
    virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0; virtual void v84() = 0;
    virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0; virtual void v88() = 0;
    virtual void v89() = 0; virtual void v8a() = 0; virtual void v8b() = 0; virtual void v8c() = 0;
    virtual void v8d() = 0; virtual void v8e() = 0; virtual void v8f() = 0; virtual void v90() = 0;
    virtual void SendIntStr_488(s32 a, const char* b) = 0; // +0x488
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v9a() = 0; virtual void v9b() = 0; virtual void v9c() = 0; virtual void v9d() = 0;
    virtual void v9e() = 0; virtual void v9f() = 0; virtual void va0() = 0; virtual void va1() = 0;
    virtual void va2() = 0; virtual void va3() = 0; virtual void va4() = 0; virtual void va5() = 0;
    virtual void va6() = 0; virtual void va7() = 0; virtual void va8() = 0; virtual void va9() = 0;
    virtual void vaa() = 0; virtual void vab() = 0; virtual void vac() = 0; virtual void vad() = 0;
    virtual void vae() = 0; virtual void vaf() = 0; virtual void vb0() = 0; virtual void vb1() = 0;
    virtual void vb2() = 0; virtual void vb3() = 0; virtual void vb4() = 0; virtual void vb5() = 0;
    virtual void vb6() = 0; virtual void vb7() = 0; virtual void vb8() = 0; virtual void vb9() = 0;
    virtual void vba() = 0; virtual void vbb() = 0; virtual void vbc() = 0; virtual void vbd() = 0;
    virtual void vbe() = 0; virtual void vbf() = 0; virtual void vc0() = 0; virtual void vc1() = 0;
    virtual void vc2() = 0; virtual void vc3() = 0; virtual void vc4() = 0; virtual void vc5() = 0;
    virtual void vc6() = 0; virtual void vc7() = 0; virtual void vc8() = 0; virtual void vc9() = 0;
    virtual void vca() = 0; virtual void vcb() = 0; virtual void vcc() = 0; virtual void vcd() = 0;
    virtual void vce() = 0; virtual void vcf() = 0; virtual void vd0() = 0; virtual void vd1() = 0;
    virtual void vd2() = 0; virtual void vd3() = 0; virtual void vd4() = 0; virtual void vd5() = 0;
    virtual void vd6() = 0; virtual void vd7() = 0; virtual void vd8() = 0; virtual void vd9() = 0;
    virtual void vda() = 0; virtual void vdb() = 0; virtual void vdc() = 0; virtual void vdd() = 0;
    virtual void vde() = 0;
    virtual void SendStr3_6F8(const char* a, const char* b, const char* c) = 0; // +0x6f8
};

extern "C" CGlobalVars_SSC2* g_pGlobals_SSC2;
extern "C" IEngineSrv_SSC2* g_pEngineServer_SSC2;
extern "C" void* g_pScriptNetDataGlobal_SSC2;
extern "C" void EntThinkTarget_SSC2(void* ent);


extern "C" s32 SQWorld_VMInt_SSC2(SQVM_SSC2* vm, s32 a);
extern "C" s32 SQWorld_VMInt2_SSC2(SQVM_SSC2* vm, s32 a, s32 b);
extern "C" s32 SQWorld_VM2Bool_SSC2(SQVM_SSC2* vm1, SQVM_SSC2* vm2, bool b);
extern "C" void SQWorld_Void0_SSC2();
extern "C" void SQWorld_Int1_SSC2(s32 a);
extern "C" void SQWorld_Str2_SSC2(const char* a, const char* b);
extern "C" void SQWorld_Str3_SSC2(const char* a, const char* b, const char* c);
extern "C" void SQWorld_Str2Float_SSC2(const char* a, const char* b, f32 c);
extern "C" void SQWorld_StrIntStr2_SSC2(const char* a, s32 b, const char* c, const char* d);
extern "C" void SQWorld_StrFloat2_SSC2(const char* a, f32 b, f32 c);
extern "C" void SQWorld_Int2Bool_SSC2(s32 a, s32 b, bool c);
extern "C" void SQWorld_VecFloat4_SSC2(const Vector* v, f32 a, f32 b, f32 c, f32 d);
extern "C" void SQWorld_Vec4Float_SSC2(const Vector* v1, const Vector* v2, const Vector* v3, const Vector* v4, f32 a);
extern "C" void SQWorld_Str2Int_SSC2(const char* fmt, const char* s, s32 a);
extern "C" void SQWorld_Int9_SSC2(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern "C" void SQWorld_FlagVecIntFloatNull_SSC2(u32 flags, const Vector* v, s32 a, f32 b, void* p1, s32 zero, void* p2);
extern "C" void SQWorld_FmtBuf_SSC2(char* buf, s32 sz, const char* fmt, const char* s);
extern "C" void SQWorld_VecPtr_SSC2(const Vector* v);
extern "C" s32 SQWorld_VMFinish_SSC2(SQVM_SSC2* vm);
extern "C" bool SQNetData_LookupKey_SSC2(const char* key, s32* outIdx);
extern "C" void SQNetData_SetFloat2_SSC2(void* obj, const char* key, s32 idx, f32 a, f32 b);
extern "C" void SQNetData_SetFloat1_SSC2(void* obj, const char* key, s32 idx, f32 a);
extern "C" void SQNetData_SetInt1_SSC2(void* obj, const char* key, s32 idx, s32 a);

extern "C" void SQEnt_IntVec_SSC2(void* ent, s32 a, const Vector* v);
extern "C" void SetEntityNetworkFlag_140E460D0(void* ent, bool b, u32 mask);
extern "C" void NetVar_SetFlagBit48_140D12080(void* ent, bool b, u32 mask);
extern "C" void SQEnt_Int1_140B62290(void* ent, s32 a);
extern "C" void SQEnt_Int1_140B59DB0(void* ent, s32 a);
extern "C" void SetCollisionFlags_140B72A90(void* ent, s32 a);
extern "C" void SetCollisionType_140B72690(void* ent, s32 a);
extern "C" void SQEnt_Int1B_SSC2(void* ent, s32 a);
extern "C" void SQEnt_Int2_SSC2(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Void_SSC2(void* ent);
extern "C" void SQEnt_Int2Vec_SSC2(void* ent, s32 a, s32 b, const Vector* v);
extern "C" void SQEnt_Call7_SSC2(void* ent, s32 a, s32 b, bool c, s32 d, f32 e, s32 f, bool g);
extern "C" void SQEnt_SetNextThink_SSC2(void* ent, f32 t, void* ctx);
extern "C" void SQEnt_Vec2_SSC2(void* ent, const Vector* a, const Vector* b);
extern "C" void SQEnt_VecPtr_140D026B0(void* ent, const Vector* v);
extern "C" void SQEnt_VecPtr_140D018F0(void* ent, const Vector* v);
extern "C" void SQEnt_TimeIntVecIntBool_SSC2(void* ent, f32 t, s32 a, const Vector* v, s32 b, bool c);
extern "C" void SQEnt_StrVec2Float_SSC2(void* ent, const char* s, const Vector* v1, const Vector* v2, f32 f);
extern "C" void SQEnt_IntFloat2_SSC2(void* ent, s32 a, f32 b, f32 c);
extern "C" void SQEnt_VecStr_SSC2(void* ent, const Vector* v, const char* s);
extern "C" void SQEnt_VMPtr_SSC2(void* ent, SQVM_SSC2* vm, void* sub);
extern "C" void SQEnt_Int3Bool_SSC2(void* ent, s32 a, s32 b, s32 c, bool d);
extern "C" void SQEnt_Float6_SSC2(void* ent, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern "C" void SQEnt_Float5_SSC2(void* ent, f32 a, f32 b, f32 c, f32 d, f32 e);
extern "C" void SQEnt_IntFloat_SSC2(void* ent, s32 a, f32 b);
extern "C" void SQEnt_StrFloat3_SSC2(void* ent, const char* s, f32 a, f32 b, f32 c);
extern "C" void SQEnt_FloatIntBool_SSC2(void* ent, f32 a, s32 b, bool c);
extern "C" void SQEnt_Byte3_SSC2(void* ent, u32 a, u32 b, u32 c);
extern "C" void SQEnt_U16_SSC2(void* ent, u32 a);
extern "C" void SQEnt_IntBool_SSC2(void* ent, s32 a, bool b);
extern "C" void SQEnt_Bool1_SSC2(void* ent, bool b);
extern "C" void SQEnt_Str2Int_SSC2(void* ent, const char* a, const char* b, s32 c);
extern "C" void SQEnt_GetVecPair_SSC2(void* ent, Vector* outVec, void* sub);
extern "C" void SQEnt_StrNCopy_SSC2(char* dst, const char* src, u64 n);

static FORCEINLINE s32 SQCheckError_SSC2(SQVM_SSC2* vm, s32 retCount)
{
    SQSharedState_SSC2* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQCheckErrorRet_SSC2(SQVM_SSC2* vm, s32 ret)
{
    SQSharedState_SSC2* shared = vm->m_pShared;
    if (shared->m_bHasError != 0)
    {
        ScriptNative::PopPendingError(shared->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

static FORCEINLINE s32 SQGetInt_SSC2(SQObject_SSC2* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQGetFloat_SSC2(SQObject_SSC2* arg)
{
    return (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}

// ============================================================================
// World Multi-Argument Native Calls
// ============================================================================

// @decomp va=0x140c7d840 symbol=SQ_WorldVMInt_0x140c7d840 status=cleaned name=sub_140c7d840 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldVMInt_0x140c7d840(SQVM_SSC2* vm)
{
    s32 ret = SQWorld_VMInt_SSC2(vm, 0);
    return SQCheckErrorRet_SSC2(vm, ret);
}

// @decomp va=0x140c7d880 symbol=SQ_WorldVMInt_0x140c7d880 status=cleaned name=sub_140c7d880 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldVMInt_0x140c7d880(SQVM_SSC2* vm)
{
    s32 ret = SQWorld_VMInt_SSC2(vm, 2);
    return SQCheckErrorRet_SSC2(vm, ret);
}

// @decomp va=0x140c82170 symbol=SQ_WorldStrIntStr2_0x140c82170 status=cleaned name=sub_140c82170 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldStrIntStr2_0x140c82170(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 b = SQGetInt_SSC2(&base[2]);
    SQWorld_StrIntStr2_SSC2(base[1].m_pStr->m_szVal, b, base[3].m_pStr->m_szVal, base[4].m_pStr->m_szVal);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140c82620 symbol=SQ_WorldStr2_0x140c82620 status=cleaned name=sub_140c82620 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldStr2_0x140c82620(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    SQWorld_Str2_SSC2(base[1].m_pStr->m_szVal, base[2].m_pStr->m_szVal);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140c84c90 symbol=SQ_WorldStr2Float_0x140c84c90 status=cleaned name=sub_140c84c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldStr2Float_0x140c84c90(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f = SQGetFloat_SSC2(&base[3]);
    SQWorld_Str2Float_SSC2(base[1].m_pStr->m_szVal, base[2].m_pStr->m_szVal, f);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140c85150 symbol=SQ_WorldFlagVecFloat_0x140c85150 status=cleaned name=sub_140c85150 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldFlagVecFloat_0x140c85150(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f2 = SQGetFloat_SSC2(&base[5]);
    f32 f1 = SQGetFloat_SSC2(&base[4]);
    s32 i2 = SQGetInt_SSC2(&base[2]);
    s32 i1 = SQGetInt_SSC2(&base[1]);
    SQWorld_FlagVecIntFloatNull_SSC2((u32)(i1 | i2), &base[3].m_vecVal, (s32)f1, f2, NULL, 0, NULL);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140c89fa0 symbol=SQ_WorldNetDataFloat2_0x140c89fa0 status=cleaned name=sub_140c89fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldNetDataFloat2_0x140c89fa0(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f2 = SQGetFloat_SSC2(&base[3]);
    f32 f1 = SQGetFloat_SSC2(&base[2]);
    const char* key = base[1].m_pStr->m_szVal;
    s32 idx;
    if (SQNetData_LookupKey_SSC2(key, &idx))
        SQNetData_SetFloat2_SSC2(g_pScriptNetDataGlobal_SSC2, key, idx, f1, f2);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140c8a060 symbol=SQ_WorldNetDataFloat1_0x140c8a060 status=cleaned name=sub_140c8a060 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldNetDataFloat1_0x140c8a060(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f1 = SQGetFloat_SSC2(&base[2]);
    const char* key = base[1].m_pStr->m_szVal;
    s32 idx;
    if (SQNetData_LookupKey_SSC2(key, &idx))
        SQNetData_SetFloat1_SSC2(g_pScriptNetDataGlobal_SSC2, key, idx, f1);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140c8a100 symbol=SQ_WorldNetDataInt1_0x140c8a100 status=cleaned name=sub_140c8a100 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldNetDataInt1_0x140c8a100(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 val = SQGetInt_SSC2(&base[2]);
    const char* key = base[1].m_pStr->m_szVal;
    s32 idx;
    if (SQNetData_LookupKey_SSC2(key, &idx))
        SQNetData_SetInt1_SSC2(g_pScriptNetDataGlobal_SSC2, key, idx, val);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d10be0 symbol=SQ_WorldOptVec_0x140d10be0 status=cleaned name=sub_140d10be0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldOptVec_0x140d10be0(SQVM_SSC2* vm)
{
    SQObject_SSC2* arg = &vm->m_pStackBase[1];
    SQWorld_VecPtr_SSC2((arg->m_nVecType == 0x40000u) ? &arg->m_vecVal : NULL);
    s32 ret = SQWorld_VMFinish_SSC2(vm);
    return SQCheckErrorRet_SSC2(vm, ret);
}

// @decomp va=0x140d24e20 symbol=SQ_WorldVoid0_0x140d24e20 status=cleaned name=sub_140d24e20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldVoid0_0x140d24e20(SQVM_SSC2* vm)
{
    SQWorld_Void0_SSC2();
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d256b0 symbol=SQ_WorldInt2Bool_0x140d256b0 status=cleaned name=sub_140d256b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldInt2Bool_0x140d256b0(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 c = base[3].m_nInt;
    s32 b = SQGetInt_SSC2(&base[2]);
    s32 a = SQGetInt_SSC2(&base[1]);
    SQWorld_Int2Bool_SSC2(a, b, c != 0);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d25cc0 symbol=SQ_WorldStrFloat2_0x140d25cc0 status=cleaned name=sub_140d25cc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldStrFloat2_0x140d25cc0(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f2 = SQGetFloat_SSC2(&base[3]);
    f32 f1 = SQGetFloat_SSC2(&base[2]);
    SQWorld_StrFloat2_SSC2(base[1].m_pStr->m_szVal, f1, f2);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e5f7c0 symbol=SQ_WorldVM2Bool1_0x140e5f7c0 status=cleaned name=sub_140e5f7c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldVM2Bool1_0x140e5f7c0(SQVM_SSC2* vm)
{
    s32 ret = SQWorld_VM2Bool_SSC2(vm, vm, true);
    return SQCheckErrorRet_SSC2(vm, ret);
}

// @decomp va=0x140e5f800 symbol=SQ_WorldVM2Bool0_0x140e5f800 status=cleaned name=sub_140e5f800 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldVM2Bool0_0x140e5f800(SQVM_SSC2* vm)
{
    s32 ret = SQWorld_VM2Bool_SSC2(vm, vm, false);
    return SQCheckErrorRet_SSC2(vm, ret);
}

// @decomp va=0x140e61730 symbol=SQ_WorldStr3_0x140e61730 status=cleaned name=sub_140e61730 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldStr3_0x140e61730(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    SQWorld_Str3_SSC2(base[1].m_pStr->m_szVal, base[2].m_pStr->m_szVal, base[3].m_pStr->m_szVal);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e61ab0 symbol=SQ_WorldVecFloat4_0x140e61ab0 status=cleaned name=sub_140e61ab0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldVecFloat4_0x140e61ab0(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f4 = SQGetFloat_SSC2(&base[5]);
    f32 f3 = SQGetFloat_SSC2(&base[4]);
    f32 f2 = SQGetFloat_SSC2(&base[3]);
    f32 f1 = SQGetFloat_SSC2(&base[2]);
    SQWorld_VecFloat4_SSC2(&base[1].m_vecVal, f1, f2, f3, f4);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e628f0 symbol=SQ_WorldFmtBuf_0x140e628f0 status=cleaned name=sub_140e628f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldFmtBuf_0x140e628f0(SQVM_SSC2* vm)
{
    char buf[0x400];
    SQWorld_FmtBuf_SSC2(buf, 0x400, "Script: %s", vm->m_pStackBase[1].m_pStr->m_szVal);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e62d80 symbol=SQ_WorldStr2Int_0x140e62d80 status=cleaned name=sub_140e62d80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldStr2Int_0x140e62d80(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 a = SQGetInt_SSC2(&base[2]);
    SQWorld_Str2Int_SSC2("script.%s:%i|c", base[1].m_pStr->m_szVal, a);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e62e40 symbol=SQ_EngineIntStr_0x140e62e40 status=cleaned name=sub_140e62e40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EngineIntStr_0x140e62e40(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 a = SQGetInt_SSC2(&base[1]);
    g_pEngineServer_SSC2->SendIntStr_488(a, base[2].m_pStr->m_szVal);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e62eb0 symbol=SQ_WorldInt9_0x140e62eb0 status=cleaned name=sub_140e62eb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldInt9_0x140e62eb0(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 i9 = SQGetInt_SSC2(&base[9]);
    s32 i8 = SQGetInt_SSC2(&base[8]);
    s32 i7 = SQGetInt_SSC2(&base[7]);
    s32 i6 = SQGetInt_SSC2(&base[6]);
    s32 i5 = SQGetInt_SSC2(&base[5]);
    s32 i4 = SQGetInt_SSC2(&base[4]);
    s32 i3 = SQGetInt_SSC2(&base[3]);
    s32 i2 = SQGetInt_SSC2(&base[2]);
    s32 i1 = SQGetInt_SSC2(&base[1]);
    SQWorld_Int9_SSC2(i1, i2, i3, i4, i5, i6, i7, i8, i9);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e638b0 symbol=SQ_WorldVec4Float_0x140e638b0 status=cleaned name=sub_140e638b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldVec4Float_0x140e638b0(SQVM_SSC2* vm)
{
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f = SQGetFloat_SSC2(&base[5]);
    SQWorld_Vec4Float_SSC2(&base[1].m_vecVal, &base[2].m_vecVal, &base[3].m_vecVal, &base[4].m_vecVal, f);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e641e0 symbol=SQ_WorldInt1_0x140e641e0 status=cleaned name=sub_140e641e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_WorldInt1_0x140e641e0(SQVM_SSC2* vm)
{
    s32 a = SQGetInt_SSC2(&vm->m_pStackBase[1]);
    SQWorld_Int1_SSC2(a);
    return SQCheckError_SSC2(vm, 0);
}

// ============================================================================
// Entity Multi-Argument & Sub-Object Native Calls
// ============================================================================

// @decomp va=0x140c8b550 symbol=SQ_EntIntVec_0x140c8b550 status=cleaned name=sub_140c8b550 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIntVec_0x140c8b550(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 a = SQGetInt_SSC2(&base[1]);
    SQEnt_IntVec_SSC2(ent, a, &base[2].m_vecVal);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d12920 symbol=SQ_EntBoolMask_0x140d12920 status=cleaned name=sub_140d12920 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntBoolMask_0x140d12920(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SetEntityNetworkFlag_140E460D0(ent, vm->m_pStackBase[1].m_nInt != 0, 0x1000000u);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d13030 symbol=SQ_EntIntZero_0x140d13030 status=cleaned name=sub_140d13030 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIntZero_0x140d13030(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQEnt_Int1_140B62290(ent, 0);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d13390 symbol=SQ_EntPhysDamping_0x140d13390 status=cleaned name=sub_140d13390 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntPhysDamping_0x140d13390(SQVM_SSC2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 r = SQGetFloat_SSC2(&base[2]);
    f32 s = SQGetFloat_SSC2(&base[1]);
    f32 rot = r;
    f32 spd = s;
    IPhysObj_SSC2* phys = *(IPhysObj_SSC2**)(ent + 0x3b8);
    if (phys)
        phys->SetDamping(&spd, &rot);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d13600 symbol=SQ_EntIntConst_0x140d13600 status=cleaned name=sub_140d13600 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIntConst_0x140d13600(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQEnt_Int1_140B59DB0(ent, 0x4000);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d194a0 symbol=SQ_EntIntConst_0x140d194a0 status=cleaned name=sub_140d194a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIntConst_0x140d194a0(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQEnt_Int1_140B59DB0(ent, 0x2000);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d19500 symbol=SQ_EntIntConst_0x140d19500 status=cleaned name=sub_140d19500 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIntConst_0x140d19500(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQEnt_Int1_140B59DB0(ent, 0x1000);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d137c0 symbol=SQ_EntSetModeNotify_0x140d137c0 status=cleaned name=sub_140d137c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetModeNotify_0x140d137c0(SQVM_SSC2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    if (*(s32*)(ent + 0xec) != 3)
    {
        *(s32*)(ent + 0xec) = 3;
        SQEnt_Void_SSC2(ent);
    }
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d13830 symbol=SQ_EntSetModeNotify_0x140d13830 status=cleaned name=sub_140d13830 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetModeNotify_0x140d13830(SQVM_SSC2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    if (*(s32*)(ent + 0xec) != 4)
    {
        *(s32*)(ent + 0xec) = 4;
        SQEnt_Void_SSC2(ent);
    }
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d13ea0 symbol=SQ_EntCollBitOr_0x140d13ea0 status=cleaned name=sub_140d13ea0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCollBitOr_0x140d13ea0(SQVM_SSC2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8* coll = ent + 0x328;
    SetCollisionFlags_140B72A90(coll, *(u32*)(coll + 0x28) | (1u << 0x11));
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d1f500 symbol=SQ_EntCollBitClear_0x140d1f500 status=cleaned name=sub_140d1f500 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCollBitClear_0x140d1f500(SQVM_SSC2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8* coll = ent + 0x328;
    SetCollisionFlags_140B72A90(coll, *(u32*)(coll + 0x28) & ~(1u << 0x12));
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d1f560 symbol=SQ_EntCollBitOr_0x140d1f560 status=cleaned name=sub_140d1f560 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCollBitOr_0x140d1f560(SQVM_SSC2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8* coll = ent + 0x328;
    SetCollisionFlags_140B72A90(coll, *(u32*)(coll + 0x28) | (1u << 0x12));
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e65e80 symbol=SQ_EntCollBitOr_0x140e65e80 status=cleaned name=sub_140e65e80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCollBitOr_0x140e65e80(SQVM_SSC2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    u8* coll = ent + 0x328;
    SetCollisionFlags_140B72A90(coll, *(u32*)(coll + 0x28) | (1u << 0x14));
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d15ae0 symbol=SQ_EntInt2Vec_0x140d15ae0 status=cleaned name=sub_140d15ae0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntInt2Vec_0x140d15ae0(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 b = SQGetInt_SSC2(&base[2]);
    s32 a = SQGetInt_SSC2(&base[1]);
    SQEnt_Int2Vec_SSC2(ent, a, b, &base[3].m_vecVal);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d15b70 symbol=SQ_EntCall7_0x140d15b70 status=cleaned name=sub_140d15b70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCall7_0x140d15b70(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 g = base[7].m_nInt;
    s32 f = SQGetInt_SSC2(&base[6]);
    f32 e = SQGetFloat_SSC2(&base[5]);
    s32 d = SQGetInt_SSC2(&base[4]);
    s32 c = base[3].m_nInt;
    s32 b = SQGetInt_SSC2(&base[2]);
    s32 a = SQGetInt_SSC2(&base[1]);
    SQEnt_Call7_SSC2(ent, a, b, c != 0, d, e, f, g != 0);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d16d50 symbol=SQ_EntSubBoolConst_0x140d16d50 status=cleaned name=sub_140d16d50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSubBoolConst_0x140d16d50(SQVM_SSC2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    NetVar_SetFlagBit48_140D12080(ent + 0xaa8, vm->m_pStackBase[1].m_nInt != 0, 2);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d16dc0 symbol=SQ_EntSubBoolConst_0x140d16dc0 status=cleaned name=sub_140d16dc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSubBoolConst_0x140d16dc0(SQVM_SSC2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    NetVar_SetFlagBit48_140D12080(ent + 0xaa8, vm->m_pStackBase[1].m_nInt != 0, 1);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d16e30 symbol=SQ_EntSubBoolConst_0x140d16e30 status=cleaned name=sub_140d16e30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSubBoolConst_0x140d16e30(SQVM_SSC2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    NetVar_SetFlagBit48_140D12080(ent + 0xaa8, vm->m_pStackBase[1].m_nInt != 0, 0);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d18580 symbol=SQ_EntThinkNow_0x140d18580 status=cleaned name=sub_140d18580 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntThinkNow_0x140d18580(SQVM_SSC2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    SQEnt_SetNextThink_SSC2(ent, g_pGlobals_SSC2->curtime, NULL);
    *(f32*)(ent + 0x80) = g_pGlobals_SSC2->curtime;
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d18a30 symbol=SQ_EntSetSolidBounds_0x140d18a30 status=cleaned name=sub_140d18a30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetSolidBounds_0x140d18a30(SQVM_SSC2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    SQObject_SSC2* base = vm->m_pStackBase;
    SetCollisionType_140B72690(ent + 0x328, 2);
    SQEnt_Vec2_SSC2(ent + 0x328, &base[1].m_vecVal, &base[2].m_vecVal);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d18c80 symbol=SQ_EntVCall570_0x140d18c80 status=cleaned name=sub_140d18c80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntVCall570_0x140d18c80(SQVM_SSC2* vm)
{
    IEntAction_SSC2* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    ent->OnScriptTrigger();
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d19280 symbol=SQ_EntInt2Zero_0x140d19280 status=cleaned name=sub_140d19280 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntInt2Zero_0x140d19280(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQEnt_Int2_SSC2(ent, 0, 0);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d19440 symbol=SQ_EntCollSet8000_0x140d19440 status=cleaned name=sub_140d19440 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCollSet8000_0x140d19440(SQVM_SSC2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    SetCollisionFlags_140B72A90(ent + 0x328, 0x8000);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d1b3f0 symbol=SQ_EntCollVec2_0x140d1b3f0 status=cleaned name=sub_140d1b3f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntCollVec2_0x140d1b3f0(SQVM_SSC2* vm)
{
    u8* ent;
    if (!ScriptNative::GetReceiver(vm, (void**)&ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    SQEnt_Vec2_SSC2(ent + 0x328, &base[1].m_vecVal, &base[2].m_vecVal);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d1bad0 symbol=SQ_EntFloat3Vec_0x140d1bad0 status=cleaned name=sub_140d1bad0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntFloat3Vec_0x140d1bad0(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 z = SQGetFloat_SSC2(&base[3]);
    f32 y = SQGetFloat_SSC2(&base[2]);
    f32 x = SQGetFloat_SSC2(&base[1]);
    Vector v;
    v.x = x;
    v.y = y;
    v.z = z;
    SQEnt_VecPtr_140D026B0(ent, &v);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d21ee0 symbol=SQ_EntTimeIntVecInt0_0x140d21ee0 status=cleaned name=sub_140d21ee0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntTimeIntVecInt0_0x140d21ee0(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 b = SQGetInt_SSC2(&base[3]);
    s32 a = SQGetInt_SSC2(&base[1]);
    SQEnt_TimeIntVecIntBool_SSC2(ent, g_pGlobals_SSC2->curtime, a, &base[2].m_vecVal, b, false);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d21f80 symbol=SQ_EntTimeIntVecInt1_0x140d21f80 status=cleaned name=sub_140d21f80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntTimeIntVecInt1_0x140d21f80(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 b = SQGetInt_SSC2(&base[3]);
    s32 a = SQGetInt_SSC2(&base[1]);
    SQEnt_TimeIntVecIntBool_SSC2(ent, g_pGlobals_SSC2->curtime, a, &base[2].m_vecVal, b, true);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d23160 symbol=SQ_EntStrVec2Float_0x140d23160 status=cleaned name=sub_140d23160 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStrVec2Float_0x140d23160(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f = SQGetFloat_SSC2(&base[4]);
    SQEnt_StrVec2Float_SSC2(ent, base[1].m_pStr->m_szVal, &base[2].m_vecVal, &base[3].m_vecVal, f);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d23710 symbol=SQ_EntIntFloat2_0x140d23710 status=cleaned name=sub_140d23710 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntIntFloat2_0x140d23710(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f2 = SQGetFloat_SSC2(&base[3]);
    f32 f1 = SQGetFloat_SSC2(&base[2]);
    s32 a = SQGetInt_SSC2(&base[1]);
    SQEnt_IntFloat2_SSC2(ent, a, f1, f2);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140d26230 symbol=SQ_EntVecStr_0x140d26230 status=cleaned name=sub_140d26230 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntVecStr_0x140d26230(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    SQEnt_VecStr_SSC2(ent, &base[1].m_vecVal, base[2].m_pStr->m_szVal);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e5c120 symbol=SQ_EntScopedVMCall_0x140e5c120 status=cleaned name=sub_140e5c120 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntScopedVMCall_0x140e5c120(SQVM_SSC2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    *(u8*)(ent + 0x610d) = 1;
    SQEnt_VMPtr_SSC2(ent, vm, ent + 0x1688);
    *(u8*)(ent + 0x610d) = 0;
    return SQCheckError_SSC2(vm, 1);
}

// @decomp va=0x140e65430 symbol=SQ_EntInt3Bool1_0x140e65430 status=cleaned name=sub_140e65430 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntInt3Bool1_0x140e65430(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 c = SQGetInt_SSC2(&base[3]);
    s32 b = SQGetInt_SSC2(&base[2]);
    s32 a = SQGetInt_SSC2(&base[1]);
    SQEnt_Int3Bool_SSC2(ent, a, b, c, true);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e654d0 symbol=SQ_EntInt3Bool0_0x140e654d0 status=cleaned name=sub_140e654d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntInt3Bool0_0x140e654d0(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 c = SQGetInt_SSC2(&base[3]);
    s32 b = SQGetInt_SSC2(&base[2]);
    s32 a = SQGetInt_SSC2(&base[1]);
    SQEnt_Int3Bool_SSC2(ent, a, b, c, false);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e65d80 symbol=SQ_EntFloat6_0x140e65d80 status=cleaned name=sub_140e65d80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntFloat6_0x140e65d80(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f6 = SQGetFloat_SSC2(&base[6]);
    f32 f5 = SQGetFloat_SSC2(&base[5]);
    f32 f4 = SQGetFloat_SSC2(&base[4]);
    f32 f3 = SQGetFloat_SSC2(&base[3]);
    f32 f2 = SQGetFloat_SSC2(&base[2]);
    f32 f1 = SQGetFloat_SSC2(&base[1]);
    SQEnt_Float6_SSC2(ent, f1, f2, f3, f4, f5, f6);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e66420 symbol=SQ_EntSetThinkNow_0x140e66420 status=cleaned name=sub_140e66420 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSetThinkNow_0x140e66420(SQVM_SSC2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    *(void**)(ent + 0x38) = (void*)&EntThinkTarget_SSC2;
    SQEnt_SetNextThink_SSC2(ent, g_pGlobals_SSC2->curtime, NULL);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e68e70 symbol=SQ_EntFloat5_0x140e68e70 status=cleaned name=sub_140e68e70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntFloat5_0x140e68e70(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f5 = SQGetFloat_SSC2(&base[5]);
    f32 f4 = SQGetFloat_SSC2(&base[4]);
    f32 f3 = SQGetFloat_SSC2(&base[3]);
    f32 f2 = SQGetFloat_SSC2(&base[2]);
    f32 f1 = SQGetFloat_SSC2(&base[1]);
    SQEnt_Float5_SSC2(ent, f1, f2, f3, f4, f5);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e6d7d0 symbol=SQ_EntConstIntFloat_0x140e6d7d0 status=cleaned name=sub_140e6d7d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntConstIntFloat_0x140e6d7d0(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    f32 f = SQGetFloat_SSC2(&vm->m_pStackBase[1]);
    SQEnt_IntFloat_SSC2(ent, 8, f);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e6d850 symbol=SQ_EntStrFloat3_0x140e6d850 status=cleaned name=sub_140e6d850 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStrFloat3_0x140e6d850(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    f32 f3 = SQGetFloat_SSC2(&base[4]);
    f32 f2 = SQGetFloat_SSC2(&base[3]);
    f32 f1 = SQGetFloat_SSC2(&base[2]);
    SQEnt_StrFloat3_SSC2(ent, base[1].m_pStr->m_szVal, f1, f2, f3);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e703f0 symbol=SQ_EntFloatIntBoolZero_0x140e703f0 status=cleaned name=sub_140e703f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntFloatIntBoolZero_0x140e703f0(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQEnt_FloatIntBool_SSC2(ent, 0.0f, 0, false);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e704c0 symbol=SQ_EntFloatZeroBool_0x140e704c0 status=cleaned name=sub_140e704c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntFloatZeroBool_0x140e704c0(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 b = base[2].m_nInt;
    f32 f = SQGetFloat_SSC2(&base[1]);
    SQEnt_FloatIntBool_SSC2(ent, f, 0, b != 0);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e71a20 symbol=SQ_EntByte3_0x140e71a20 status=cleaned name=sub_140e71a20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntByte3_0x140e71a20(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 c = SQGetInt_SSC2(&base[3]);
    s32 b = SQGetInt_SSC2(&base[2]);
    s32 a = SQGetInt_SSC2(&base[1]);
    SQEnt_Byte3_SSC2(ent, (u8)a, (u8)b, (u8)c);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e74f00 symbol=SQ_EntU16_0x140e74f00 status=cleaned name=sub_140e74f00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntU16_0x140e74f00(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    s32 a = SQGetInt_SSC2(&vm->m_pStackBase[1]);
    SQEnt_U16_SSC2(ent, (u16)a);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e74f70 symbol=SQ_EntZeroBool1_0x140e74f70 status=cleaned name=sub_140e74f70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntZeroBool1_0x140e74f70(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQEnt_IntBool_SSC2(ent, 0, true);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e78740 symbol=SQ_EntUnlockViewAngles_0x140e78740 status=cleaned name=sub_140e78740 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntUnlockViewAngles_0x140e78740(SQVM_SSC2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    SQEnt_Bool1_SSC2(ent, true);
    *(u8*)(ent + 0x6d54) = 0;
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e78e40 symbol=SQ_EntStr2Int_0x140e78e40 status=cleaned name=sub_140e78e40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntStr2Int_0x140e78e40(SQVM_SSC2* vm)
{
    void* ent;
    if (!ScriptNative::GetReceiver(vm, &ent))
        return -1;
    SQObject_SSC2* base = vm->m_pStackBase;
    s32 c = SQGetInt_SSC2(&base[3]);
    SQEnt_Str2Int_SSC2(ent, base[1].m_pStr->m_szVal, base[2].m_pStr->m_szVal, c);
    return SQCheckError_SSC2(vm, 0);
}

// @decomp va=0x140e7a460 symbol=SQ_EntSnapYawOnly_0x140e7a460 status=cleaned name=sub_140e7a460 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EntSnapYawOnly_0x140e7a460(SQVM_SSC2* vm)
{
    void* rawEnt;
    if (!ScriptNative::GetReceiver(vm, &rawEnt))
        return -1;
    u8* ent = (u8*)rawEnt;
    Vector ang;
    SQEnt_GetVecPair_SSC2(ent, &ang, ent + 0x5e60);
    ang.x = 0.0f;
    ang.z = 0.0f;
    SQEnt_VecPtr_140D018F0(ent, &ang);
    return SQCheckError_SSC2(vm, 0);
}
