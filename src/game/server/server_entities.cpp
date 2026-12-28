// Server-side entity, player, NPC, prop, trigger, helicopter, soundscape, and spawn point methods.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct CGlobalVarsServer_SE
{
    f64 realtime;               // +0x00
    u8 pad_08[0x08];
    f32 curtime;                // +0x10
};

struct CGlobalPoseBlock_SE
{
    Vector v0;
    Vector v1;
    Vector v2;
    Vector v3;
    f32 scale;
};

struct CEntityArrayInit_SE
{
    void* vtable;               // +0x00
    u8 pad_08[0xbd8];
    u64 m_Handles[8];           // +0xbe0..+0xc18
};

struct CBaseEntity_VSlotPair_SE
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
    virtual void v94() = 0;
    virtual void GetOrigin(Vector* outPos) = 0; // +0x4a8
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v9a() = 0; virtual void v9b() = 0; virtual void v9c() = 0; virtual void v9d() = 0;
    virtual void v9e() = 0; virtual void v9f() = 0; virtual void va0() = 0; virtual void va1() = 0;
    virtual void va2() = 0;
    virtual void ApplyAtOrigin(const Vector* pos, void* a3, s32 a4, void* a5) = 0; // +0x518
};

struct CTraceInitTriple_SE
{
    Vector v0;                  // +0x00
    Vector v1;                  // +0x0c
    Vector v2;                  // +0x18
    f32 m_flRange;              // +0x24
    f32 m_flParam0;             // +0x28
    f32 m_flParam1;             // +0x2c
    f32 m_flParam2;             // +0x30
    u32 pad_34;
    void* m_pOwner;             // +0x38
};

struct CAimTargetEnt_SE
{
    u8 pad_00[0x6650];
    Vector m_vAimTarget;        // +0x6650
    u8 pad_665c[0x10];
    s32 m_nTargetSlot;          // +0x666c
    u8 pad_6670[0x38];
    u8 m_bHasAimTarget;         // +0x66a8
    u8 pad_66a9[0x7f];
    u32 m_nAimFlags;            // +0x6728
};

struct CRealmEntity_SE
{
    u8 pad_00[0xae8];
    u64 m_uRealmMask;           // +0xae8
};

struct CFuncMoveLinear_SE
{
    u8 pad_00[0xbb8];
    f32 m_flBlockDamage;        // +0xbb8
};

struct CPhysImpact_SE
{
    u8 pad_00[0x68];
    void* m_pModelName;         // +0x68
    u8 pad_70[0x2b8];
    u8 m_Collision[0x7ec];      // +0x328
    f32 m_flMagnitude;          // +0xb14
};

struct CPropTimed_SE
{
    u8 pad_00[0x230];
    u32 m_iEFlags;              // +0x230
    u8 pad_234[0x10c4];
    s32 m_nActiveState;         // +0x12f8
    u8 pad_12fc[0x24];
    s32 m_nPhase;               // +0x1320
};

struct INetVarProxy_SE
{
    virtual void NetworkStateChanged(void* pVar) = 0; // +0x00
};

struct CPlayer_SE
{
    u8 pad_00[0x1608];
    f32 m_flViewPunchScale;     // +0x1608
    u8 pad_160c[0x4484];
    u8 m_LocalDataProxy[0x1dc]; // +0x5a90
    f32 m_flNetTime;            // +0x5c6c
    u8 pad_5c70[0x10];
    u32 m_nNetCounter;          // +0x5c80
    u8 pad_5c84[0x20];
    f32 m_flNetFloatA;          // +0x5ca4
    u8 pad_5ca8[0x08];
    f32 m_flNetFloatB;          // +0x5cb0
    u8 pad_5cb4[0x08];
    f32 m_flNetFloatC;          // +0x5cbc
    f32 m_flNetFloatD;          // +0x5cc0
};

#pragma pack(push, 4)
struct CMoveDataInit_SE
{
    void* vtable;               // +0x00
    u32 pad_08;                 // +0x08
    u64 q0c;                    // +0x0c
    u64 q14;                    // +0x14
    u32 d1c;                    // +0x1c
    u64 q20;                    // +0x20
    u32 d28;                    // +0x28
    u64 q2c;                    // +0x2c
    u32 d34;                    // +0x34
    u64 q38;                    // +0x38
    u32 d40;                    // +0x40
    u64 q44;                    // +0x44
    u64 q4c;                    // +0x4c
    u64 q54;                    // +0x54
};
#pragma pack(pop)

struct INetworkStringTable_SE
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void AddString(bool bIsServer, const char* value, s32 length, const void* userdata) = 0; // +0x40
};

struct CCombatVTable_SE
{
    virtual void v000() = 0; virtual void v001() = 0; virtual void v002() = 0; virtual void v003() = 0;
    virtual void v004() = 0; virtual void v005() = 0; virtual void v006() = 0; virtual void v007() = 0;
    virtual void v008() = 0; virtual void v009() = 0; virtual void v00a() = 0; virtual void v00b() = 0;
    virtual void v00c() = 0; virtual void v00d() = 0; virtual void v00e() = 0; virtual void v00f() = 0;
    virtual void v010() = 0; virtual void v011() = 0; virtual void v012() = 0; virtual void v013() = 0;
    virtual void v014() = 0; virtual void v015() = 0; virtual void v016() = 0; virtual void v017() = 0;
    virtual void v018() = 0; virtual void v019() = 0; virtual void v01a() = 0; virtual void v01b() = 0;
    virtual void v01c() = 0; virtual void v01d() = 0; virtual void v01e() = 0; virtual void v01f() = 0;
    virtual void v020() = 0; virtual void v021() = 0; virtual void v022() = 0; virtual void v023() = 0;
    virtual void v024() = 0; virtual void v025() = 0; virtual void v026() = 0; virtual void v027() = 0;
    virtual void v028() = 0; virtual void v029() = 0; virtual void v02a() = 0; virtual void v02b() = 0;
    virtual void v02c() = 0; virtual void v02d() = 0; virtual void v02e() = 0; virtual void v02f() = 0;
    virtual void v030() = 0; virtual void v031() = 0; virtual void v032() = 0; virtual void v033() = 0;
    virtual void v034() = 0; virtual void v035() = 0; virtual void v036() = 0; virtual void v037() = 0;
    virtual void v038() = 0; virtual void v039() = 0; virtual void v03a() = 0; virtual void v03b() = 0;
    virtual void v03c() = 0; virtual void v03d() = 0; virtual void v03e() = 0; virtual void v03f() = 0;
    virtual void v040() = 0; virtual void v041() = 0; virtual void v042() = 0; virtual void v043() = 0;
    virtual void v044() = 0; virtual void v045() = 0; virtual void v046() = 0; virtual void v047() = 0;
    virtual void v048() = 0; virtual void v049() = 0; virtual void v04a() = 0; virtual void v04b() = 0;
    virtual void v04c() = 0; virtual void v04d() = 0; virtual void v04e() = 0; virtual void v04f() = 0;
    virtual void v050() = 0; virtual void v051() = 0; virtual void v052() = 0; virtual void v053() = 0;
    virtual void v054() = 0; virtual void v055() = 0; virtual void v056() = 0; virtual void v057() = 0;
    virtual void v058() = 0; virtual void v059() = 0; virtual void v05a() = 0; virtual void v05b() = 0;
    virtual void v05c() = 0; virtual bool CanAffectGravity() = 0; // +0x2e8
    virtual void v05e() = 0; virtual void v05f() = 0;
    virtual void v060() = 0; virtual void v061() = 0; virtual void v062() = 0; virtual void v063() = 0;
    virtual void v064() = 0; virtual void v065() = 0; virtual void v066() = 0; virtual void v067() = 0;
    virtual void v068() = 0; virtual void v069() = 0; virtual void v06a() = 0; virtual void v06b() = 0;
    virtual void v06c() = 0; virtual void v06d() = 0; virtual void v06e() = 0; virtual void v06f() = 0;
    virtual void v070() = 0; virtual void v071() = 0; virtual void v072() = 0; virtual void v073() = 0;
    virtual void v074() = 0; virtual void v075() = 0; virtual void v076() = 0; virtual void v077() = 0;
    virtual void v078() = 0; virtual void v079() = 0; virtual void v07a() = 0; virtual void v07b() = 0;
    virtual void v07c() = 0; virtual void v07d() = 0; virtual void v07e() = 0; virtual void v07f() = 0;
    virtual void v080() = 0; virtual void v081() = 0; virtual void v082() = 0; virtual void v083() = 0;
    virtual void v084() = 0; virtual void v085() = 0; virtual void v086() = 0; virtual void v087() = 0;
    virtual void v088() = 0; virtual void v089() = 0; virtual void v08a() = 0; virtual void v08b() = 0;
    virtual void v08c() = 0; virtual void v08d() = 0; virtual void v08e() = 0; virtual void v08f() = 0;
    virtual void v090() = 0; virtual void v091() = 0; virtual void v092() = 0; virtual void v093() = 0;
    virtual void v094() = 0; virtual void v095() = 0; virtual void v096() = 0; virtual void v097() = 0;
    virtual void v098() = 0; virtual void v099() = 0; virtual void v09a() = 0; virtual void v09b() = 0;
    virtual void v09c() = 0; virtual void v09d() = 0; virtual void v09e() = 0; virtual void v09f() = 0;
    virtual void v0a0() = 0; virtual void v0a1() = 0; virtual void v0a2() = 0; virtual void v0a3() = 0;
    virtual void v0a4() = 0; virtual void v0a5() = 0; virtual void v0a6() = 0; virtual void v0a7() = 0;
    virtual const Vector* GetTargetPos(Vector* outPos) = 0; // +0x540
    virtual void v0a9() = 0; virtual void v0aa() = 0; virtual void v0ab() = 0;
    virtual void v0ac() = 0; virtual void v0ad() = 0; virtual void v0ae() = 0; virtual void v0af() = 0;
    virtual void v0b0() = 0; virtual void v0b1() = 0; virtual void v0b2() = 0; virtual void v0b3() = 0;
    virtual void v0b4() = 0; virtual void v0b5() = 0; virtual void v0b6() = 0; virtual void v0b7() = 0;
    virtual void v0b8() = 0; virtual void v0b9() = 0; virtual void v0ba() = 0; virtual void v0bb() = 0;
    virtual void v0bc() = 0; virtual void v0bd() = 0; virtual void v0be() = 0; virtual void v0bf() = 0;
    virtual void v0c0() = 0; virtual void v0c1() = 0; virtual void v0c2() = 0; virtual void v0c3() = 0;
    virtual void v0c4() = 0; virtual void v0c5() = 0; virtual void v0c6() = 0; virtual void v0c7() = 0;
    virtual void v0c8() = 0; virtual void v0c9() = 0; virtual void v0ca() = 0; virtual void v0cb() = 0;
    virtual void v0cc() = 0; virtual void v0cd() = 0; virtual void v0ce() = 0; virtual void v0cf() = 0;
    virtual void v0d0() = 0; virtual void v0d1() = 0; virtual void v0d2() = 0; virtual void v0d3() = 0;
    virtual void v0d4() = 0; virtual void v0d5() = 0; virtual void v0d6() = 0; virtual void v0d7() = 0;
    virtual void v0d8() = 0; virtual void v0d9() = 0; virtual void v0da() = 0; virtual void v0db() = 0;
    virtual void v0dc() = 0; virtual void v0dd() = 0; virtual void v0de() = 0; virtual void v0df() = 0;
    virtual void v0e0() = 0; virtual void v0e1() = 0; virtual void v0e2() = 0; virtual void v0e3() = 0;
    virtual void v0e4() = 0; virtual void v0e5() = 0; virtual void v0e6() = 0; virtual void v0e7() = 0;
    virtual void v0e8() = 0; virtual void v0e9() = 0; virtual void v0ea() = 0; virtual void v0eb() = 0;
    virtual void v0ec() = 0; virtual void v0ed() = 0; virtual void v0ee() = 0; virtual void v0ef() = 0;
    virtual void v0f0() = 0; virtual void v0f1() = 0; virtual void v0f2() = 0; virtual void v0f3() = 0;
    virtual void v0f4() = 0; virtual void v0f5() = 0; virtual void v0f6() = 0; virtual void v0f7() = 0;
    virtual void v0f8() = 0; virtual void v0f9() = 0; virtual void v0fa() = 0; virtual void v0fb() = 0;
    virtual void v0fc() = 0; virtual void NetworkStateChanged_Byte(void* pVar) = 0; // +0x7e8
    virtual void v0fe() = 0; virtual void v0ff() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v10a() = 0; virtual void v10b() = 0;
    virtual void v10c() = 0; virtual void v10d() = 0; virtual void v10e() = 0; virtual void v10f() = 0;
    virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0; virtual void v113() = 0;
    virtual void UpdatePlayerData() = 0; // +0x8a0
    virtual void ThinkStep() = 0;        // +0x8a8
    virtual void v116() = 0; virtual void v117() = 0;
    virtual void v118() = 0; virtual void v119() = 0; virtual void v11a() = 0; virtual void v11b() = 0;
    virtual void v11c() = 0; virtual void v11d() = 0; virtual void v11e() = 0; virtual void v11f() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v12a() = 0; virtual void v12b() = 0;
    virtual void v12c() = 0; virtual void v12d() = 0; virtual void v12e() = 0; virtual void v12f() = 0;
    virtual void v130() = 0; virtual void v131() = 0; virtual void v132() = 0;
    virtual void ApplyTargetPos(const Vector* pos) = 0; // +0x998
    virtual void v134() = 0; virtual void v135() = 0;
    virtual void GetAimAngles(Vector* outAngles) = 0;   // +0x9b0

    u8 pad_08[0x5b0];
    f32 m_flGravity;            // +0x5b8
    u8 pad_5bc[0x218c];
    s32 m_nUpdateCounter;       // +0x2748
};

struct CNPC_MeleeOnly_SE
{
    u8 pad_00[0x6790];
    u8 m_SchedA[0xe8];          // +0x6790
    u8 m_SchedB[0x10];          // +0x6878
};

struct CEnvSoundscapeTriggerable_SE
{
    u8 pad_00[0xb40];
    const char* m_pszSoundscapeName; // +0xb40
    s32 m_nSoundscapeIndex;          // +0xb48
};

struct CTriggerSoundscape_SE
{
    u8 pad_00[0xcf0];
    char m_szSoundscapeName[0x80];   // +0xcf0
    s32 m_nSoundscapeIndex;          // +0xd70
};

struct CVGuiScreen_SE
{
    u8 pad_00[0xb10];
    const char* m_pszPanelName; // +0xb10
};

extern "C" CGlobalVarsServer_SE* g_pGlobalsServerSE;
extern "C" CGlobalPoseBlock_SE g_GlobalPoseBlock;
extern "C" s32 g_nModKeyA;
extern "C" s32 g_nModKeyB;
extern "C" s32 g_nModKeyC;
extern "C" void* g_vtable_EntityArray[];
extern "C" void* g_vtable_MoveData[];
extern "C" INetworkStringTable_SE* g_pStringTableEffects;
extern "C" INetworkStringTable_SE* g_pStringTableVGuiScreen;
extern "C" u8* g_pSoundEnt;
extern "C" u8 g_SoundscapeSystemSE[];

extern "C" void Script_RaiseError(const char* fmt, ...);
extern "C" void CBaseEntity_QueryModFactor(void* self, s32 key, f32* outVal, f32* outExtra, u8 flag);
extern "C" void CBaseEntity_BaseCtorZero(void* self, s32 arg);
extern "C" void CCollisionProperty_SetSolid(void* pColl, s32 solidType);
extern "C" void* CreateWeaponInternal(const char* name, void* a2, const Vector* pos, const Vector* ang, void* a5, u8 bFlagA, u8 bFlagB);
extern "C" void CBaseEntity_SetNextThinkSE(void* self, f32 nextTime, const char* ctx);
extern "C" void CAimTargetEnt_ClearState(CAimTargetEnt_SE* self, s32 arg);
extern "C" void CBaseEntity_SetRealmMask(CRealmEntity_SE* self, u64 mask);
extern "C" void* CTakeDamageInfo_InitSE(void* outInfo, void* inflictor, void* attacker, f32 damage, s32 damageType);
extern "C" void CBaseEntity_TakeDamageSE(void* victim, void* dmgInfo);
extern "C" void CBaseEntity_BaseSpawnSE(void* self, s32 a2, s32 a3);
extern "C" void CPlayer_BaseTakeDamageScale(CPlayer_SE* self);
extern "C" void CPlayer_EmitSoundInternal(void* a1, void* self, const char* empty, void* a4, u32 a5, u32 a6, f32 a7, u8 a8, u8 a9);
extern "C" void AngleVectors_ForwardSE(const Vector* angles, Vector* forward);
extern "C" void CBaseHelicopter_BasePrecache(void* self);
extern "C" void CNPC_RegisterScheduleSE(void* self, void* pSched);
extern "C" Vector* CPlayer_EyeAnglesSE(void* self, Vector* outAngles);
extern "C" void AngleVectors_FullSE(const Vector* angles, Vector* forward, Vector* right, Vector* up);
extern "C" void CSoundEnt_BaseActivateSE(void* self);
extern "C" void UTIL_RemoveSE(void* pEntOffset);
extern "C" s32 SoundscapeSystem_FindIndexSE(void* pSys, const char* name);
extern "C" void CTrigger_BaseEndTouchSE(void* self, void* pOther);

// @decomp va=0x140e1a080 symbol=SetGlobalPoseVectors status=cleaned name=SetGlobalPoseVectors subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetGlobalPoseVectors(
    const Vector* a,
    const Vector* b,
    const Vector* c,
    const Vector* d,
    f32 scale)
{
    g_GlobalPoseBlock.v0.x = a->x;
    g_GlobalPoseBlock.v0.y = a->y;
    g_GlobalPoseBlock.v0.z = a->z;
    g_GlobalPoseBlock.v1.x = b->x;
    g_GlobalPoseBlock.v1.y = b->y;
    g_GlobalPoseBlock.v1.z = b->z;
    g_GlobalPoseBlock.v2.x = c->x;
    g_GlobalPoseBlock.v2.y = c->y;
    g_GlobalPoseBlock.v2.z = c->z;
    g_GlobalPoseBlock.v3.x = d->x;
    g_GlobalPoseBlock.v3.y = d->y;
    g_GlobalPoseBlock.v3.z = d->z;
    g_GlobalPoseBlock.scale = scale;
}

// @decomp va=0x140c36d10 symbol=CBaseEntity_GetScaledModFactor status=cleaned name=CBaseEntity::GetScaledModFactor subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CBaseEntity_GetScaledModFactor(void* self)
{
    f32 valA = 0.0f;
    f32 valB = 0.0f;
    CBaseEntity_QueryModFactor(self, g_nModKeyA, &valA, &valB, 0);
    valB = 0.0f;
    f32 tmpB = 0.0f;
    CBaseEntity_QueryModFactor(self, g_nModKeyB, &valB, &tmpB, 0);
    return (1.0f - valB) * valA;
}

// @decomp va=0x140c36d90 symbol=CBaseEntity_GetModMultiplier status=cleaned name=CBaseEntity::GetModMultiplier subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CBaseEntity_GetModMultiplier(void* self)
{
    f32 val = 0.0f;
    f32 tmp = 0.0f;
    CBaseEntity_QueryModFactor(self, g_nModKeyC, &val, &tmp, 0);
    return val * 2.0f + 1.0f;
}

// @decomp va=0x140c81e60 symbol=CEntityArray_Ctor status=cleaned name=CEntityArray::CEntityArray subsys=server_and_world
extern "C" DECOMP_NOINLINE CEntityArrayInit_SE* CEntityArray_Ctor(CEntityArrayInit_SE* self)
{
    CBaseEntity_BaseCtorZero(self, 0);
    self->vtable = g_vtable_EntityArray;
    self->m_Handles[0] = 0xffffffffffffffffull;
    self->m_Handles[1] = 0xffffffffffffffffull;
    self->m_Handles[2] = 0xffffffffffffffffull;
    self->m_Handles[3] = 0xffffffffffffffffull;
    self->m_Handles[4] = 0xffffffffffffffffull;
    self->m_Handles[5] = 0xffffffffffffffffull;
    self->m_Handles[6] = 0xffffffffffffffffull;
    self->m_Handles[7] = 0xffffffffffffffffull;
    return self;
}

// @decomp va=0x140c96400 symbol=CBaseEntity_ApplyAtOwnOrigin status=cleaned name=CBaseEntity::ApplyAtOwnOrigin subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseEntity_ApplyAtOwnOrigin(
    CBaseEntity_VSlotPair_SE* self,
    void* a2,
    s32 a3,
    void* a4)
{
    Vector pos;
    self->GetOrigin(&pos);
    self->ApplyAtOrigin(&pos, a2, a3, a4);
}

static FORCEINLINE void* Script_CreateWeaponCommon(
    const char* name,
    const Vector* pos,
    const Vector* ang,
    u8 bFlagA,
    u8 bFlagB)
{
    Vector localAng;
    localAng.x = ang->x;
    localAng.y = ang->y;
    localAng.z = ang->z;
    void* weap = CreateWeaponInternal(name, NULL, pos, &localAng, NULL, bFlagA, bFlagB);
    if (!weap)
    {
        Script_RaiseError("Unable to create weapon %s", name);
    }
    return weap;
}

// @decomp va=0x140e47290 symbol=Script_CreateWeapon_Mode00 status=cleaned name=Script_CreateWeapon_Mode00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Script_CreateWeapon_Mode00(const char* name, const Vector* pos, const Vector* ang)
{
    return Script_CreateWeaponCommon(name, pos, ang, 0, 0);
}

// @decomp va=0x140e47310 symbol=Script_CreateWeapon_Mode10 status=cleaned name=Script_CreateWeapon_Mode10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Script_CreateWeapon_Mode10(const char* name, const Vector* pos, const Vector* ang)
{
    return Script_CreateWeaponCommon(name, pos, ang, 1, 0);
}

// @decomp va=0x140e47390 symbol=Script_CreateWeapon_Mode01 status=cleaned name=Script_CreateWeapon_Mode01 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Script_CreateWeapon_Mode01(const char* name, const Vector* pos, const Vector* ang)
{
    return Script_CreateWeaponCommon(name, pos, ang, 0, 1);
}

// @decomp va=0x140ca7660 symbol=CTraceInit_CopyThreeVectors status=cleaned name=CTraceInit::CopyThreeVectors subsys=server_and_world
extern "C" DECOMP_NOINLINE CTraceInitTriple_SE* CTraceInit_CopyThreeVectors(
    CTraceInitTriple_SE* self,
    const Vector* a,
    const Vector* b,
    const Vector* c,
    f32 p0,
    f32 p1,
    f32 p2,
    void* owner)
{
    self->v0.x = a->x;
    self->v0.y = a->y;
    self->v0.z = a->z;
    self->v1.x = b->x;
    self->v1.y = b->y;
    self->v1.z = b->z;
    self->v2.x = c->x;
    self->v2.y = c->y;
    self->v2.z = c->z;
    self->m_flParam0 = p0;
    self->m_pOwner = owner;
    self->m_flParam2 = p2;
    self->m_flParam1 = p1;
    self->m_flRange = 4000.0f;
    return self;
}

// @decomp va=0x140cb20d0 symbol=CAimTargetEnt_SetAimTarget status=cleaned name=CAimTargetEnt::SetAimTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAimTargetEnt_SetAimTarget(CAimTargetEnt_SE* self, const Vector* targetPos)
{
    self->m_nTargetSlot = -1;
    CAimTargetEnt_ClearState(self, 0);
    self->m_bHasAimTarget = 1;
    self->m_vAimTarget.x = targetPos->x;
    self->m_vAimTarget.y = targetPos->y;
    self->m_vAimTarget.z = targetPos->z;
    self->m_nAimFlags = 0;
}

// @decomp va=0x140d0ac40 symbol=CBaseEntity_AddToRealm status=cleaned name=CBaseEntity::AddToRealm subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseEntity_AddToRealm(CRealmEntity_SE* self, u32 realmIdx)
{
    if (realmIdx > 64u)
    {
        Script_RaiseError("Attempted to add entity to realm %i with index less than 0 or greater than %d.", realmIdx, 63);
    }
    CBaseEntity_SetRealmMask(self, self->m_uRealmMask | (1ull << realmIdx));
}

// @decomp va=0x140d0ac90 symbol=CBaseEntity_RemoveFromRealm status=cleaned name=CBaseEntity::RemoveFromRealm subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseEntity_RemoveFromRealm(CRealmEntity_SE* self, u32 realmIdx)
{
    if (realmIdx > 64u)
    {
        Script_RaiseError("Attempted to remove entity from realm %i with index less than 0 or greater than %d.", realmIdx, 63);
    }
    CBaseEntity_SetRealmMask(self, self->m_uRealmMask & ~(1ull << realmIdx));
}

#pragma float_control(precise, on)
// @decomp va=0x140d538e0 symbol=CFuncMoveLinear_Blocked status=cleaned name=CFuncMoveLinear::vfunc_132 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CFuncMoveLinear_Blocked(CFuncMoveLinear_SE* self, void* pOther)
{
    f32 dmg = self->m_flBlockDamage;
    if (dmg != 0.0f)
    {
        u8 dmgInfo[0x80];
        void* info = CTakeDamageInfo_InitSE(dmgInfo, self, self, dmg, 1);
        CBaseEntity_TakeDamageSE(pOther, info);
    }
}

// @decomp va=0x140d8cdb0 symbol=CPhysImpact_Spawn status=cleaned name=CPhysImpact::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPhysImpact_Spawn(CPhysImpact_SE* self)
{
    CBaseEntity_BaseSpawnSE(self, 0, 0);
    CCollisionProperty_SetSolid(self->m_Collision, 0);
    self->m_pModelName = NULL;
    if (self->m_flMagnitude == 0.0f)
    {
        self->m_flMagnitude = 256.0f;
    }
}
#pragma float_control(precise, off)

// @decomp va=0x140db7c70 symbol=CMoveData_Init status=cleaned name=CMoveData::CMoveData subsys=server_and_world
extern "C" DECOMP_NOINLINE CMoveDataInit_SE* CMoveData_Init(CMoveDataInit_SE* self)
{
    self->vtable = g_vtable_MoveData;
    self->q0c = 0;
    self->q14 = 0;
    self->q20 = 0;
    self->d1c = 0;
    self->q2c = 0;
    self->d28 = 0;
    self->q38 = 0;
    self->d34 = 0;
    self->q44 = 0;
    self->d40 = 0;
    self->q4c = 0;
    self->q54 = 0;
    return self;
}

// @decomp va=0x140dbb880 symbol=CPlayer_GetBoneSlots status=cleaned name=CPlayer::vfunc_143 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPlayer_GetBoneSlots(u8* self, void** outSlots)
{
    outSlots[0] = self + 0x600c;
    outSlots[1] = self + 0x6034;
    outSlots[2] = self + 0x605c;
    outSlots[6] = self + 0x6070;
    outSlots[3] = self + 0x6084;
    outSlots[4] = self + 0x6098;
    outSlots[5] = self + 0x60ac;
    return 10;
}

// @decomp va=0x140dd3dd0 symbol=CPlayer_ScaledViewPunchUpdate status=cleaned name=CPlayer::vfunc_176 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_ScaledViewPunchUpdate(CPlayer_SE* self)
{
    f32 saved = self->m_flViewPunchScale;
    self->m_flViewPunchScale = saved * 0.125f;
    CPlayer_BaseTakeDamageScale(self);
    self->m_flViewPunchScale = saved;
}

#pragma float_control(precise, on)
// @decomp va=0x140dd5580 symbol=CPlayer_SetNetFloatA status=cleaned name=CPlayer::vfunc_346 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloatA(CPlayer_SE* self, f32 val)
{
    f32* pVar = &self->m_flNetFloatA;
    if (*pVar != val)
    {
        ((INetVarProxy_SE*)((u8*)pVar - 0x214))->NetworkStateChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x140dd56c0 symbol=CPlayer_SetNetFloatB status=cleaned name=CPlayer::SetNetFloatB subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloatB(CPlayer_SE* self, f32 val)
{
    f32* pVar = &self->m_flNetFloatB;
    if (*pVar != val)
    {
        ((INetVarProxy_SE*)((u8*)pVar - 0x220))->NetworkStateChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x140dd5900 symbol=CPlayer_SetNetFloatC status=cleaned name=CPlayer::SetNetFloatC subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloatC(CPlayer_SE* self, f32 val)
{
    f32* pVar = &self->m_flNetFloatC;
    if (*pVar != val)
    {
        ((INetVarProxy_SE*)((u8*)pVar - 0x22c))->NetworkStateChanged(pVar);
        *pVar = val;
    }
}

// @decomp va=0x140dd5940 symbol=CPlayer_SetNetFloatD status=cleaned name=CPlayer::SetNetFloatD subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetNetFloatD(CPlayer_SE* self, f32 val)
{
    f32* pVar = &self->m_flNetFloatD;
    if (*pVar != val)
    {
        ((INetVarProxy_SE*)((u8*)pVar - 0x230))->NetworkStateChanged(pVar);
        *pVar = val;
    }
}
#pragma float_control(precise, off)

// @decomp va=0x140dd9e60 symbol=CPlayer_EmitSoundDefault status=cleaned name=CPlayer::EmitSoundDefault subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_EmitSoundDefault(
    void* self,
    void* unused,
    void* a3,
    u32 a4,
    u32 a5,
    f32 a6,
    u8 a7)
{
    (void)unused;
    CPlayer_EmitSoundInternal(self, self, "", a3, a4, a5, a6, a7, 0);
}

// @decomp va=0x140df9860 symbol=CPropTimed_MarkPendingThink status=cleaned name=CPropTimed::MarkPendingThink subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPropTimed_MarkPendingThink(CPropTimed_SE* self)
{
    if (self->m_nActiveState != 0)
    {
        CGlobalVarsServer_SE* g = g_pGlobalsServerSE;
        self->m_nPhase = 2;
        CBaseEntity_SetNextThinkSE(self, g->curtime, NULL);
        self->m_iEFlags |= 0x10000000u;
        return;
    }
    self->m_iEFlags |= 0x10000000u;
}

// @decomp va=0x140cd4800 symbol=CBaseCombatCharacter_ForwardTargetPos status=cleaned name=CBaseCombatCharacter::vfunc_308 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseCombatCharacter_ForwardTargetPos(
    CCombatVTable_SE* self,
    CCombatVTable_SE* other)
{
    Vector tmp;
    self->ApplyTargetPos(other->GetTargetPos(&tmp));
}

// @decomp va=0x140cdb7c0 symbol=CBaseCombatCharacter_GetForwardVector status=cleaned name=shared_vfunc_cdb7c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* CBaseCombatCharacter_GetForwardVector(
    CCombatVTable_SE* self,
    Vector* outForward)
{
    Vector ang;
    self->GetAimAngles(&ang);
    AngleVectors_ForwardSE(&ang, outForward);
    return outForward;
}

// @decomp va=0x140d2c970 symbol=CBaseHelicopter_Precache status=cleaned name=CBaseHelicopter::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_Precache(void* self)
{
    CBaseHelicopter_BasePrecache(self);
    g_pStringTableEffects->AddString(true, "ShakeRopes", -1, NULL);
}

// @decomp va=0x140d2f170 symbol=CBaseHelicopter_ThinkStep status=cleaned name=CBaseHelicopter::vfunc_490 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_ThinkStep(CCombatVTable_SE* self)
{
    self->ThinkStep();
    CBaseEntity_SetNextThinkSE(self, g_pGlobalsServerSE->curtime + 0.5f, NULL);
}

// @decomp va=0x140d44ae0 symbol=CEnvShake_Precache status=cleaned name=CEnvShake::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEnvShake_Precache(void* self)
{
    (void)self;
    g_pStringTableEffects->AddString(true, "ShakeRopes", -1, NULL);
}

// @decomp va=0x140d709c0 symbol=CNPC_MeleeOnly_InitSchedules status=cleaned name=CNPC_MeleeOnly::vfunc_417 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CNPC_MeleeOnly_InitSchedules(CNPC_MeleeOnly_SE* self)
{
    CNPC_RegisterScheduleSE(self, self->m_SchedA);
    CNPC_RegisterScheduleSE(self, self->m_SchedB);
    return true;
}

// @decomp va=0x140d88ec0 symbol=CPlayer_EyeUpVector status=cleaned name=CPlayer::vfunc_344 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* CPlayer_EyeUpVector(void* self, Vector* outUp)
{
    Vector ang;
    CPlayer_EyeAnglesSE(self, &ang);
    AngleVectors_FullSE(&ang, NULL, NULL, outUp);
    return outUp;
}

// @decomp va=0x140d88ef0 symbol=CPlayer_EyeRightVector status=cleaned name=CPlayer::vfunc_345 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* CPlayer_EyeRightVector(void* self, Vector* outRight)
{
    Vector ang;
    CPlayer_EyeAnglesSE(self, &ang);
    AngleVectors_FullSE(&ang, NULL, outRight, NULL);
    return outRight;
}

// @decomp va=0x140de9360 symbol=CPlayerResource_ResourceThink status=cleaned name=CPlayerResource::vfunc_275 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayerResource_ResourceThink(CCombatVTable_SE* self)
{
    self->m_nUpdateCounter++;
    self->UpdatePlayerData();
    CBaseEntity_SetNextThinkSE(self, g_pGlobalsServerSE->curtime, NULL);
}

// @decomp va=0x140e069e0 symbol=CSoundEnt_Activate status=cleaned name=CSoundEnt::vfunc_40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSoundEnt_Activate(u8* self)
{
    CSoundEnt_BaseActivateSE(self);
    if (g_pSoundEnt)
    {
        UTIL_RemoveSE(g_pSoundEnt + 0x40);
    }
    g_pSoundEnt = self;
}

// @decomp va=0x140e08cc0 symbol=CEnvSoundscapeTriggerable_Precache status=cleaned name=CEnvSoundscapeTriggerable::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEnvSoundscapeTriggerable_Precache(CEnvSoundscapeTriggerable_SE* self)
{
    const char* name = self->m_pszSoundscapeName;
    if (name)
    {
        self->m_nSoundscapeIndex = SoundscapeSystem_FindIndexSE(g_SoundscapeSystemSE, name);
    }
}

// @decomp va=0x140e090c0 symbol=CTriggerSoundscape_Precache status=cleaned name=CTriggerSoundscape::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerSoundscape_Precache(CTriggerSoundscape_SE* self)
{
    if (self->m_szSoundscapeName[0] != '\0')
    {
        self->m_nSoundscapeIndex = SoundscapeSystem_FindIndexSE(g_SoundscapeSystemSE, self->m_szSoundscapeName);
    }
}

// @decomp va=0x140e190b0 symbol=CNPCProwlerSpawnPoint_GetBounds status=cleaned name=CNPCProwlerSpawnPoint::vfunc_276 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPCProwlerSpawnPoint_GetBounds(void* self, Vector* mins, Vector* maxs)
{
    (void)self;
    mins->x = -16.0f;
    mins->y = -16.0f;
    mins->z = 0.0f;
    maxs->x = 16.0f;
    maxs->y = 16.0f;
    maxs->z = 72.0f;
}

// @decomp va=0x140e19290 symbol=CDropPodSpawnPoint_GetBounds status=cleaned name=CDropPodSpawnPoint::vfunc_276 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CDropPodSpawnPoint_GetBounds(void* self, Vector* mins, Vector* maxs)
{
    (void)self;
    mins->x = -64.0f;
    mins->y = -64.0f;
    mins->z = 0.0f;
    maxs->x = 64.0f;
    maxs->y = 64.0f;
    maxs->z = 150.0f;
}

// @decomp va=0x140e2b2f0 symbol=CTriggerGravity_EndTouch status=cleaned name=CTriggerGravity::vfunc_131 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTriggerGravity_EndTouch(void* self, CCombatVTable_SE* pOther)
{
    CTrigger_BaseEndTouchSE(self, pOther);
    if (pOther->CanAffectGravity())
    {
        pOther->m_flGravity = 1.0f;
    }
}

// @decomp va=0x140e3faf0 symbol=CVGuiScreen_Precache status=cleaned name=CVGuiScreen::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CVGuiScreen_Precache(CVGuiScreen_SE* self)
{
    const char* name = self->m_pszPanelName;
    if (name)
    {
        g_pStringTableVGuiScreen->AddString(true, name, -1, NULL);
    }
}
