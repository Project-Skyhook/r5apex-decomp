// Server-side entity operations, trace filter predicates, save/restore data ops,
// entity factory wrappers, trigger helpers, and scalar deleting destructors.

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <string.h>

struct IVTable20_SEO2
{
    virtual void* v00() = 0;
    virtual void* v01() = 0;
    virtual void* v02() = 0;
    virtual void* v03() = 0;
    virtual void* v04() = 0;
    virtual void* v05() = 0;
    virtual void* v06() = 0;
    virtual void* v07() = 0;
    virtual void* v08(void* a1) = 0;                    // +0x40
    virtual void* v09(void* a1) = 0;                    // +0x48
    virtual void* v0a(void* a1, s32 a2) = 0;            // +0x50
    virtual void* v0b() = 0;
    virtual void* v0c(void* a1, s32 a2) = 0;            // +0x60
    virtual void* v0d() = 0;
    virtual void* v0e() = 0;                            // +0x70
    virtual void* v0f() = 0;
    virtual void* v10(void* a1, s32 a2, s32 a3) = 0;    // +0x80
};

struct IGlobalEntList_SEO2
{
    virtual void* v00();                                // +0x00
    virtual void* v01();                                // +0x08
    virtual void* v02();                                // +0x10
    virtual void* v03();                                // +0x18
};

struct IGlobalEntList3_SEO2
{
    virtual void* v00() = 0;                            // +0x00
    virtual void* v01() = 0;                            // +0x08
    virtual void* v02() = 0;                            // +0x10
    virtual void* v03(s32 a1, s32 a2) = 0;              // +0x18
};

struct IGlobalEntList0_SEO2
{
    virtual void* v00() = 0;                            // +0x00
    virtual void* v01() = 0;                            // +0x08
    virtual void* v02() = 0;                            // +0x10
    virtual void* v03() = 0;                            // +0x18
};

struct IEngineServer_SEO2
{
    virtual void* v00() = 0; virtual void* v01() = 0; virtual void* v02() = 0; virtual void* v03() = 0;
    virtual void* v04() = 0; virtual void* v05() = 0; virtual void* v06() = 0; virtual void* v07() = 0;
    virtual void* v08(void* a1) = 0;                    // +0x40
    virtual void* v09(void* a1) = 0;                    // +0x48
    virtual void* v0a() = 0; virtual void* v0b() = 0; virtual void* v0c() = 0; virtual void* v0d() = 0;
    virtual void* v0e() = 0; virtual void* v0f() = 0; virtual void* v10() = 0; virtual void* v11() = 0;
    virtual void* v12() = 0; virtual void* v13() = 0; virtual void* v14() = 0; virtual void* v15() = 0;
    virtual void* v16() = 0;
    virtual void* v17(void* a1) = 0;                    // +0xb8
};

struct IEngineServerEx_SEO2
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
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0;
    virtual void* ClientConVarOp(s32 idx, u32 flag) = 0; // +0x218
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
    virtual u64* GetVec16(void* a1) = 0;                 // +0x3c0
};

struct IEntBigVT_SEO2
{
    virtual void v00() = 0;
    virtual void* Dtor1(u32 flags) = 0;                  // +0x08
    virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0;
    virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0; virtual void v09() = 0;
    virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c(u32 a) = 0;                         // +0x60
    virtual void v0d() = 0;
    virtual void* GetEntity70() = 0;                     // +0x70
    virtual void v0f() = 0; virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0;
    virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0;
    virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0;
    virtual void v1b() = 0; virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0;
    virtual void v1f() = 0; virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0;
    virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0;
    virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0; virtual void v2a() = 0;
    virtual void v2b() = 0; virtual void v2c() = 0; virtual void v2d() = 0; virtual void v2e() = 0;
    virtual void v2f() = 0; virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0;
    virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0; virtual void v3a() = 0;
    virtual void v3b() = 0; virtual void v3c() = 0; virtual void v3d() = 0; virtual void v3e() = 0;
    virtual void v3f() = 0; virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0;
    virtual void v43() = 0; virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0;
    virtual void v47() = 0; virtual void v48() = 0; virtual void v49() = 0; virtual void v4a() = 0;
    virtual void v4b() = 0; virtual void v4c() = 0; virtual void v4d() = 0; virtual void v4e() = 0;
    virtual void v4f() = 0; virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0;
    virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0;
    virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0; virtual void v5a() = 0;
    virtual void v5b() = 0; virtual void v5c() = 0;
    virtual u8 IsPlayer() = 0;                           // +0x2e8
    virtual void v5e() = 0; virtual void v5f() = 0; virtual void v60() = 0; virtual void v61() = 0;
    virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0; virtual void v65() = 0;
    virtual void v66() = 0; virtual void v67() = 0; virtual void v68() = 0; virtual void v69() = 0;
    virtual void v6a() = 0; virtual void v6b() = 0; virtual void v6c() = 0; virtual void v6d() = 0;
    virtual void v6e() = 0; virtual void v6f() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v7a() = 0;
    virtual u8 CheckMode3D8(s32 mode) = 0;               // +0x3d8
};

#define VPAD1_SEO2(id) virtual void _p_##id() = 0;
#define VPAD4_SEO2(id) VPAD1_SEO2(id##0) VPAD1_SEO2(id##1) VPAD1_SEO2(id##2) VPAD1_SEO2(id##3)
#define VPAD16_SEO2(id) VPAD4_SEO2(id##a) VPAD4_SEO2(id##b) VPAD4_SEO2(id##c) VPAD4_SEO2(id##d)
#define VPAD64_SEO2(id) VPAD16_SEO2(id##A) VPAD16_SEO2(id##B) VPAD16_SEO2(id##C) VPAD16_SEO2(id##D)

struct EntBigObj_SEO2
{
    VPAD64_SEO2(a) VPAD64_SEO2(b) VPAD16_SEO2(c) VPAD4_SEO2(d) VPAD1_SEO2(e0) // 149 slots = 0x4a8
    virtual void fn_4a8(void* out) = 0;                 // +0x4a8 (slot 149)
    VPAD16_SEO2(f) VPAD1_SEO2(g0) VPAD1_SEO2(g1)        // +18 slots -> slot 168 = 0x540
    virtual void fn_540(void* out) = 0;                 // +0x540 (slot 168)
    VPAD64_SEO2(h) VPAD16_SEO2(i) VPAD16_SEO2(j) VPAD4_SEO2(k) VPAD4_SEO2(l) VPAD1_SEO2(m0) VPAD1_SEO2(m1) // +106 slots -> slot 275 = 0x898
    virtual f32 fn_898() = 0;                           // +0x898 (slot 275)
    VPAD1_SEO2(n0)
    virtual void fn_8a8() = 0;                          // +0x8a8 (slot 277)
    VPAD1_SEO2(o0) VPAD1_SEO2(o1) VPAD1_SEO2(o2)
    virtual u8 fn_8c8(void* other) = 0;                 // +0x8c8 (slot 281)
    VPAD1_SEO2(p0) VPAD1_SEO2(p1) VPAD1_SEO2(p2)
    virtual void* fn_8e8() = 0;                         // +0x8e8 (slot 285)
    VPAD1_SEO2(q0)
    virtual void fn_8f8(void* other) = 0;               // +0x8f8 (slot 287)
    VPAD16_SEO2(r) VPAD4_SEO2(s) VPAD1_SEO2(t0) VPAD1_SEO2(t1) VPAD1_SEO2(t2) // +23 slots -> slot 311 = 0x9b8
    virtual void fn_9b8(void* out) = 0;                 // +0x9b8 (slot 311)
    VPAD1_SEO2(u0)
    virtual void fn_9c8(void* out) = 0;                 // +0x9c8 (slot 313)
    virtual void fn_9d0(void* out) = 0;                 // +0x9d0 (slot 314)
    VPAD1_SEO2(v0)
    virtual void fn_9e0(void* out) = 0;                 // +0x9e0 (slot 316)
};

struct IEntFactoryDict_SEO2
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void* FindFactory(const char* name) = 0;     // +0x18
};

struct IEntFactory_SEO2
{
    virtual void* Create(const char* name) = 0;          // +0x00
    virtual void Destroy(void* ent) = 0;                 // +0x08
};

struct IStringTable_SEO2
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8(bool a, const char* b, s32 c, void* d) = 0; // +0x40
    virtual s32 FindStringIndex(const char* name) = 0;   // +0x48
};

struct IStreamVT_SEO2
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void* v5() = 0;                              // +0x28
};

struct IPrecacheSys_SEO2
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void Register(void* obj, s32 a, s32 b) = 0;  // +0x40
    virtual void Unregister(void* obj) = 0;              // +0x48
};

struct CGlobalVars_SEO2
{
    u8 pad_00[0x10];
    f32 curtime;                // +0x10
    u8 pad_14[0x1c];
    f32 frametime;              // +0x30
    u8 pad_34[0x44];
    u8* m_pEdictList;           // +0x78
};

struct CEntInfo_SEO2
{
    void* m_pEntity;            // +0x00
    u32 m_nSerialNumber;        // +0x08
    u32 pad_0c;
    void* m_pPrev;              // +0x10
    void* m_pNext;              // +0x18
    u8 pad_20[0x10];
};                              // sizeof == 0x30

struct CAssetRec1E10_SEO2
{
    u8 pad_00[0x1628];
    char m_szName[0x7e8];
};

struct CVec16_SEO2
{
    u64 a;
    u64 b;
};

struct CSaveRestoreField_SEO2
{
    void* m_pField;             // +0x00
    u8 pad_08[0x08];
    u8* m_pDesc;                // +0x10
};

struct ISaveWrite_SEO2
{
    void* pad_00[0x16];
    void (*WriteStr)(void* self, const char* s);         // +0xb0
};

struct CSaveWriteObj_SEO2
{
    ISaveWrite_SEO2* vt;
};

struct CDelegateObj_SEO2
{
    u8 pad_00[0x08];
    struct ISubCheck_SEO2
    {
        virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
        virtual u8 Check(void* a1, void* a2, void* a3, void* a4) = 0; // +0x20
    }* m_pSub;
};

extern "C" {
extern IGlobalEntList_SEO2 g_EntityListObj_SEO2;
extern IEngineServer_SEO2* g_pEngineServer_SEO2;
extern IEngineServerEx_SEO2* g_pEngineServerEx_SEO2;
extern IPrecacheSys_SEO2* g_pPrecacheSys_SEO2;
extern IStringTable_SEO2* g_pStringTable_SEO2;
extern CGlobalVars_SEO2* g_pGlobals_SEO2;
extern CEntInfo_SEO2 g_EntInfoArray_SEO2[];
extern u8 g_PrecacheEntry_SEO2[];
extern u8 g_SaveBlockDesc_141725418[];
extern u8 g_SaveBlockDesc_14172AA60[];
extern u8 g_SaveBlockDesc_14172A650[];
extern u8 g_EngineConCmd_SEO2[];
extern u8 g_bGlobalFlag_SEO2;
extern u8 g_bGlobalInit_SEO2;
extern u8 g_bRandWarn_SEO2;
extern u32 g_nGlobalHandle_SEO2;
extern u32 g_nPlayerStrOff_SEO2;
extern s32 g_nTeamCount_SEO2;
extern u8** g_pTeamList_SEO2;
extern CAssetRec1E10_SEO2* g_pAssetTable_SEO2;
extern char g_szIndentBuf_SEO2[128];
extern void* g_vtable_A_1414EFA10[];
extern void* g_vtable_A_141545750[];
extern void* g_vtable_A_141543AC8[];
extern void* g_vtable_A_1414EC0A0[];
extern void* g_vtable_A_141522678[];
extern void* g_vtable_A_141564958[];
extern void* g_vtable_B_SEO2[];
extern u8 g_ResetTarget_SEO2[];
extern u64 g_ResetQ0_SEO2;
extern u16 g_ResetW8_SEO2;
extern u32 g_ResetD48_SEO2;
extern u64 g_ResetQ50_SEO2;
extern const char g_szEmpty_SEO2[];
extern const char g_szErrMover_SEO2[];

void CreateEntityPhysics(void* a1);
void DisableLinkedFlag_140D6E150(void* a1);
void HelperVoid1_140D00790(void* a1);
void HelperVoid1_140E04E70(void* a1);
void CAI_AttachTarget_0x140cb1f30(void* a1);
void HelperVoid1_140BCE560(void* a1);
void HelperVoid1_140E97BD0(void* a1);
void RefreshEntityCollision_140CFA810(void* a1);
void HelperVoid1_140E3D370(void* a1);
void InitTrigger_140E271F0(void* a1);
void HelperVoid1_140D7AD70(void* a1);
void HelperVoid1_140E27610(void* a1);
void HelperVoid1_140E157F0(void* a1);
void HelperVoid1_140E2C0B0(void* a1);
void Particle_RemoveAndDelete_140F63C90(void* a1);
void PurgeBuffers_140E5DCE0(void* a1);
void EnableLinkedFlag_140D6E210(void* a1);
void HelperVoid1B_140CDC390(void* a1);
void HelperVoid1B_140D00F10(void* a1);
void CAI_ThinkAllBehaviors_AT(void* a1);
void HelperVoid1B_140CF7B80(void* a1);
void EntityCache_Insert_140DE3350(u64 context, void* entity);
void BreakGlassAndRemove_140D4DB80(void* self);
void* GetAimUp_140E89CF0(void* a1, void* a2);
void* GetAimRight_140E89D80(void* a1, void* a2);
void* HelperVoid2_SEO2_140BF4C00(void* a1, void* a2);
void LinkCamera(void* a1, const char* name);
void HelperVoid2_SEO2_140D026B0(void* a1, void* a2);
void EntPosVec1B0_AddToTail_140D7DD30(void* a1, void* a2);
float DispatchByPhase_14103EAB0(void* a1, const char* name);
void Weapon_Broadcast_14103F630(void* a1, const char* name);
void TriggerEndTouch_140E27840(void* a1, void* a2);
void HelperVoid2Int_SEO2(void* a1, s32 a2);
void HelperVoid3_SEO2_140B99E40(void* a1, void* a2, void* a3);
void* ScriptGiveWeapon_140CD94D0(void* a1, void* a2, void* a3);
void HelperVoid3_SEO2_140D8BFE0(void* a1, void* a2, void* a3);
void HelperVoid4_SEO2(void* a1, void* a2, void* a3, void* a4);
void HelperVoid5_SEO2(void* a1, void* a2, void* a3, void* a4, s32 a5);
void HelperVoid6_SEO2(void* a1, void* a2, void* a3, u32 a4, u32 a5, u32 a6);
u8 HelperBool1_SEO2(void* a1);
u8 HelperBool2_SEO2(void* a1, void* a2);
u8 HelperBool3_SEO2(void* a1, void* a2, u32 a3);
s32 HelperInt1_SEO2_140D4C4C0(void* a1);
s32 Entity_SaveFields_140CF9890(void* self, void* save);
s32 HelperInt1_SEO2_140CF99B0(void* a1);
s32 HelperInt2Str_SEO2(const char* a, const char* b);
u16 HelperU16_1_SEO2(void* a1);
void* HelperPtr0_SEO2();
void* FindOutputByName_140CE7290(void* self, const char* name);
void* HelperPtr1_SEO2_140C72F60(void* a1);
void* CreateParticleObject_140F63990(void* a1);
void* HelperPtr1_SEO2_140D7F320(void* a1);
const char* HelperStr1_140C947A0(void* a1);
const char* HelperStr1_140B61E30(void* a1);
void UTIL_Remove_SEO2(void* pEnt);
void SetNextThink_SEO2(void* ent, f32 time, const char* ctx);
void SetSolidFlags_SEO2(void* col, u32 flags);
void SetSolidType_SEO2(void* col, s32 type);
void AddEffects_SEO2(void* ent, u32 eff);
void SinCos_SEO2(f32 rad, f32* outSin, f32* outCos);
void EventDispatch_SEO2(void* ent, f32 curtime, s32 a3, void* a4, s32 a5, bool a6);
void EmitAnimEvent_SEO2(void* ent, bool a2, s32 a3);
void AdvanceFrame_SEO2(void* ent, f32 dt);
void Call6Args_SEO2(void* a1, void* a2, void* a3, void* a4, void* a5, s32 a6, s32 a7);
void StrCopyN_SEO2(char* dst, const char* src, size_t n);
void TraceRayWrap_SEO2(u32 mask, void* a2, s32 a3, f32 a4, void* a5, s32 a6, void* a7);
void OperatorDelete_SEO2(void* ptr, size_t sz);
void ThinkTarget_SEO2();
void SubCleanup_SEO2(void* ptr);
}

static FORCEINLINE void* ResolveEntityHandle_SEO2(u32 h)
{
    if (h != 0xffffffffu)
    {
        CEntInfo_SEO2* info = &g_EntInfoArray_SEO2[h & 0xffffu];
        if (info->m_nSerialNumber == (h >> 16))
            return info->m_pEntity;
    }
    return NULL;
}

// ============================================================================
// 16B - 25B Small Entity, Trace, and World Operations
// ============================================================================

// @decomp va=0x140d34240 symbol=Ent_SetFlagBitF0_SEO2 status=cleaned name=shared_vfunc_d34240 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_SetFlagBitF0_SEO2(u8* self, u32 bit)
{
    *(u32*)(self + 0xf0) |= (1u << bit);
}

// @decomp va=0x140d6aac0 symbol=CFuncBrush_vfunc_173_SEO2 status=cleaned name=CFuncBrush::vfunc_173 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CFuncBrush_vfunc_173_SEO2(void* self)
{
    CreateEntityPhysics(self);
    return true;
}

// @decomp va=0x140c41de0 symbol=CTraceFilterEntityIgnoreOther_ShouldHit_SEO2 status=cleaned name=CTraceFilterEntityIgnoreOther::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 CTraceFilterEntityIgnoreOther_ShouldHit_SEO2(u8* self, void* pEnt, u32 mask)
{
    if (pEnt == *(void**)(self + 0xe8))
        return 0;
    return HelperBool3_SEO2(self, pEnt, mask);
}

// @decomp va=0x140c8d730 symbol=EntStruct24_ZeroInit_SEO2 status=cleaned name=sub_140c8d730 subsys=server_and_world
extern "C" DECOMP_NOINLINE u64* EntStruct24_ZeroInit_SEO2(u64* self)
{
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    return self;
}

// @decomp va=0x140d5a480 symbol=CServerGameDLL_vfunc_62_SEO2 status=cleaned name=CServerGameDLL::vfunc_62 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CServerGameDLL_vfunc_62_SEO2(void* self)
{
    return ((IGlobalEntList0_SEO2*)&g_EntityListObj_SEO2)->v00();
}

// @decomp va=0x140de2660 symbol=CPlayerMove_vfunc_2_SEO2 status=cleaned name=CPlayerMove::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayerMove_vfunc_2_SEO2(void* self, void* a1, void* a2, void* a3)
{
    HelperVoid3_SEO2_140B99E40(a1, a2, a3);
}

// @decomp va=0x140e48ae0 symbol=Server_EngineCall40_SEO2 status=cleaned name=sub_140e48ae0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Server_EngineCall40_SEO2(void* arg)
{
    return g_pEngineServer_SEO2->v08(arg);
}

// @decomp va=0x140cfaa20 symbol=Ent_NotifyIfFlag5DC_SEO2 status=cleaned name=shared_vfunc_cfaa20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_NotifyIfFlag5DC_SEO2(u8* self)
{
    if (*(u8*)(self + 0x5dc))
        EntityCache_Insert_140DE3350(reinterpret_cast<u64>(self), self);
}

// @decomp va=0x140d5a460 symbol=CServerGameDLL_vfunc_61_SEO2 status=cleaned name=CServerGameDLL::vfunc_61 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CServerGameDLL_vfunc_61_SEO2(void* self)
{
    return ((IGlobalEntList0_SEO2*)&g_EntityListObj_SEO2)->v01();
}

// @decomp va=0x140d5a4a0 symbol=CServerGameDLL_vfunc_63_SEO2 status=cleaned name=CServerGameDLL::vfunc_63 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CServerGameDLL_vfunc_63_SEO2(void* self)
{
    return ((IGlobalEntList0_SEO2*)&g_EntityListObj_SEO2)->v03();
}

// @decomp va=0x140d6e2d0 symbol=Ent_BranchCallB10_SEO2 status=cleaned name=sub_140d6e2d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_BranchCallB10_SEO2(u8* self)
{
    if (*(u8*)(self + 0xb10))
        DisableLinkedFlag_140D6E150(self);
    else
        EnableLinkedFlag_140D6E210(self);
}

// @decomp va=0x140d485e0 symbol=Ent_RemoveIfNotFlag80_SEO2 status=cleaned name=sub_140d485e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_RemoveIfNotFlag80_SEO2(u8* self)
{
    if ((*(u32*)(self + 0x5b4) & 0x80u) == 0)
        UTIL_Remove_SEO2(self + 0x40);
}

// @decomp va=0x140d4d590 symbol=CPushable_vfunc_63_SEO2 status=cleaned name=CPushable::vfunc_63 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPushable_vfunc_63_SEO2(u8* self)
{
    if (*(u32*)(self + 0x5b4) & 0x80u)
        return HelperInt1_SEO2_140D4C4C0(self);
    return 1;
}

// @decomp va=0x140d4db60 symbol=Ent_DispatchIfStateNot7_SEO2 status=cleaned name=sub_140d4db60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_DispatchIfStateNot7_SEO2(void* self, u8* other)
{
    if (other && *(s32*)(other + 0x3a4) != 7)
        BreakGlassAndRemove_140D4DB80(self);
}

// @decomp va=0x140d5bdb0 symbol=Ent_InvokeArg2ReturnTrue_SEO2 status=cleaned name=sub_140d5bdb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Ent_InvokeArg2ReturnTrue_SEO2(void* self, void* other)
{
    HelperVoid1_140D00790(other);
    return true;
}

// @decomp va=0x140d74e60 symbol=CPrefDataOps_Save_SEO2 status=cleaned name=CPrefDataOps::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPrefDataOps_Save_SEO2(void* self, void** field, IVTable20_SEO2* pSave)
{
    return pSave->v0c(*field, 1);
}

// @decomp va=0x140d072f0 symbol=Ent_HasValidResult_SEO2 status=cleaned name=sub_140d072f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Ent_HasValidResult_SEO2(void* self, const char* name)
{
    return FindOutputByName_140CE7290(self, name) != NULL;
}

// @decomp va=0x140d2a7f0 symbol=Ent_GetPtrIfCount5A28_SEO2 status=cleaned name=shared_vfunc_d2a7f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_GetPtrIfCount5A28_SEO2(u8* self)
{
    if (*(s32*)(self + 0x5a28) != 0)
        return *(void**)(self + 0x5a10);
    return NULL;
}

// @decomp va=0x140d37b10 symbol=CGlobalEntityList_OnRemoveEntity_SEO2 status=cleaned name=CGlobalEntityList::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CGlobalEntityList_OnRemoveEntity_SEO2(u8* self, u8* ent)
{
    if (*(s16*)(ent + 0x58) != -1)
        (*(s32*)(self + 0x380060))--;
    (*(s32*)(self + 0x38005c))--;
}

// @decomp va=0x140df9ab0 symbol=Ent_ThinkNow_SEO2 status=cleaned name=shared_vfunc_df9ab0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ThinkNow_SEO2(void* self)
{
    SetNextThink_SEO2(self, g_pGlobals_SEO2->curtime, NULL);
}

// @decomp va=0x140e51610 symbol=Server_InitBoolFlag_SEO2 status=cleaned name=sub_140e51610 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_InitBoolFlag_SEO2(void* self)
{
    g_bGlobalFlag_SEO2 = HelperBool1_SEO2(self);
}

// @decomp va=0x140c0c3b0 symbol=CPrecacheRegister_Unregister_SEO2 status=cleaned name=CPrecacheRegister::vfunc_7 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPrecacheRegister_Unregister_SEO2(void* self)
{
    g_pPrecacheSys_SEO2->Unregister(g_PrecacheEntry_SEO2);
}

// @decomp va=0x140d0c910 symbol=CServerGameClients_GetPlayerLimits_SEO2 status=cleaned name=CServerGameClients::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameClients_GetPlayerLimits_SEO2(void* self, s32* minP, s32* maxP, s32* defMaxP)
{
    *defMaxP = 1;
    *minP = 1;
    *maxP = 128;
}

// @decomp va=0x140dea890 symbol=CPointPlayerMoveConstraint_Activate_SEO2 status=cleaned name=CPointPlayerMoveConstraint::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPointPlayerMoveConstraint_Activate_SEO2(u8* self)
{
    f32 r = *(f32*)(self + 0xb10);
    *(f32*)(self + 0xb1c) = r * r;
}

// @decomp va=0x140e0aff0 symbol=CImportantOnEntSound_RemoveOnEvent1_SEO2 status=cleaned name=CImportantOnEntSound::vfunc_136 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CImportantOnEntSound_RemoveOnEvent1_SEO2(u8* self, void* unused, s32 ev)
{
    if (ev == 1 && self)
        UTIL_Remove_SEO2(self + 0x40);
}

// @decomp va=0x140e2a2c0 symbol=CTriggerPush_Activate_SEO2 status=cleaned name=CTriggerPush::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerPush_Activate_SEO2(u8* self)
{
    f32 s = *(f32*)(self + 0x484);
    *(f32*)(self + 0xcf0) = s + s;
}

// @decomp va=0x140c96540 symbol=Ent_ModifyFlags20_SEO2 status=cleaned name=sub_140c96540 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ModifyFlags20_SEO2(u8* self, u32 mask, bool enable)
{
    u32 cur = *(u32*)(self + 0x20);
    if (enable)
        *(u32*)(self + 0x20) = cur | mask;
    else
        *(u32*)(self + 0x20) = cur & ~mask;
}

// @decomp va=0x140d8bb50 symbol=Ent_StopPhysicsObj_SEO2 status=cleaned name=sub_140d8bb50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_StopPhysicsObj_SEO2(u8* self)
{
    IEntBigVT_SEO2* obj = *(IEntBigVT_SEO2**)(self + 0x3b8);
    if (obj)
        obj->v0c(0);
}

// @decomp va=0x140e061a0 symbol=CServerNetworkProperty_Release_SEO2 status=cleaned name=CServerNetworkProperty::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerNetworkProperty_Release_SEO2(u8* self)
{
    IEntBigVT_SEO2* ent = *(IEntBigVT_SEO2**)(self + 8);
    if (ent)
        ent->Dtor1(1);
}

// @decomp va=0x140c81f50 symbol=EntHelperObj_Ctor23_SEO2 status=cleaned name=sub_140c81f50 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* EntHelperObj_Ctor23_SEO2(u8* self)
{
    *(void**)self = g_vtable_A_1414EFA10;
    *(u64*)(self + 0x0c) = 0;
    *(u32*)(self + 0x14) = 0;
    return self;
}

// @decomp va=0x140c97d40 symbol=CAI_SaveRestoreBlockHandler_Write_SEO2 status=cleaned name=CAI_SaveRestoreBlockHandler::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CAI_SaveRestoreBlockHandler_Write_SEO2(void* self, IVTable20_SEO2* pSave)
{
    return pSave->v0a(g_SaveBlockDesc_141725418, 1);
}

// @decomp va=0x140e1b590 symbol=CTemplate_SaveRestoreBlockHandler_Write_SEO2 status=cleaned name=CTemplate_SaveRestoreBlockHandler::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CTemplate_SaveRestoreBlockHandler_Write_SEO2(void* self, IVTable20_SEO2* pSave)
{
    return pSave->v0a(g_SaveBlockDesc_14172AA60, 1);
}

// @decomp va=0x140e52240 symbol=CVScriptPostEntitySaveRestoreBlockHandler_Write_SEO2 status=cleaned name=CVScriptPostEntitySaveRestoreBlockHandler::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CVScriptPostEntitySaveRestoreBlockHandler_Write_SEO2(void* self, IVTable20_SEO2* pSave)
{
    return pSave->v0a(g_SaveBlockDesc_14172A650, 1);
}

// @decomp va=0x140d2a880 symbol=Ent_FillOutVecA_SEO2 status=cleaned name=shared_vfunc_d2a880 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_FillOutVecA_SEO2(void* self, void* outVec)
{
    GetAimUp_140E89CF0(self, outVec);
    return outVec;
}

// @decomp va=0x140d2a8a0 symbol=Ent_FillOutVecB_SEO2 status=cleaned name=shared_vfunc_d2a8a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_FillOutVecB_SEO2(void* self, void* outVec)
{
    GetAimRight_140E89D80(self, outVec);
    return outVec;
}

// @decomp va=0x140dc82f0 symbol=CPlayer_vfunc_326_SEO2 status=cleaned name=CPlayer::vfunc_326 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPlayer_vfunc_326_SEO2(void* self, void* outVec)
{
    HelperVoid2_SEO2_140BF4C00(self, outVec);
    return outVec;
}

// @decomp va=0x140dc19a0 symbol=CPlayer_vfunc_36_SEO2 status=cleaned name=CPlayer::vfunc_36 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPlayer_vfunc_36_SEO2(void* self, void* save)
{
    return Entity_SaveFields_140CF9890(self, save) != 0;
}

// @decomp va=0x140e560b0 symbol=CWorld_vfunc_37_SEO2 status=cleaned name=CWorld::vfunc_37 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CWorld_vfunc_37_SEO2(void* self)
{
    return HelperInt1_SEO2_140CF99B0(self) != 0;
}

// @decomp va=0x140e061c0 symbol=CServerNetworkProperty_GetClassName_SEO2 status=cleaned name=CServerNetworkProperty::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* CServerNetworkProperty_GetClassName_SEO2(u8* self)
{
    u8* ent = *(u8**)(self + 8);
    const char* name = *(const char**)(ent + 0x78);
    return name ? name : g_szEmpty_SEO2;
}

// @decomp va=0x140c459d0 symbol=Ent_ListOpWithDec_SEO2 status=cleaned name=sub_140c459d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_ListOpWithDec_SEO2(s32 count)
{
    return ((IGlobalEntList3_SEO2*)&g_EntityListObj_SEO2)->v03(0, count - 1);
}

// @decomp va=0x140d88e10 symbol=CPlayer_vfunc_377_SEO2 status=cleaned name=CPlayer::vfunc_377 subsys=server_and_world
extern "C" DECOMP_NOINLINE u64* CPlayer_vfunc_377_SEO2(u8* self, u64* outVal)
{
    u8* base = *(u8**)(self + 0x5f08);
    *outVal = *(u64*)(base + g_nPlayerStrOff_SEO2);
    return outVal;
}

// @decomp va=0x140dc8c60 symbol=Player_EngineCmdB8_SEO2 status=cleaned name=sub_140dc8c60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Player_EngineCmdB8_SEO2()
{
    return g_pEngineServer_SEO2->v17(g_EngineConCmd_SEO2);
}

// @decomp va=0x140d2a910 symbol=Ent_HasPhysicsType3_SEO2 status=cleaned name=shared_vfunc_d2a910 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Ent_HasPhysicsType3_SEO2(u8* self)
{
    return *(u8*)(self + 0x308) == 3 && *(void**)(self + 0x3b8) != NULL;
}

// @decomp va=0x140e05400 symbol=CRopeKeyframe_vfunc_63_SEO2 status=cleaned name=CRopeKeyframe::vfunc_63 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CRopeKeyframe_vfunc_63_SEO2(u8* self)
{
    if (*(u8*)(self + 0xb10) & 0x10)
        HelperVoid1_140E04E70(self);
    return 0;
}

// ============================================================================
// 26B - 40B Entity Helpers, Vector/Factory Thunks, and Queries
// ============================================================================

// @decomp va=0x140cc5a70 symbol=Ent_GetHeightPlus50_SEO2 status=cleaned name=shared_vfunc_cc5a70 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 Ent_GetHeightPlus50_SEO2(EntBigObj_SEO2* self)
{
    return self->fn_898() + 50.0f;
}

// @decomp va=0x140dc5c70 symbol=CPlayer_vfunc_348_SEO2 status=cleaned name=CPlayer::vfunc_348 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPlayer_vfunc_348_SEO2(u8* self, void* arg)
{
    ScriptGiveWeapon_140CD94D0(self, arg, self + 0x1688);
    return 1;
}

// @decomp va=0x140e06670 symbol=Server_SetGlobalEntHandle_SEO2 status=cleaned name=sub_140e06670 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_SetGlobalEntHandle_SEO2(u8* ent)
{
    if (ent)
        g_nGlobalHandle_SEO2 = *(u32*)(ent + 8);
    else
        g_nGlobalHandle_SEO2 = 0xffffffffu;
}

// @decomp va=0x140c96470 symbol=Ent_VCallOutVec9B8_SEO2 status=cleaned name=shared_vfunc_c96470 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_VCallOutVec9B8_SEO2(EntBigObj_SEO2* self, void* outVec)
{
    self->fn_9b8(outVec);
    return outVec;
}

// @decomp va=0x140c96490 symbol=Ent_VCallOutVec9C8_SEO2 status=cleaned name=shared_vfunc_c96490 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_VCallOutVec9C8_SEO2(EntBigObj_SEO2* self, void* outVec)
{
    self->fn_9c8(outVec);
    return outVec;
}

// @decomp va=0x140c964b0 symbol=Ent_VCallOutVec9D0_SEO2 status=cleaned name=shared_vfunc_c964b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_VCallOutVec9D0_SEO2(EntBigObj_SEO2* self, void* outVec)
{
    self->fn_9d0(outVec);
    return outVec;
}

// @decomp va=0x140ce50e0 symbol=Ent_VCallOutVec540_SEO2 status=cleaned name=shared_vfunc_ce50e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_VCallOutVec540_SEO2(EntBigObj_SEO2* self, void* outVec)
{
    self->fn_540(outVec);
    return outVec;
}

// @decomp va=0x140ce5100 symbol=Ent_VCallOutVec4A8_SEO2 status=cleaned name=shared_vfunc_ce5100 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_VCallOutVec4A8_SEO2(EntBigObj_SEO2* self, void* outVec)
{
    self->fn_4a8(outVec);
    return outVec;
}

// @decomp va=0x140d2a860 symbol=Ent_VCallOutVec9E0_SEO2 status=cleaned name=shared_vfunc_d2a860 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_VCallOutVec9E0_SEO2(EntBigObj_SEO2* self, void* outVec)
{
    self->fn_9e0(outVec);
    return outVec;
}

// @decomp va=0x140cb1fb0 symbol=Ent_ResetAndClearFlag66D0_SEO2 status=cleaned name=sub_140cb1fb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ResetAndClearFlag66D0_SEO2(u8* self)
{
    CAI_AttachTarget_0x140cb1f30(self);
    *(u8*)(self + 0x66d0) = 0;
}

// @decomp va=0x140cdc370 symbol=Ent_ChainCallA_SEO2 status=cleaned name=shared_vfunc_cdc370 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ChainCallA_SEO2(void* self)
{
    HelperVoid1_140BCE560(self);
    HelperVoid1B_140CDC390(self);
}

// @decomp va=0x140cf9fb0 symbol=Ent_ChainCallB_SEO2 status=cleaned name=shared_vfunc_cf9fb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ChainCallB_SEO2(void* self)
{
    HelperVoid1_140D00790(self);
    HelperVoid1B_140D00F10(self);
}

// @decomp va=0x140d70910 symbol=Ent_ChainCallC_SEO2 status=cleaned name=shared_vfunc_d70910 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ChainCallC_SEO2(void* self)
{
    HelperVoid1_140E97BD0(self);
    CAI_ThinkAllBehaviors_AT(self);
}

// @decomp va=0x140e28330 symbol=CTriggerNoGrapple_Spawn_SEO2 status=cleaned name=CTriggerNoGrapple::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerNoGrapple_Spawn_SEO2(void* self)
{
    RefreshEntityCollision_140CFA810(self);
    InitTrigger_140E271F0(self);
}

// @decomp va=0x140e3ead0 symbol=CPlayerVehicle_UpdateOnRemove_SEO2 status=cleaned name=CPlayerVehicle::vfunc_134 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayerVehicle_UpdateOnRemove_SEO2(void* self)
{
    HelperVoid1_140E3D370(self);
    HelperVoid1B_140CF7B80(self);
}

// @decomp va=0x140d340d0 symbol=Ent_CopyVec3ToB30_SEO2 status=cleaned name=shared_vfunc_d340d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_CopyVec3ToB30_SEO2(u8* self, const u32* src)
{
    *(u32*)(self + 0xb30) = src[0];
    *(u32*)(self + 0xb34) = src[1];
    *(u32*)(self + 0xb38) = src[2];
}

// @decomp va=0x140e10530 symbol=Ent_CopyVec3From468_SEO2 status=cleaned name=shared_vfunc_e10530 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_CopyVec3From468_SEO2(const u8* self, u32* dst)
{
    dst[0] = *(const u32*)(self + 0x468);
    dst[1] = *(const u32*)(self + 0x46c);
    dst[2] = *(const u32*)(self + 0x470);
}

// @decomp va=0x140db7da0 symbol=EntHelperObj_Ctor27_SEO2 status=cleaned name=sub_140db7da0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* EntHelperObj_Ctor27_SEO2(u8* self)
{
    *(void**)self = g_vtable_A_141545750;
    *(u64*)(self + 0x0c) = 0;
    *(u32*)(self + 0x08) = 0;
    *(u64*)(self + 0x14) = 0;
    return self;
}

// @decomp va=0x140db7cb0 symbol=EntHelperObj_Ctor28_SEO2 status=cleaned name=sub_140db7cb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* EntHelperObj_Ctor28_SEO2(u8* self)
{
    *(void**)self = g_vtable_A_141543AC8;
    *(u64*)(self + 0x08) = 0;
    *(u64*)(self + 0x10) = 0;
    *(u64*)(self + 0x18) = 0;
    return self;
}

// @decomp va=0x140c48200 symbol=Ent_InitZeroThirdArg_SEO2 status=cleaned name=sub_140c48200 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Ent_InitZeroThirdArg_SEO2(void* self, void* a2, void* a3)
{
    HelperVoid4_SEO2(self, a2, NULL, a3);
    return self;
}

// @decomp va=0x140cf9020 symbol=Ent_GetPhysicsList_SEO2 status=cleaned name=shared_vfunc_cf9020 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Ent_GetPhysicsList_SEO2(u8* self, void** outList, s32 maxCount)
{
    void* obj = *(void**)(self + 0x3b8);
    if (obj && maxCount > 0)
    {
        *outList = obj;
        return 1;
    }
    return 0;
}

// @decomp va=0x140c8e480 symbol=FuncImplNoAlloc_Copy_SEO2 status=cleaned name=_Func_impl_no_alloc::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u64* FuncImplNoAlloc_Copy_SEO2(const u64* self, u64* dst)
{
    dst[0] = (u64)g_vtable_A_1414EC0A0;
    dst[1] = self[1];
    dst[2] = self[2];
    return dst;
}

// @decomp va=0x140e48ac0 symbol=Server_CheckObjFlag4_SEO2 status=cleaned name=sub_140e48ac0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Server_CheckObjFlag4_SEO2(void* arg)
{
    u8* obj = (u8*)HelperPtr1_SEO2_140C72F60(arg);
    if (!obj)
        return false;
    return *(u8*)(obj + 4) != 0;
}

// @decomp va=0x140e31100 symbol=Trigger_InputSetFloatD10_SEO2 status=cleaned name=sub_140e31100 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Trigger_InputSetFloatD10_SEO2(u8* self, u8* inputData)
{
    if (*(s32*)(inputData + 0x24) == 1)
        *(f32*)(self + 0xd10) = *(f32*)(inputData + 0x10);
    else
        *(f32*)(self + 0xd10) = 0.0f;
}

// @decomp va=0x140cfc7a0 symbol=Ent_SetFlagBit21_SEO2 status=cleaned name=sub_140cfc7a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_SetFlagBit21_SEO2(u8* self, bool enable)
{
    u32 f = *(u32*)(self + 0x230);
    *(u32*)(self + 0x230) = enable ? (f | 0x200000u) : (f & ~0x200000u);
}

// @decomp va=0x140d0a0a0 symbol=Ent_ToggleSolidFlag40_SEO2 status=cleaned name=sub_140d0a0a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ToggleSolidFlag40_SEO2(u8* self, bool clear)
{
    u8* col = self + 0x328;
    u32 f = *(u32*)(col + 0x28);
    SetSolidFlags_SEO2(col, !clear ? (f | 0x40u) : (f & ~0x40u));
}

// @decomp va=0x140d341f0 symbol=Ent_ClearOrSetBit25_SEO2 status=cleaned name=shared_vfunc_d341f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ClearOrSetBit25_SEO2(u8* self, bool clear)
{
    u32 f = *(u32*)(self - 0x8e0);
    *(u32*)(self - 0x8e0) = clear ? (f & ~0x2000000u) : (f | 0x2000000u);
}

// @decomp va=0x140e0d970 symbol=Ent_SpawnSetSolidNone_SEO2 status=cleaned name=shared_vfunc_e0d970 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_SpawnSetSolidNone_SEO2(u8* self)
{
    RefreshEntityCollision_140CFA810(self);
    SetSolidType_SEO2(self + 0x328, 0);
}

#pragma float_control(precise, on)
// @decomp va=0x140e2faa0 symbol=CTriggerProximity_Spawn_SEO2 status=cleaned name=CTriggerProximity::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerProximity_Spawn_SEO2(u8* self)
{
    if (*(f32*)(self + 0xcf0) == 0.0f)
        *(f32*)(self + 0xcf0) = 32.0f;
    InitTrigger_140E271F0(self);
}
#pragma float_control(precise, off)

// @decomp va=0x140d65b10 symbol=Ent_InputForwardStr_SEO2 status=cleaned name=sub_140d65b10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_InputForwardStr_SEO2(void* self, u8* inputData)
{
    const char* s = HelperStr1_140C947A0(inputData + 0x10);
    LinkCamera(self, s);
}

// @decomp va=0x140df9770 symbol=Ent_CleanSub12F8AndBase_SEO2 status=cleaned name=shared_vfunc_df9770 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_CleanSub12F8AndBase_SEO2(u8* self)
{
    HelperVoid1_140D7AD70(self + 0x12f8);
    HelperVoid1B_140CF7B80(self);
}

// @decomp va=0x140d045e0 symbol=Ent_ToggleSolidBit12_SEO2 status=cleaned name=sub_140d045e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_ToggleSolidBit12_SEO2(u8* self, bool clear)
{
    u8* col = self + 0x328;
    u32 f = *(u32*)(col + 0x28);
    SetSolidFlags_SEO2(col, !clear ? (f | 0x1000u) : (f & ~0x1000u));
}

// @decomp va=0x140c61c40 symbol=Ent_DrawColorWhite_SEO2 status=cleaned name=sub_140c61c40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_DrawColorWhite_SEO2(void* a1, void* a2, void* a3)
{
    HelperVoid6_SEO2(a1, a2, a3, 0xff, 0xff, 0xff);
}

// @decomp va=0x140e306b0 symbol=CTriggerWind_Activate_SEO2 status=cleaned name=CTriggerWind::vfunc_173 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTriggerWind_Activate_SEO2(u8* self)
{
    *(void**)(self + 0xb50) = CreateParticleObject_140F63990(self + 0xb58);
    return true;
}

// @decomp va=0x140cc8f90 symbol=Ent_WarnUnknownEvent_SEO2 status=cleaned name=shared_vfunc_cc8f90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_WarnUnknownEvent_SEO2(u8* self)
{
    const char* name = *(const char**)(self + 0x78);
    DevWarning_8ddb70("This entity class (%s) (entity name:'%s') has not yet been set up to work with scripted anims.  Ask a coder to add it.", name ? name : g_szEmpty_SEO2, *(void**)(self + 0x238));
}

// @decomp va=0x140cfaab0 symbol=Ent_CopyEngineVec16_SEO2 status=cleaned name=shared_vfunc_cfaab0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_CopyEngineVec16_SEO2(void* self, CVec16_SEO2* outVal)
{
    *outVal = *(CVec16_SEO2*)g_pEngineServerEx_SEO2->GetVec16(outVal);
}

// @decomp va=0x140d027d0 symbol=Ent_PassVec3Args_SEO2 status=cleaned name=sub_140d027d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_PassVec3Args_SEO2(void* self, f32 x, f32 y, f32 z)
{
    Vector v;
    v.x = x;
    v.y = y;
    v.z = z;
    HelperVoid2_SEO2_140D026B0(self, &v);
}

// @decomp va=0x140de98c0 symbol=CPointCamera_Spawn_SEO2 status=cleaned name=CPointCamera::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPointCamera_Spawn_SEO2(u8* self)
{
    RefreshEntityCollision_140CFA810(self);
    *(u8*)(self + 0xb1e) = (~*(u8*)(self + 0x5b4)) & 1u;
}

// @decomp va=0x140e00ba0 symbol=StringPtrLess_SEO2 status=cleaned name=sub_140e00ba0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool StringPtrLess_SEO2(const char** a, const char** b)
{
    const char* pa = *a ? *a : g_szEmpty_SEO2;
    const char* pb = *b ? *b : g_szEmpty_SEO2;
    return pa < pb;
}

// @decomp va=0x140d472d0 symbol=CEnvExplosion_Precache_SEO2 status=cleaned name=CEnvExplosion::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEnvExplosion_Precache_SEO2(u8* self)
{
    void* name = *(void**)(self + 0xb28);
    if (name)
        *(u16*)(self + 0xb30) = HelperU16_1_SEO2(name);
}

// @decomp va=0x140d7f2f0 symbol=CPushBlockerEnum_EnumEntity_SEO2 status=cleaned name=CPushBlockerEnum::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPushBlockerEnum_EnumEntity_SEO2(u8* self, void* handleEnt)
{
    void* ent = HelperPtr1_SEO2_140D7F320(self);
    if (ent)
        EntPosVec1B0_AddToTail_140D7DD30(*(void**)(self + 8), ent);
    return 0;
}

// ============================================================================
// 40B - 50B Entity, Player, Trigger, and World Helpers
// ============================================================================

// @decomp va=0x140d2f6e0 symbol=Ent_RunAssetActionA_SEO2 status=cleaned name=sub_140d2f6e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_RunAssetActionA_SEO2(u8* self)
{
    s32 idx = *(s32*)(self + 0x5b40);
    const char* s = g_pAssetTable_SEO2[idx].m_szName;
    if (s[0] != '\0')
        DispatchByPhase_14103EAB0(self, s);
}

// @decomp va=0x140d2f710 symbol=Ent_RunAssetActionB_SEO2 status=cleaned name=sub_140d2f710 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_RunAssetActionB_SEO2(u8* self)
{
    s32 idx = *(s32*)(self + 0x5b40);
    const char* s = g_pAssetTable_SEO2[idx].m_szName;
    if (s[0] != '\0')
        Weapon_Broadcast_14103F630(self, s);
}

// @decomp va=0x140e30c60 symbol=Trigger_InputSetIntB20_SEO2 status=cleaned name=sub_140e30c60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Trigger_InputSetIntB20_SEO2(u8* self, u8* inputData)
{
    if (*(s32*)(inputData + 0x24) == 5)
    {
        *(s32*)(self + 0xb20) = *(s32*)(inputData + 0x10);
        *(u8*)(self + 0xb48) = 1;
    }
    else
    {
        *(s32*)(self + 0xb20) = 0;
        *(u8*)(self + 0xb48) = 1;
    }
}

// @decomp va=0x140ccb1a0 symbol=Ent_DispatchEventNowTrue_SEO2 status=cleaned name=sub_140ccb1a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_DispatchEventNowTrue_SEO2(void* self, s32 a2, void* a3, s32 a4)
{
    EventDispatch_SEO2(self, g_pGlobals_SEO2->curtime, a2, a3, a4, true);
}

// @decomp va=0x140ccb1d0 symbol=Ent_DispatchEventNowFalse_SEO2 status=cleaned name=sub_140ccb1d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_DispatchEventNowFalse_SEO2(void* self, s32 a2, void* a3, s32 a4)
{
    EventDispatch_SEO2(self, g_pGlobals_SEO2->curtime, a2, a3, a4, false);
}

// @decomp va=0x140e2b280 symbol=CTriggerGravity_Spawn_SEO2 status=cleaned name=CTriggerGravity::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerGravity_Spawn_SEO2(u8* self)
{
    RefreshEntityCollision_140CFA810(self);
    InitTrigger_140E271F0(self);
    *(void**)(self + 0x490) = (void*)&ThinkTarget_SEO2;
}

// @decomp va=0x140e36150 symbol=CTriggerPointGravity_StartTouch_SEO2 status=cleaned name=CTriggerPointGravity::vfunc_129 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerPointGravity_StartTouch_SEO2(void* self)
{
    HelperVoid1_140E27610(self);
    SetNextThink_SEO2(self, g_pGlobals_SEO2->curtime, NULL);
}

// @decomp va=0x140c32720 symbol=Ent_AddEff20AndStopThink_SEO2 status=cleaned name=sub_140c32720 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_AddEff20AndStopThink_SEO2(void* self)
{
    AddEffects_SEO2(self, 0x20);
    SetNextThink_SEO2(self, -1.0f, NULL);
}

// @decomp va=0x140d0a410 symbol=Ent_CheckNotNullAndCall_SEO2 status=cleaned name=sub_140d0a410 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Ent_CheckNotNullAndCall_SEO2(void* self, void* arg)
{
    if (!arg)
    {
        DevWarning_8ddb70("IsLinkedToEnt: Argument given is not an entity\n");
        return false;
    }
    return HelperBool2_SEO2(self, arg) != 0;
}

// @decomp va=0x140dd5310 symbol=Player_GetStatInt_SEO2 status=cleaned name=sub_140dd5310 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Player_GetStatInt_SEO2(u8* self, u32 idx)
{
    if (idx <= 0xd)
        return *(s32*)(self + (s64)(s32)idx * 4 + 0x6308);
    DevWarning_8ddb70("Stat index %i is invalid; see console for list of valid values");
    return 0;
}

// @decomp va=0x140e318a0 symbol=CTriggerAutoCrouch_EndTouch_SEO2 status=cleaned name=CTriggerAutoCrouch::vfunc_131 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerAutoCrouch_EndTouch_SEO2(void* self, IEntBigVT_SEO2* other)
{
    TriggerEndTouch_140E27840(self, other);
    if (other)
        other->IsPlayer();
}

// @decomp va=0x140e36ab0 symbol=CEntityFactoryDictionary_Create_SEO2 status=cleaned name=CEntityFactoryDictionary::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CEntityFactoryDictionary_Create_SEO2(IEntFactoryDict_SEO2* self, const char* name)
{
    IEntFactory_SEO2* f = (IEntFactory_SEO2*)self->FindFactory(name);
    if (!f)
        return NULL;
    return f->Create(name);
}

// @decomp va=0x140d5abb0 symbol=Server_LookupStringTableIndex_SEO2 status=cleaned name=sub_140d5abb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Server_LookupStringTableIndex_SEO2(const char* name)
{
    if (name && *name)
    {
        s32 idx = g_pStringTable_SEO2->FindStringIndex(name);
        if (idx != 0xffff)
            return idx;
    }
    return 0;
}

// @decomp va=0x140dddbc0 symbol=Player_SetLabel6DEC_SEO2 status=cleaned name=sub_140dddbc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetLabel6DEC_SEO2(u8* self, const char* str, s32 val)
{
    *(s32*)(self + 0x6e0c) = val;
    char* dst = (char*)(self + 0x6dec);
    StrCopyN_SEO2(dst, str, 0x20);
    dst[0x1f] = '\0';
}

// @decomp va=0x140dddbf0 symbol=Player_SetLabel6DCC_SEO2 status=cleaned name=sub_140dddbf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetLabel6DCC_SEO2(u8* self, s32 val, const char* str)
{
    *(s32*)(self + 0x6dc8) = val;
    char* dst = (char*)(self + 0x6dcc);
    StrCopyN_SEO2(dst, str, 0x20);
    dst[0x1f] = '\0';
}

// @decomp va=0x140cfc990 symbol=Ent_ValidateAndCall3D8_SEO2 status=cleaned name=sub_140cfc990 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 Ent_ValidateAndCall3D8_SEO2(IEntBigVT_SEO2* self, s32 mode)
{
    if ((u32)(mode + 2) > 1u)
        return self->CheckMode3D8(mode);
    DevWarning_8ddb70("Cannot set team to TEAM_ANY or TEAM_ANY_BUT_SPECTATOR! These defines should only be passed to functions, not set on an entity.");
    return 0;
}

// @decomp va=0x140d8ba80 symbol=Ent_SetNoSolidAndHide_SEO2 status=cleaned name=sub_140d8ba80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_SetNoSolidAndHide_SEO2(u8* self)
{
    u8* col = self + 0x328;
    SetSolidFlags_SEO2(col, *(u32*)(col + 0x28) | 4u);
    AddEffects_SEO2(self, 0x20);
}

// @decomp va=0x140d57260 symbol=CServerGameDLL_SetTeamFloat_SEO2 status=cleaned name=CServerGameDLL::vfunc_42 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_SetTeamFloat_SEO2(void* self, s32 teamIdx, f32 val)
{
    u8* team = (teamIdx >= 0 && teamIdx < g_nTeamCount_SEO2) ? g_pTeamList_SEO2[teamIdx] : NULL;
    *(f32*)(team + 0xc88) = val;
}

// @decomp va=0x140d8bfb0 symbol=Ent_TransferAndRemove_SEO2 status=cleaned name=sub_140d8bfb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_TransferAndRemove_SEO2(u8* self, void** pair)
{
    HelperVoid3_SEO2_140D8BFE0(self, pair[0], pair[1]);
    if (self)
        UTIL_Remove_SEO2(self + 0x40);
}

// @decomp va=0x140ccb790 symbol=Ent_EmitAnimAndStepA_SEO2 status=cleaned name=sub_140ccb790 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_EmitAnimAndStepA_SEO2(void* self)
{
    EmitAnimEvent_SEO2(self, true, 2);
    AdvanceFrame_SEO2(self, g_pGlobals_SEO2->frametime);
}

// @decomp va=0x140dbdf30 symbol=Ent_EmitAnimAndStepB_SEO2 status=cleaned name=sub_140dbdf30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_EmitAnimAndStepB_SEO2(void* self)
{
    EmitAnimEvent_SEO2(self, true, 2);
    AdvanceFrame_SEO2(self, g_pGlobals_SEO2->frametime);
}

// @decomp va=0x140d54fb0 symbol=CServerRandomStream_vfunc_5_SEO2 status=cleaned name=CServerRandomStream::vfunc_5 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CServerRandomStream_vfunc_5_SEO2(u8* self)
{
    if (g_bRandWarn_SEO2)
        DevWarning_8ddb70("blah");
    return ((IStreamVT_SEO2*)(self + 8))->v5();
}

// @decomp va=0x140e19010 symbol=CTeamVehicleSpawnPoint_Activate_SEO2 status=cleaned name=CTeamVehicleSpawnPoint::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTeamVehicleSpawnPoint_Activate_SEO2(u8* self)
{
    HelperVoid1_140E157F0(self);
    if ((u32)(*(s32*)(self + 0x594) - 1) > 0x7fu)
        UTIL_Remove_SEO2(self + 0x40);
}

// @decomp va=0x140e28350 symbol=CTriggerRemove_Touch_SEO2 status=cleaned name=CTriggerRemove::vfunc_130 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerRemove_Touch_SEO2(EntBigObj_SEO2* self, u8* other)
{
    if (self->fn_8c8(other) && other)
        UTIL_Remove_SEO2(other + 0x40);
}

// @decomp va=0x140c24ae0 symbol=ScriptMover_StopMode4_SEO2 status=cleaned name=sub_140c24ae0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptMover_StopMode4_SEO2(u8* self)
{
    if (*(s32*)(self + 0x14dc) != 4)
    {
        const char* name = HelperStr1_140B61E30(self);
        DevWarning_8ddb70("Mover %s is not moving to a train node\n", name);
        return;
    }
    HelperVoid2Int_SEO2(self, 0);
}

// @decomp va=0x140c5b9d0 symbol=Team_CallVFunc8E8_SEO2 status=cleaned name=sub_140c5b9d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Team_CallVFunc8E8_SEO2(s32 teamIdx)
{
    EntBigObj_SEO2* team = (teamIdx >= 0 && teamIdx < g_nTeamCount_SEO2) ? (EntBigObj_SEO2*)g_pTeamList_SEO2[teamIdx] : NULL;
    return team->fn_8e8();
}

// @decomp va=0x140d88890 symbol=Ent_MemMoveRange_SEO2 status=cleaned name=sub_140d88890 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* Ent_MemMoveRange_SEO2(const u8* first, const u8* last, u8* dst)
{
    size_t len = (size_t)(last - first);
    memmove(dst, first, len);
    return dst + len;
}

// @decomp va=0x140cc8ee0 symbol=Ent_EnsureInitAndNotify_SEO2 status=cleaned name=shared_vfunc_cc8ee0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Ent_EnsureInitAndNotify_SEO2(EntBigObj_SEO2* self)
{
    if (!*(void**)((u8*)self + 0xdd0))
        self->fn_8a8();
    self->fn_8f8(self);
}

// @decomp va=0x140ce81a0 symbol=Ent_NameMatchesD0_SEO2 status=cleaned name=shared_vfunc_ce81a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Ent_NameMatchesD0_SEO2(u8* self, const char* name)
{
    if (name)
    {
        const char* cur = *(const char**)(self + 0xd0);
        if (cur)
            return HelperInt2Str_SEO2(name, cur) == 0;
    }
    return false;
}

// @decomp va=0x140e2bf40 symbol=Trigger_SetFilterName_SEO2 status=cleaned name=sub_140e2bf40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Trigger_SetFilterName_SEO2(u8* self, u8* inputData)
{
    const char* s = HelperStr1_140C947A0(inputData + 0x10);
    if (!s || s[0] == '\0')
        s = NULL;
    *(const char**)(self + 0xb68) = s;
    HelperVoid1_140E2C0B0(self);
}

// @decomp va=0x140e306e0 symbol=CTriggerWind_UpdateOnRemove_SEO2 status=cleaned name=CTriggerWind::vfunc_134 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerWind_UpdateOnRemove_SEO2(u8* self)
{
    void* ctrl = *(void**)(self + 0xb50);
    if (ctrl)
    {
        Particle_RemoveAndDelete_140F63C90(ctrl);
        *(void**)(self + 0xb50) = NULL;
    }
    HelperVoid1B_140CF7B80(self);
}

// @decomp va=0x140e42300 symbol=Server_ResetGlobalState_SEO2 status=cleaned name=sub_140e42300 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Server_ResetGlobalState_SEO2()
{
    PurgeBuffers_140E5DCE0(g_ResetTarget_SEO2);
    g_ResetQ0_SEO2 = 0;
    g_ResetW8_SEO2 = 0;
    g_ResetD48_SEO2 = 0;
    g_ResetQ50_SEO2 = 0;
}

// ============================================================================
// Standard Scalar Deleting Destructors (operator delete sized)
// ============================================================================

// @decomp va=0x140d2a300 symbol=CServerGameEnts_ScalarDtor_SEO2 status=cleaned name=CServerGameEnts::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CServerGameEnts_ScalarDtor_SEO2(void* self, u32 flags)
{
    *(void**)self = g_vtable_A_141522678;
    if (flags & 1)
        OperatorDelete_SEO2(self, 8);
    return self;
}

// @decomp va=0x140d8f0f0 symbol=CPlayerMove_ScalarDtor_SEO2 status=cleaned name=CPlayerMove::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CPlayerMove_ScalarDtor_SEO2(void* self, u32 flags)
{
    *(void**)self = g_vtable_A_141564958;
    if (flags & 1)
        OperatorDelete_SEO2(self, 8);
    return self;
}

