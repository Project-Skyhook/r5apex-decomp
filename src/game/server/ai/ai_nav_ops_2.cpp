// @decomp-flags /fp:precise
// Server AI Navigation, Schedule, Follow Behavior & Actor Helpers (Unit 2)
// Source Engine game/server/ai module

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

#define AI_VPAD1(n) virtual void _vp_##n() = 0;
#define AI_VPAD4(n) AI_VPAD1(n##_0) AI_VPAD1(n##_1) AI_VPAD1(n##_2) AI_VPAD1(n##_3)
#define AI_VPAD16(n) AI_VPAD4(n##_0) AI_VPAD4(n##_1) AI_VPAD4(n##_2) AI_VPAD4(n##_3)
#define AI_VPAD64(n) AI_VPAD16(n##_0) AI_VPAD16(n##_1) AI_VPAD16(n##_2) AI_VPAD16(n##_3)

struct AI_MemAllocVT2
{
    void* _pad[5];
    void (*Free)(void* pAlloc, void* pMem); // +0x28
};

struct IAI_MemAlloc2
{
    AI_MemAllocVT2* vt;
};

struct IAI_Rng2
{
    AI_VPAD1(a) AI_VPAD1(b) AI_VPAD1(c)
    virtual s32 RandomInt(s32 nMin, s32 nMax) = 0; // +0x18
};

struct IAI_Behavior2
{
    AI_VPAD4(a) AI_VPAD4(b) AI_VPAD4(c)
    virtual bool IsActive60() = 0;     // +0x60
    AI_VPAD1(d)
    virtual f32 GetMinRange70() = 0;   // +0x70
    virtual f32 GetMaxRange78() = 0;   // +0x78
    AI_VPAD4(e)
    virtual void OnUpdateA0() = 0;     // +0xA0
};

struct IAI_FollowBehVT2
{
    AI_VPAD16(a) AI_VPAD16(b) AI_VPAD4(c) AI_VPAD1(d)
    virtual bool CanSelect128() = 0;   // +0x128
};

struct AI_BaseActor2;

struct IAI_ActorVT2
{
    AI_VPAD64(a) AI_VPAD4(b) AI_VPAD4(c)
    virtual AI_BaseActor2* GetSubObj240() = 0;   // +0x240
    AI_VPAD4(d) AI_VPAD4(e) AI_VPAD4(f)
    virtual bool IsNavValid2A8() = 0;            // +0x2A8
    AI_VPAD4(g) AI_VPAD1(h0) AI_VPAD1(h1) AI_VPAD1(h2)
    virtual bool IsPlayer2E8() = 0;              // +0x2E8
    virtual bool IsBigTarget2F0() = 0;           // +0x2F0
    AI_VPAD16(i) AI_VPAD16(j)
    virtual AI_BaseActor2* GetEnemy3F8() = 0;    // +0x3F8
    AI_VPAD64(k) AI_VPAD16(l) AI_VPAD4(m) AI_VPAD4(n) AI_VPAD1(o0) AI_VPAD1(o1)
    virtual bool CheckState6D0(s32 nFlag) = 0;   // +0x6D0
    AI_VPAD64(p) AI_VPAD16(q) AI_VPAD4(r) AI_VPAD4(s) AI_VPAD1(t0) AI_VPAD1(t1) AI_VPAD1(t2)
    virtual Vector* GetAngles9B0(Vector* pOut) = 0; // +0x9B0
    AI_VPAD64(u) AI_VPAD16(v) AI_VPAD4(w) AI_VPAD4(x) AI_VPAD1(y0)
    virtual s32 SelectSchedC80() = 0;            // +0xC80
    AI_VPAD4(z) AI_VPAD4(aa) AI_VPAD1(ab0) AI_VPAD1(ab1)
    virtual s32 SelectSchedCD8() = 0;            // +0xCD8
    AI_VPAD4(ac) AI_VPAD4(ad) AI_VPAD1(ae0) AI_VPAD1(ae1)
    virtual void SetMoveActD30(s32 nAct) = 0;    // +0xD30
    AI_VPAD1(af0) AI_VPAD1(af1) AI_VPAD1(af2)
    virtual void* GetInfoD50() = 0;              // +0xD50
    AI_VPAD4(ag) AI_VPAD1(ah0) AI_VPAD1(ah1) AI_VPAD1(ah2)
    virtual bool TryHullMoveD90(void* a2, void* a3, void* a4, f32 f1, f32 f2, f32 f3) = 0; // +0xD90
    AI_VPAD4(ai) AI_VPAD1(aj0)
    virtual bool CheckEnemyDC0(void* pEnemy) = 0; // +0xDC0
    AI_VPAD16(ak) AI_VPAD4(al) AI_VPAD4(am) AI_VPAD4(an) AI_VPAD1(ao0)
    virtual bool CheckFlagEB0() = 0;             // +0xEB0
};

// ---------------------------------------------------------------------------
// Structures
// ---------------------------------------------------------------------------

struct AI_GlobalVars2
{
    u8 _pad00[0x10];
    f32 m_flCurTime;            // +0x10
    u8 _pad14[0x64];
    u8* m_pServerState78;       // +0x78
};

struct AI_EntityEntry2
{
    void* m_pEntity;            // +0x00
    s32 m_nSerial;              // +0x08
    u8 _pad0C[0x24];
};
static_assert(sizeof(AI_EntityEntry2) == 0x30, "AI_EntityEntry2 size");

struct AI_SettingsEntry2
{
    u8 _pad00[0x52];
    char m_szName52[0x50];      // +0x52
    char m_szNameA2[0x50];      // +0xA2
    char m_szNameF2[0x50];      // +0xF2
    u8 _pad142[0x6D6];
    char m_szStr818[0x50];      // +0x818
    char m_szStr868[0x50];      // +0x868
    char m_szStr8B8[0x50];      // +0x8B8
    u8 _pad908[0x7D4];
    s32 m_iField10DC;           // +0x10DC
    u8 _pad10E0[0x7F8];
    f32 m_flField18D8;          // +0x18D8
    u8 _pad18DC[0xD0];
    s32 m_nField19AC;           // +0x19AC
    u8 _pad19B0[0x9C];
    u8 m_bField1A4C;            // +0x1A4C
    u8 _pad1A4D[0x3C3];
};
static_assert(sizeof(AI_SettingsEntry2) == 0x1E10, "AI_SettingsEntry2 size");

struct AI_ScheduleInfo2
{
    s32 m_iScheduleID;          // +0x00
    u8 _pad04[0xB4];
};
static_assert(sizeof(AI_ScheduleInfo2) == 0xB8, "AI_ScheduleInfo2 size");

struct AI_NavPath2
{
    u8 _pad00[0x10];
    void* m_pGoalNode;          // +0x10
    u8 _pad18[0x44];
    s32 m_nField5C;             // +0x5C
    u32 _pad60;
    s32 m_nField64;             // +0x64
    u32 m_hTarget68;            // +0x68
    u8 _pad6C[0x30];
    s32 m_nMoveAct9C;           // +0x9C
    u8 _padA0[0x58];
    s32 m_nGoalTypeF8;          // +0xF8
};

struct AI_Navigator2
{
    void** m_vtable;            // +0x00
    struct AI_BaseActor2* m_pOuter; // +0x08
    u8 _pad10[0x08];
    s32 m_nNavType18;           // +0x18
    u8 _pad1C[0x24];
    AI_NavPath2* m_pPath40;     // +0x40
    u8 _pad48[0x20];
    void** m_ppNode68;          // +0x68
    u8 _pad70[0x2C];
    f32 m_flField9C;            // +0x9C
    u8 _padA0[0xB8];
    u32 m_nNavCaps158;          // +0x158
};

struct AI_MoveObj2
{
    u8 _pad00[0x30];
    void* m_pField30;           // +0x30
};

struct AI_EnemyMem2
{
    u8 _pad00[0x14];
    u32 m_hHandle14;            // +0x14
    u32 m_hHandle18;            // +0x18
};

struct AI_DamageInfo2
{
    u8 _pad00[0x38];
    f32 m_flDamage38;           // +0x38
};

struct AI_BaseActor2
{
    void** m_vtable;            // +0x00
    u8 _pad08[0x50];
    s16 m_nEdictIdx;            // +0x58
    u8 _pad5A[0x1D6];
    u32 m_nEFlags230;           // +0x230
    u32 m_nFlags234;            // +0x234
    u8 _pad238[0xD8];
    u32 m_hHandle310;           // +0x310
    u8 _pad314[0x90];
    s32 m_nMoveType3A4;         // +0x3A4
    u8 _pad3A8[0x1C];
    u32 m_hOwner3C4;            // +0x3C4
    u8 _pad3C8[0x20];
    Vector m_vField3E8;         // +0x3E8
    u8 _pad3F4[0x5C];
    Vector m_vAbsOrigin450;     // +0x450
    u8 _pad45C[0x14];
    f32 m_flField470;           // +0x470
    u8 _pad474[0xE0];
    Vector m_vOrigin554;        // +0x554
    Vector m_vAngles560;        // +0x560
    u8 _pad56C[0x28];
    s32 m_nField594;            // +0x594
    u8 _pad598[0x20];
    f32 m_flField5B8;           // +0x5B8
    u8 _pad5BC[0x558];
    f32 m_flFieldB14;           // +0xB14
    u8 _padB18[0x50];
    u32 m_hFieldB68;            // +0xB68
    f32 m_flFieldB6C;           // +0xB6C
    u8 _padB70[0x1C];
    u8 m_bFieldB8C;             // +0xB8C
    u8 _padB8D[0x233];
    u8 m_bFieldDC0;             // +0xDC0
    u8 _padDC1[0x833];
    s32 m_nHullIdx15F4;         // +0x15F4
    u8 _pad15F8[0x80];
    f32 m_flField1678;          // +0x1678
    u8 _pad167C[0x0C];
    u8 m_Field1688[0x10C];      // +0x1688
    s32 m_nField1794;           // +0x1794
    s32 m_nField1798;           // +0x1798
    u8 _pad179C[0x41DC];
    AI_ScheduleInfo2* m_pPrevSched; // +0x5978
    AI_ScheduleInfo2* m_pCurSched;  // +0x5980
    s32 m_nSchedVal5988;        // +0x5988
    u8 _pad598C[0x14];
    s32 m_nAct59A0;             // +0x59A0
    u8 _pad59A4[0x30];
    f32 m_flField59D4;          // +0x59D4
    u8 _pad59D8[0x30];
    void* m_pBehavior5A08;      // +0x5A08
    u8 _pad5A10[0x24];
    u32 m_nCondBits[4];         // +0x5A34..+0x5A40
    u8 _pad5A44[0x28];
    s32 m_nNPCState5A6C;        // +0x5A6C
    u8 _pad5A70[0x3C];
    s32 m_nCurAct5AAC;          // +0x5AAC
    u8 _pad5AB0[0x20];
    u8 m_Field5AD0[0x48];       // +0x5AD0
    s32 m_nField5B18;           // +0x5B18
    u8 _pad5B1C[0x08];
    s32 m_nSeq5B24;             // +0x5B24
    u8 _pad5B28[0x18];
    s32 m_iSettingsIdx;         // +0x5B40
    s32 m_nField5B44;           // +0x5B44
    AI_EnemyMem2* m_pEnemyMem;  // +0x5B48
    u8 _pad5B50[0x44];
    u32 m_hEnemy5B94;           // +0x5B94
    u8 _pad5B98[0x08];
    f32 m_flField5BA0;          // +0x5BA0
    u8 _pad5BA4[0x54];
    u32 m_nFlags5BF8;           // +0x5BF8
    u32 m_nFlags5BFC;           // +0x5BFC
    u8 _pad5C00[0x28];
    AI_Navigator2* m_pNavigator; // +0x5C28
    u8 _pad5C30[0x08];
    AI_MoveObj2* m_pMoveObj5C38; // +0x5C38
    u8 _pad5C40[0x10];
    u32 m_hHandle5C50;          // +0x5C50
    u8 _pad5C54[0x14];
    f32 m_flField5C68;          // +0x5C68
    u8 _pad5C6C[0x2C];
    f32 m_flYaw5C98;            // +0x5C98
    u8 _pad5C9C[0x18];
    s32 m_nSavedMoveType;       // +0x5CB4
    u32 m_nSavedFlags;          // +0x5CB8
    u8 _pad5CBC[0x14];
    s32* m_pField5CD0;          // +0x5CD0
    u32 m_nFlags5CD8;           // +0x5CD8
    u8 _pad5CDC[0x08];
    u32 m_hHandle5CE4;          // +0x5CE4
    u8 _pad5CE8[0x0C];
    f32 m_flField5CF4;          // +0x5CF4
    u8 _pad5CF8[0x1C];
    f32 m_flField5D14;          // +0x5D14
    u8 _pad5D18[0x20];
    f32 m_flField5D38;          // +0x5D38
    u8 _pad5D3C[0x40];
    s32 m_nField5D7C;           // +0x5D7C
    u8 _pad5D80[0x74];
    s32 m_nField5DF4;           // +0x5DF4
    u8 _pad5DF8[0x07];
    u8 m_bField5DFF;            // +0x5DFF
    u8 _pad5E00[0x88];
    AI_BaseActor2* m_pHint5E88; // +0x5E88
    u32 m_hHandle5E90;          // +0x5E90
    u8 _pad5E94[0x0C];
    f32 m_flRangeMinA0;         // +0x5EA0
    f32 m_flRangeMaxA4;         // +0x5EA4
    f32 m_flRangeMinA8;         // +0x5EA8
    f32 m_flRangeMaxAC;         // +0x5EAC
    u8 _pad5EB0[0x80];
    void* m_pHint5F30;          // +0x5F30
    s32 m_nField5F38;           // +0x5F38
    s32 m_nField5F3C;           // +0x5F3C
    s32 m_nField5F40;           // +0x5F40
    u8 _pad5F44[0x08];
    s32 m_nField5F4C;           // +0x5F4C
    s32 m_nField5F50;           // +0x5F50
    u8 _pad5F54[0x88];
    f32 m_flField5FDC;          // +0x5FDC
    u8 _pad5FE0[0x413];
    u8 m_bField63F3;            // +0x63F3
    u8 _pad63F4[0x02];
    u8 m_bField63F6;            // +0x63F6
    u8 _pad63F7[0x06];
    u8 m_bField63FD;            // +0x63FD
    u8 _pad63FE[0x32];
    s32 m_nBehaviorSel6430;     // +0x6430
    u8 _pad6434[0x30];
    f32 m_flField6464;          // +0x6464
    f32 m_flField6468;          // +0x6468
    u8 _pad646C[0x3C];
    u32 m_nFlags64A8;           // +0x64A8
    u8 m_bField64AC;            // +0x64AC
    u8 _pad64AD[0xB3];
    char m_szName6560[0x20];    // +0x6560
    u8 _pad6580[0x48];
    f32 m_flField65C8;          // +0x65C8
    u8 _pad65CC[0x24];
    void* m_pField65F0;         // +0x65F0
    u8 _pad65F8[0x58];
    Vector m_vFlyerPos6650;     // +0x6650
    u8 _pad665C[0x18];
    Vector m_vFlyerVel6674;     // +0x6674
    f32 m_flFlyerYaw6680;       // +0x6680
    u8 _pad6684[0x20];
    u8 m_Field66A4[0x10];       // +0x66A4
};
static_assert(__builtin_offsetof(AI_BaseActor2, m_pPrevSched) == 0x5978, "m_pPrevSched");
static_assert(__builtin_offsetof(AI_BaseActor2, m_nCondBits) == 0x5A34, "m_nCondBits");
static_assert(__builtin_offsetof(AI_BaseActor2, m_iSettingsIdx) == 0x5B40, "m_iSettingsIdx");
static_assert(__builtin_offsetof(AI_BaseActor2, m_pNavigator) == 0x5C28, "m_pNavigator");
static_assert(__builtin_offsetof(AI_BaseActor2, m_pHint5F30) == 0x5F30, "m_pHint5F30");
static_assert(__builtin_offsetof(AI_BaseActor2, m_flField5FDC) == 0x5FDC, "m_flField5FDC");
static_assert(__builtin_offsetof(AI_BaseActor2, m_flFlyerYaw6680) == 0x6680, "m_flFlyerYaw6680");

struct AI_FollowBehavior2
{
    void** m_vtable;            // +0x00
    AI_BaseActor2* m_pOuter;    // +0x08
    u8 _pad10[0x39];
    u8 m_bEnabled49;            // +0x49
    u8 _pad4A[0x06];
    s32 m_nField50;             // +0x50
    u32 _pad54;
    Vector m_vTarget58;         // +0x58
    u8 _pad64[0x0C];
    f32 m_flField70;            // +0x70
    u8 _pad74[0x2C];
    f32 m_flAssaultA0;          // +0xA0
    u8 _padA4[0x08];
    s32 m_nAssaultAC;           // +0xAC
    u8 _padB0;
    u8 m_bAssaultB1;            // +0xB1
    u8 _padB2;
    u8 m_bAssaultB3;            // +0xB3
    u8 _padB4[0x64];
    void* m_pFollowObj118;      // +0x118
    u8 _pad120[0x0C];
    f32 m_flFollowDist12C;      // +0x12C
    f32 m_flFollowDist130;      // +0x130
    f32 m_flFollowDist134;      // +0x134
};

struct AI_NodeFilter2
{
    void** m_vtable;            // +0x00
    AI_BaseActor2* m_pOuter;    // +0x08
    u8 _pad10[0x0C];
    u32 m_nMask1C;              // +0x1C
};

struct AI_Node2
{
    s32 m_nNodeID;              // +0x00
    u8 _pad04[0x24];
    s32 m_nNodeType28;          // +0x28
    u8 _pad2C[0x04];
    s32 m_nZone30[5];           // +0x30..+0x40
    u8 _pad44[0x1C];
    struct AI_Link2** m_ppLinks60; // +0x60
    u8 _pad68[0x10];
    s32 m_nNumLinks78;          // +0x78
};

struct AI_Link2
{
    s16 m_iSrcID;               // +0x00
    s16 m_iDestID;              // +0x02
};

struct AI_Net2
{
    u8 _pad00[0x1068];
    s32 m_nNumNodes;            // +0x1068
    u32 _pad106C;
    AI_Node2** m_ppNodes;       // +0x1070
};

struct AI_ConCommandArgs2
{
    u32 m_nField00;
    s32 m_nArgc;                // +0x04
    u8 _pad08[0x410];
    const char* m_ppArgv[4];    // +0x418
};

struct AI_AnimEvent2
{
    u16 m_wType;                // +0x00
    u16 m_wEvent;               // +0x02
    u32 _pad04;
    const char* m_pszOptions;   // +0x08
    u8 _pad10[0x08];
    u32 m_nFlags18;             // +0x18
};

struct AI_BitVec2
{
    u16 m_nNumBits;             // +0x00
    u16 m_nNumInts;             // +0x02
    u32 _pad04;
    u32* m_pInts;               // +0x08
};

struct AI_BitRow2
{
    u64 m_nMeta00;
    u32* m_pBits08;             // +0x08
    u64 m_nMeta10;
};
static_assert(sizeof(AI_BitRow2) == 0x18, "AI_BitRow2 size");

struct AI_UtlMem2
{
    void* m_pMemory;            // +0x00
    s64 m_nAllocCount;          // +0x08
    s64 m_nGrowSize;            // +0x10
    s32 m_nSize;                // +0x18
};

struct AI_HullData2
{
    u8 _pad00[0x2C];
    f32 m_flParam2C;            // +0x2C
    f32 m_flParam30;            // +0x30
    f32 m_flParam34;            // +0x34
    u8 _pad38[0x08];
};
static_assert(sizeof(AI_HullData2) == 0x40, "AI_HullData2 size");

struct AI_ScriptVariant2
{
    void* m_pVal;               // +0x00
    u32 _pad08;
    u32 m_nType0C;              // +0x0C
};

struct AI_MemAlloc2
{
    void** m_vtable;
};

struct AI_ConVar2
{
    u8 _pad00[0x6C];
    s32 m_nIntVal;              // +0x6C
};

struct AI_FollowOut2
{
    u8 _pad00[0x18];
    f32 m_flX;                  // +0x18
    f32 m_flY;                  // +0x1C
    f32 m_flZ;                  // +0x20
    f32 m_flDist;               // +0x24
};

struct AI_RngObj2
{
    void** m_vtable;
};

struct AI_SmallList2
{
    u16 m_Items[0x24];          // +0x00
    s64 m_nCount;               // +0x48
};

struct AI_NodeListElem2
{
    u32 m_Data[3];              // +0x00..+0x0B
    void* m_pPtr0C;             // +0x0C (unaligned)
};

struct AI_NodeVec2
{
    u8* m_pBase;                // +0x00
    u32 m_nCount;               // +0x08
};

struct AI_ClearSlot2
{
    u8 _pad00[0x24];
    s32 m_nState24;             // +0x24
};

// ---------------------------------------------------------------------------
// Externs
// ---------------------------------------------------------------------------

extern "C" {
extern AI_GlobalVars2* g_pAIGlobals2;
extern AI_EntityEntry2 g_AIEntList2[];
extern AI_SettingsEntry2* g_pAISettings2;
extern AI_ScheduleInfo2 g_AISchedTable2[];
extern const char* g_pszAISchedNames2[];
extern AI_Net2* g_pAINet2;
extern u32 g_AIBitMasks2[];
extern AI_BitRow2* g_pAIBitTableA2;
extern AI_BitRow2* g_pAIBitTableB2;
extern IAI_MemAlloc2* g_pAIMemAlloc2;
extern AI_ConVar2* g_pAIFollowConVar2;
extern AI_HullData2 g_AIHullTable2[];
extern void* g_pAISchedLookup2;
extern void* g_pAIScriptVM2;
extern void* g_pAIScriptCb2;
extern void* g_pAINavVtable2;
extern IAI_Rng2* g_pAIRng2_unused;
extern u8 g_AIRngObj2[];
extern f32 g_flAINavBias2;
extern s32 g_nAINavParamA2;
extern s32 g_nAINavParamB2;
extern Vector g_vInvalidPos2;
extern AI_UtlMem2 g_AIMemStatic0;
extern AI_UtlMem2 g_AIMemStatic1;
extern AI_UtlMem2 g_AIMemStatic2;
extern AI_UtlMem2 g_AIMemStatic3;
extern AI_UtlMem2 g_AIMemStatic4;
extern AI_UtlMem2 g_AIMemStatic5;
extern AI_UtlMem2 g_AIMemStatic6;

void AI_Helper_f40c50(void* a, void* b, s64 c, u8 d);
void AI_Helper_e902d0(AI_BaseActor2* self);
u8* AI_Helper_f37aa0(void* self);
void AI_Helper_d2a440(void* pField);
void AI_Helper_e868f0(AI_BaseActor2* self);
bool AI_Helper_ce4cd0(AI_BaseActor2* self);
void AI_Helper_eb88f0(AI_BaseActor2* self);
void AI_Helper_f29860(AI_Node2* pNode, void* pOut, void* a3);
void AI_Helper_cbcbb0(void* pObj);
void* AI_Helper_b54880(AI_BaseActor2* self);
void AI_Helper_f1b300(void* self);
void AI_OperatorDelete2(void* pMem, size_t nSize);
void AI_Helper_e830f0(AI_BaseActor2* self);
f64 AI_Atof2(const char* s);
s32 AI_Atoi2(const char* s);
void AI_Helper_ec7720(AI_BaseActor2* self, AI_ScheduleInfo2* pSched);
void AI_Helper_edb3f0(AI_BaseActor2* self, void* a2, s32 a3);
void AI_Helper_eeb2c0(AI_FollowBehavior2* self, void** ppObj);
void AI_Helper_d00790(AI_BaseActor2* ent);
void AI_Helper_ebbfd0(AI_BaseActor2* self, AI_BaseActor2* ent, const Vector* pPos);
bool AI_Helper_ed66e0(AI_BaseActor2* self);
void AI_Helper_efd7e0(void* pHint, f32 flDelay);
void AI_Helper_ec8bc0(AI_BaseActor2* self, void* pHint);
s32 AI_Stricmp2(const char* a, const char* b);
void AI_Helper_ef49f0(AI_BaseActor2* self, bool bLeft);
void AI_Helper_e9ccc0(AI_BaseActor2* self, AI_AnimEvent2* pEvt);
s32 AI_Helper_ca0660(const char* pszName);
void AI_ReportError2_0(const char* pszMsg);
void AI_ReportError2_1(const char* pszFmt, const char* pszArg);
bool AI_Helper_d10580(AI_BaseActor2* self, AI_FollowBehavior2** ppOut);
bool AI_Helper_f36d80(AI_BaseActor2* self, AI_FollowBehavior2** ppOut);
const char* AI_Helper_b61e30(AI_BaseActor2* self);
void AI_Strncpy2(char* dst, const char* src, size_t n);
void AI_Helper_f37800(AI_NodeVec2* self, s32 nVal);
bool AI_Helper_b5df30(AI_BaseActor2* self, AI_BaseActor2* pOther);
f32 AI_GetMaxRange2(AI_BaseActor2* self);
void AI_Helper_d02300(AI_BaseActor2* self, const Vector* pAng);
void* AI_Helper_cd9740(AI_BaseActor2* self, void* pField, u8 nMode, const char* pszName, u8 a5, u8 a6, u8 a7, s32 a8);
void AI_Helper_e93830(AI_BaseActor2* self, void* pRes);
void AI_Helper_cc7490(AI_BaseActor2* self, void* a2, void* a3, void* a4, u8 a5, u8 a6, u8 a7, u8 a8);
void AI_Helper_bcf0e0(AI_BaseActor2* self, s32 a2);
f32 AI_Floorf2(f32 x);
void* AI_Helper_ca3550(void* self, void* pKey);
void* AI_Helper_ca35c0(void* pPool, void* pKey);
void AI_Helper_ca3f70(void* pObj, void* pVal);
bool AI_Helper_e9a340(AI_BaseActor2* self, AI_BaseActor2* pOther);
s32 AI_Helper_c95e10(void* pTable, const char* pszName);
f32 AI_Helper_f055f0(s32 nNavType, const Vector* pOrigin, const Vector* pGoal, Vector* pOut);
void AI_Helper_f0e7a0(AI_Navigator2* self, const Vector* pPos, f32 fl1, f32 fl2);
s32 AI_Helper_b4c6f0(AI_BaseActor2* self, s32 nAct, void* pField, s32 nParam);
IAI_MemAlloc2* AI_CreateGlobalMemAlloc2();
void AI_FreeSized2(void* pMem, size_t nSize);
s32 AI_Helper_e96610(AI_BaseActor2* self, s32 nAct, s32 nFlag);
s32 AI_Helper_b48740(AI_BaseActor2* self, const char* pszSeq);
bool AI_Helper_cb5d20(AI_BaseActor2* self, void* pArg);
void* AI_GetScriptInstance2(AI_BaseActor2* self);
void AI_CallScript2(void* pVM, void* pCb, AI_ScriptVariant2* pArgs, s32 nArgs, void* a5, void* a6);
void AI_Helper_ef5cf0(void* a1, AI_BaseActor2* self);
s32 AI_Helper_be20a0(AI_BaseActor2* pEnt);
void AI_Helper_e96f40(AI_BaseActor2* self, s32 nAct);
void AI_Helper_efd7e0_1(void* pHint);
extern u8 g_AIObjPool2[];
}

static FORCEINLINE void AI_NetStateChanged2(AI_BaseActor2* pEnt)
{
    u16 nEdict = *reinterpret_cast<u16*>(reinterpret_cast<u8*>(pEnt) + 0x58);
    if (static_cast<s16>(nEdict) != -1)
    {
        s64 nIdx = static_cast<s16>(nEdict);
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_pAIGlobals2->m_pServerState78 + nIdx * 2 + 0x40), 0x200);
    }
}

static FORCEINLINE void* AI_LookupHandle2(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        u32 idx = h & 0xFFFFu;
        if (g_AIEntList2[idx].m_nSerial == static_cast<s32>(h >> 16))
            return g_AIEntList2[idx].m_pEntity;
    }
    return nullptr;
}

// ---------------------------------------------------------------------------
// Functions
// ---------------------------------------------------------------------------

// @decomp va=0x140ed96f0 symbol=CAI_CheckCondBit10_1B status=cleaned name=CAI_CheckCondBit10_1B subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_CheckCondBit10_1B(const AI_BaseActor2* self)
{
    bool b = (self->m_nCondBits[1] >> 10) & 1;
    return b ? 0x1B : 0;
}

// @decomp va=0x140ed9750 symbol=CAI_CheckCondBit13_28 status=cleaned name=CAI_CheckCondBit13_28 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 CAI_CheckCondBit13_28(const AI_BaseActor2* self)
{
    bool b = (self->m_nCondBits[1] >> 13) & 1;
    return b ? 0x28 : 0;
}

// @decomp va=0x140e98fc0 symbol=CAI_IsTimer5D14Elapsed status=cleaned name=CAI_IsTimer5D14Elapsed subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_IsTimer5D14Elapsed(const AI_BaseActor2* self)
{
    return g_pAIGlobals2->m_flCurTime >= self->m_flField5D14;
}

// @decomp va=0x140f150d0 symbol=CAI_Navigator_CanUsePath status=cleaned name=CAI_Navigator::vfunc_7 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_Navigator_CanUsePath(const AI_Navigator2* self, bool bEnable)
{
    return bEnable && self->m_pPath40->m_nField5C > 2 && !self->m_pOuter->m_bFieldDC0;
}

// @decomp va=0x140f05930 symbol=CAI_CmdSetNavBias status=cleaned name=CAI_CmdSetNavBias subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_CmdSetNavBias(const AI_ConCommandArgs2* args)
{
    if (args->m_nArgc > 1)
    {
        f32 v = static_cast<f32>(AI_Atof2(args->m_ppArgv[0]));
        if (v >= 0.0f && v < 1.0f)
            g_flAINavBias2 = v;
    }
}

// @decomp va=0x140f35b40 symbol=CAI_BitVec_IsAllSet status=cleaned name=CAI_BitVec_IsAllSet subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BitVec_IsAllSet(AI_BitVec2* self)
{
    self->m_pInts[self->m_nNumInts - 1] |= ~g_AIBitMasks2[self->m_nNumBits & 31];
    for (s32 i = self->m_nNumInts - 1; i >= 0; --i)
    {
        if (self->m_pInts[i] != 0xFFFFFFFFu)
            return false;
    }
    return true;
}

#define DEFINE_AI_COMPONENT_DTOR(SYM, SZ) \
extern "C" DECOMP_NOINLINE void* SYM(void** self, u32 nFlags) \
{ \
    *self = &g_pAINavVtable2; \
    if (nFlags & 1) \
    { \
        if (!(nFlags & 4)) \
        { \
            IAI_MemAlloc2* pAlloc = g_pAIMemAlloc2; \
            if (!pAlloc) \
            { \
                pAlloc = AI_CreateGlobalMemAlloc2(); \
                g_pAIMemAlloc2 = pAlloc; \
            } \
            pAlloc->vt->Free(pAlloc, self); \
            return self; \
        } \
        AI_FreeSized2(self, SZ); \
    } \
    return self; \
}

