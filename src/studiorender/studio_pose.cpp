// Studio Render & Client Entity Animation / Pose / Collision Routines
// Source Engine studiorender & client animating entity layer

#include "tier0/platform.h"
#include <intrin.h>

struct AnimVec3
{
    f32 x;
    f32 y;
    f32 z;
};

struct AnimMatrix3x4
{
    f32 m[3][4];
};

struct AnimEntSlot32
{
    void* m_pEntity;              // +0x00
    s32 m_nSerial;                // +0x08
    u32 m_nPad0C;
    u8 m_Pad10[0x10];
};
static_assert(sizeof(AnimEntSlot32) == 0x20, "AnimEntSlot32 size");

struct AnimGlobalVars
{
    u8 m_Pad00[0x10];
    s32 m_nCurTimeBits10;         // +0x10
};

struct AnimStudioHdr
{
    u8 m_Pad00[0xC0];
    u32 m_nSeqCountC0;            // +0xC0
    s32 m_nSeqOffsetC4;           // +0xC4
    u8 m_PadC8[0x24];
    s32 m_nBodyGroupCountEC;      // +0xEC
    s32 m_nBodyGroupOffsetF0;     // +0xF0
};

struct AnimBodyPart16
{
    s32 m_nNameOffset00;          // +0x00
    s32 m_nNumModels04;           // +0x04
    s32 m_nBase08;                // +0x08
    s32 m_nModelOffset0C;         // +0x0C
};
static_assert(sizeof(AnimBodyPart16) == 0x10, "AnimBodyPart16 size");

struct AnimSeqGroup24
{
    u64 m_nPad00;
    void* m_pSeqDesc08;           // +0x08
    u64 m_nPad10;
};
static_assert(sizeof(AnimSeqGroup24) == 0x18, "AnimSeqGroup24 size");

struct AnimVirtModel
{
    u64 m_nPad00;
    AnimSeqGroup24* m_pSeqGroups08; // +0x08
};

struct AnimCStudioHdr
{
    u64 m_nPad00;
    AnimStudioHdr* m_pStudioHdr08;// +0x08
    AnimVirtModel* m_pVirtModel10;// +0x10
};

struct AnimWeaponInv
{
    u8 m_Pad00[0x08];
    u32 m_hNormalWeapons08[9];    // +0x08
    u32 m_hOffhand2C[6];          // +0x2C
    u32 m_hActiveWeapons44[3];    // +0x44
};

struct IAnimRenderable
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0;
    virtual void* GetModel() = 0; // +0x58 (slot 11)
};

struct IAnimPoseTarget
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual const AnimVec3* GetAbsOrigin() = 0;   // +0x40 (slot 8)
    virtual const AnimVec3* GetAbsAngles() = 0;   // +0x48 (slot 9)
};

struct IAnimEntityVTable
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual const AnimVec3* GetAbsOrigin() = 0;   // +0x40 (slot 8)
    virtual const AnimVec3* GetAbsAngles() = 0;   // +0x48 (slot 9)
    virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void V0E() = 0; virtual void V0F() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual void V12() = 0; virtual void V13() = 0; virtual void V14() = 0; virtual void V15() = 0;
    virtual void V16() = 0; virtual void V17() = 0; virtual void V18() = 0; virtual void V19() = 0;
    virtual void V1A() = 0; virtual void V1B() = 0; virtual void V1C() = 0; virtual void V1D() = 0;
    virtual void V1E() = 0; virtual void V1F() = 0; virtual void V20() = 0; virtual void V21() = 0;
    virtual void V22() = 0; virtual void V23() = 0; virtual void V24() = 0; virtual void V25() = 0;
    virtual void V26() = 0; virtual void V27() = 0; virtual void V28() = 0; virtual void V29() = 0;
    virtual void V2A() = 0; virtual void V2B() = 0; virtual void V2C() = 0; virtual void V2D() = 0;
    virtual void V2E() = 0; virtual void V2F() = 0; virtual void V30() = 0; virtual void V31() = 0;
    virtual void V32() = 0; virtual void V33() = 0; virtual void V34() = 0; virtual void V35() = 0;
    virtual void V36() = 0; virtual void V37() = 0; virtual void V38() = 0; virtual void V39() = 0;
    virtual void V3A() = 0; virtual void V3B() = 0; virtual void V3C() = 0; virtual void V3D() = 0;
    virtual void V3E() = 0; virtual void V3F() = 0; virtual void V40() = 0; virtual void V41() = 0;
    virtual void V42() = 0; virtual void V43() = 0;
    virtual bool IsParentFlagSet() = 0;           // +0x220 (slot 68)
    virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0; virtual void V48() = 0;
    virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0; virtual void V4C() = 0;
    virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0; virtual void V50() = 0;
    virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0; virtual void V54() = 0;
    virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0; virtual void V58() = 0;
    virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0; virtual void V5C() = 0;
    virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0; virtual void V60() = 0;
    virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0; virtual void V64() = 0;
    virtual void OnStateChanged() = 0;            // +0x328 (slot 101)
    virtual void V66() = 0; virtual void V67() = 0; virtual void V68() = 0; virtual void V69() = 0;
    virtual void V6A() = 0; virtual void V6B() = 0; virtual void V6C() = 0; virtual void V6D() = 0;
    virtual void V6E() = 0; virtual void V6F() = 0; virtual void V70() = 0; virtual void V71() = 0;
    virtual void V72() = 0; virtual void V73() = 0; virtual void V74() = 0; virtual void V75() = 0;
    virtual void V76() = 0; virtual void V77() = 0;
    virtual bool IsClientCreated() = 0;           // +0x3C0 (slot 120)
    virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0; virtual void V7C() = 0;
    virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0; virtual void V80() = 0;
    virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0; virtual void V84() = 0;
    virtual void V85() = 0;
    virtual void DrawStudioModel(void* a, void* b, void* c, void* d, u16 e, s32 f, s32 g, s32 h, void* i, void* j) = 0; // +0x430 (slot 134)
    virtual void V87() = 0; virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0;
    virtual void V8B() = 0; virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0;
    virtual void V8F() = 0; virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0;
    virtual void V93() = 0; virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0;
    virtual void V97() = 0;
    virtual void OnViewModelTouch() = 0;          // +0x4C0 (slot 152)
    virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0; virtual void V9C() = 0;
    virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0; virtual void VA0() = 0;
    virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0; virtual void VA4() = 0;
    virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0; virtual void VA8() = 0;
    virtual void VA9() = 0; virtual void VAA() = 0; virtual void VAB() = 0; virtual void VAC() = 0;
    virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0; virtual void VB0() = 0;
    virtual void VB1() = 0; virtual void VB2() = 0; virtual void VB3() = 0; virtual void VB4() = 0;
    virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0; virtual void VB8() = 0;
    virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0; virtual void VBC() = 0;
    virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0; virtual void VC0() = 0;
    virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0; virtual void VC4() = 0;
    virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0; virtual void VC8() = 0;
    virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0; virtual void VCC() = 0;
    virtual void VCD() = 0; virtual void VCE() = 0; virtual void VCF() = 0; virtual void VD0() = 0;
    virtual void VD1() = 0; virtual void VD2() = 0; virtual void VD3() = 0; virtual void VD4() = 0;
    virtual void VD5() = 0; virtual void VD6() = 0; virtual void VD7() = 0; virtual void VD8() = 0;
    virtual void VD9() = 0; virtual void VDA() = 0; virtual void VDB() = 0; virtual void VDC() = 0;
    virtual void VDD() = 0; virtual void VDE() = 0; virtual void VDF() = 0; virtual void VE0() = 0;
    virtual void VE1() = 0; virtual void VE2() = 0; virtual void VE3() = 0; virtual void VE4() = 0;
    virtual void VE5() = 0; virtual void VE6() = 0; virtual void VE7() = 0; virtual void VE8() = 0;
    virtual void VE9() = 0; virtual void VEA() = 0; virtual void VEB() = 0; virtual void VEC() = 0;
    virtual void VED() = 0; virtual void VEE() = 0; virtual void VEF() = 0; virtual void VF0() = 0;
    virtual void VF1() = 0; virtual void VF2() = 0; virtual void VF3() = 0; virtual void VF4() = 0;
    virtual void VF5() = 0; virtual void VF6() = 0; virtual void VF7() = 0; virtual void VF8() = 0;
    virtual void VF9() = 0; virtual void VFA() = 0; virtual void VFB() = 0; virtual void VFC() = 0;
    virtual void VFD() = 0; virtual void VFE() = 0; virtual void VFF() = 0; virtual void V100() = 0;
    virtual void V101() = 0; virtual void V102() = 0; virtual void V103() = 0; virtual void V104() = 0;
    virtual void V105() = 0; virtual void V106() = 0; virtual void V107() = 0; virtual void V108() = 0;
    virtual AnimWeaponInv* GetWeaponInventoryA() = 0; // +0x848 (slot 265)
    virtual AnimWeaponInv* GetWeaponInventoryB() = 0; // +0x850 (slot 266)
};

struct AnimCollisionProp
{
    u64 m_pVTable00;              // +0x00
    void* m_pOuter08;             // +0x08
    u8 m_Pad10[0x18];
    u32 m_nSolidFlags28;          // +0x28
    u8 m_nSolidType2C;            // +0x2C
    u8 m_Pad2D[0x11];
    u16 m_wPartitionHandle3E;     // +0x3E
};

struct AnimScriptRefObj
{
    u8 m_Data00[0x10];
    s32 m_nRefCount10;            // +0x10
};

struct AnimBaseEntity
{
    void* m_pVTable00;            // +0x00
    u32 m_hRef08;                 // +0x08
    u32 m_nPad0C;
    void* m_pRenderVt10;          // +0x10
    void* m_pVt18;                // +0x18
    void* m_pVt20;                // +0x20
    void* m_pVt28;                // +0x28
    u8 m_Pad30[0x28];
    u32 m_nEntFlags58;            // +0x58
    u8 m_Pad5C[0x24];
    AnimScriptRefObj* m_pScriptObj80; // +0x80
    u8 m_Pad88[0x10];
    u32 m_nFlags98;               // +0x98
    u8 m_Pad9C[0x7C];
    u32 m_hMoveParent118;         // +0x118
    u8 m_Pad11C[0x24];
    AnimVec3 m_vecAbsOrigin140;   // +0x140
    AnimVec3 m_vecAbsAngles14C;   // +0x14C
    u8 m_Pad158[0x60];
    AnimVec3 m_HighlightColors1B8[16]; // +0x1B8
    u32 m_nHighlightParams278[8]; // +0x278
    u8 m_Pad298[0x38];
    u64 m_nHighlightCache2D0;     // +0x2D0
    u64 m_nHighlightCache2D8;     // +0x2D8
    u64 m_nHighlightCache2E0;     // +0x2E0
    u32 m_nPad2E8;
    s32 m_nHighlightTime2EC;      // +0x2EC
    u8 m_Pad2F0[0x20];
    s32 m_nHighlightCtx310;       // +0x310
    u32 m_nHighlightTeamMask314;  // +0x314
    u32 m_nPad318;
    u32 m_nHighlightFlag31C;      // +0x31C
    u32 m_nPad320;
    u8 m_HighlightList324[0x1C];  // +0x324
    u8 m_HighlightCritSec340[0x40]; // +0x340
    u8 m_bHighlightDirty380;      // +0x380
    u8 m_Pad381[0x0B];
    u8 m_bSoundCtrlActive38C;     // +0x38C
    u8 m_Pad38D[0x03];
    f32 m_flSoundCtrlVal390;      // +0x390
    u32 m_nGrenadeFlags394;       // +0x394
    u8 m_Pad398[0x24];
    AnimVec3 m_vecPrevAngles3BC;  // +0x3BC
    u8 m_Pad3C8[0x14];
    u32 m_hOwner3DC;              // +0x3DC
    u8 m_Pad3E0[0x0C];
    u32 m_nDormantFlags3EC;       // +0x3EC
    u8 m_Pad3F0[0x62];
    u8 m_nMoveType452;            // +0x452
    u8 m_nMoveCollide453;         // +0x453
    u32 m_nPad454;
    AnimCollisionProp m_ColProp458; // +0x458
    u8 m_Pad498[0x40];
    s32 m_nTeamNum4D8;            // +0x4D8
    u8 m_Pad4DC[0x2A];
    u8 m_bHasPrevAngles506;       // +0x506
    u8 m_Pad507[0x19];
    u8 m_bClientOnly520;          // +0x520
    u8 m_Pad521[0x18F];
    void* m_pUsePromptA6B0;       // +0x6B0
    void* m_pUsePromptB6B8;       // +0x6B8
    u8 m_Pad6C0[0x82];
    u16 m_wAttachHandle742;       // +0x742
    u8 m_Pad744[0x10];
    u8 m_nTakeDamage754;          // +0x754
    u8 m_Pad755[0x03];
    u32 m_nInvulnCount758;        // +0x758
    u8 m_Pad75C[0x50];
    s32 m_nLastTouchTime7AC;      // +0x7AC
    u8 m_Pad7B0[0xC0];
    AnimMatrix3x4 m_matRgfl870;   // +0x870
    u8 m_Pad8A0[0x46];
    u16 m_wAnimListSlot8E6;       // +0x8E6
    u8 m_Pad8E8[0x120];
    u8 m_nFriendlyColorR_A08;     // +0xA08
    u8 m_nFriendlyColorG_A09;     // +0xA09
    u8 m_nFriendlyColorB_A0A;     // +0xA0A
    u8 m_PadA0B[0x95];
    const char* m_pszParticleNameAA0; // +0xAA0
    u8 m_PadAA8[0x78];
    s32 m_nParentedFlagB20;       // +0xB20
    u8 m_PadB24[0x32C];
    s32 m_nBodyE50;               // +0xE50
    u8 m_PadE54[0xE0];
    u8 m_PoseParamsF34[0x10];     // +0xF34
    u8 m_PadF44[0x19C];
    AnimCStudioHdr* m_pStudioHdr10E0; // +0x10E0
    u8 m_Pad10E8[0x60];
    s32 m_nActiveOverlays1148;    // +0x1148
    u8 m_Pad114C[0x15C];
    void* m_pAnimLayers12A8[8];   // +0x12A8
    s32 m_nAnimLayerCount12E8;    // +0x12E8
    u8 m_Pad12EC[0x98];
    u8 m_bDoorLocked1384;         // +0x1384
    u8 m_Pad1385[0x03];
    u32 m_hDoorPartner1388;       // +0x1388
    u8 m_Pad138C[0xA8];
    s32 m_nViewIndex1434;         // +0x1434
    u8 m_Pad1438[0x280];
    u8* m_pViewState16B8;         // +0x16B8
    u8 m_Pad16C0[0x1C];
    u32 m_hOffhandWeapons16DC[6]; // +0x16DC
    u8 m_Pad16F4[0x0C];
    u8 m_nSwitchSlot1700[2];      // +0x1700
    u8 m_Pad1702[0x14];
    u8 m_nOffhandMap1716[8];      // +0x1716
    u8 m_Pad171E[0x46];
    s32 m_nContextAction1764;     // +0x1764
    u8 m_Pad1768[0x20];
    u32 m_hViewModel1788;         // +0x1788
    u8 m_Pad178C[0x107A];
    u16 m_wObserverMode2806;      // +0x2806
};
static_assert(__builtin_offsetof(AnimBaseEntity, m_ColProp458) == 0x458, "m_ColProp458");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nTeamNum4D8) == 0x4D8, "m_nTeamNum4D8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_wAnimListSlot8E6) == 0x8E6, "m_wAnimListSlot8E6");
static_assert(__builtin_offsetof(AnimBaseEntity, m_pStudioHdr10E0) == 0x10E0, "m_pStudioHdr10E0");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nAnimLayerCount12E8) == 0x12E8, "m_nAnimLayerCount12E8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_hDoorPartner1388) == 0x1388, "m_hDoorPartner1388");
static_assert(__builtin_offsetof(AnimBaseEntity, m_hViewModel1788) == 0x1788, "m_hViewModel1788");
static_assert(__builtin_offsetof(AnimBaseEntity, m_wObserverMode2806) == 0x2806, "m_wObserverMode2806");

struct AnimDrawParams
{
    u8 m_Pad00[0x10];
    u8 m_Block10[0x10];           // +0x10
    u8 m_Block20[0x28];           // +0x20
    u8 m_bFlag48;                 // +0x48
    u8 m_Pad49[0x17];
    void* m_pModel60;             // +0x60
    u32 m_nPad68;
    s32 m_nSkin6C;                // +0x6C
};

struct AnimPartSlot64
{
    u64 m_nData[6];               // +0x00..0x2F
    u32 m_nField30;               // +0x30
    u32 m_nFlags34;               // +0x34
    void* m_pOwner38;             // +0x38
};
static_assert(sizeof(AnimPartSlot64) == 0x40, "AnimPartSlot64 size");

struct AnimParticleEntry40
{
    u32 m_nHandle00;              // +0x00
    u8 m_Pad04[0x1C];
    u8* m_pTarget20;              // +0x20
    u8 m_Pad28[0x18];
};
static_assert(sizeof(AnimParticleEntry40) == 0x40, "AnimParticleEntry40 size");

struct AnimWeaponStateObj
{
    u8 m_Pad0000[0x27E0];
    s32 m_nWeaponState27E0;       // +0x27E0
};

struct AnimTeamTable
{
    u8 m_Pad00[0x40];
    u32 m_nTeamFlags40[128];      // +0x40
};

struct AnimAttachPool
{
    u8 m_Pad000000[0x1C0040];
    void* m_pSlots1C0040[65536];  // +0x1C0040
};

extern "C"
{
    __declspec(dllimport) void __stdcall Anim_EnterCritSec(void* pCs);
    __declspec(dllimport) void __stdcall Anim_LeaveCritSec(void* pCs);

    extern AnimEntSlot32 g_ClientEntList[65536];
    extern AnimGlobalVars* g_pClientGlobals;
    extern AnimTeamTable* g_pAnimTeamTable;
    extern AnimAttachPool g_AnimAttachPool;
    extern volatile long g_nAnimAttachGen;
    extern u8 g_PartitionPool[0x38];
    extern s32 g_nPartitionCap;
    extern AnimPartSlot64* g_pPartitionSlots;
    extern u8 g_PartitionCritSec[0x28];
    extern u8 g_DoorStringPool[8];
    extern void* g_AnimVt0[1];
    extern void* g_AnimVt1[1];
    extern void* g_AnimVt2[1];
    extern void* g_AnimVt3[1];
    extern void* g_AnimVt4[1];
    extern u8 g_BeamTypeDesc[8];
    extern u8 g_BaseEntTypeDesc[8];
    extern u8 g_ParticleEntTypeDesc[8];
    extern const char g_szAnimEmptyStr[1];
    extern AnimVec3 g_vecAnimZero;
    extern const char* g_pszContextActionNames[16];
    extern void* g_pAnimScriptVM;
    extern AnimParticleEntry40 g_AnimParticleTable[0x4B0];

    extern s32 Anim_PartitionAllocSlot(void* pPool);
    extern void Anim_PartitionGrow(void* pPool, s32 nNewCap, u8 bOne);
    extern void Anim_ComputePose(AnimCStudioHdr* pHdr, void* pSeqDesc, s32 nSeq, void* pPoseParams);
    extern void Anim_BaseEntCtor(AnimBaseEntity* pThis);
    extern void Anim_ReleaseAttachHandle(void* pUnused, u16 wHandle);
    extern s32 Anim_Stricmp(const char* a, const char* b);
    extern void Anim_ParseColor(s32* pOut4, const char* pszVal);
    extern bool Anim_BaseKeyValue(AnimBaseEntity* pThis, const char* pszKey, const char* pszVal);
    extern void Anim_ClearHighlightList(void* pList);
    extern void Anim_ScriptError(const char* pszFmt, ...);
    extern void Anim_UpdateAbsOrigin(AnimBaseEntity* pThis);
    extern bool Anim_PropDoor_IsOpen(AnimBaseEntity* pThis);
    extern void* Anim_InternString(void* pPool, const char* pszStr);
    extern void Anim_FreeMem(void* pMem, u64 nSize);
    extern void* Anim_DynamicCast(void* pSrc, s32 nOff, void* pSrcType, void* pDstType, s32 bRef);
    extern void Anim_BaseEnt_OnCollide(void* pThis, void* a, void* b);
    extern bool Anim_ColProp_IsOriented(AnimCollisionProp* pThis);
    extern void Anim_UpdateRgfl(AnimBaseEntity* pThis);
    extern AnimBaseEntity* Anim_GetMoveParent(AnimBaseEntity* pThis);
    extern void Anim_LockStudioHdr(AnimBaseEntity* pThis);
    extern void Anim_MarkBodyDirty(AnimBaseEntity* pThis);
    extern void Anim_ColProp_MarkDirty(AnimCollisionProp* pThis);
    extern void Anim_BaseGrenade_PreThink(AnimBaseEntity* pThis);
    extern void* Anim_GetGrenadeOwner(AnimBaseEntity* pThis);
    extern void Anim_NotifyGrenadeOwner(void* pOwner, AnimBaseEntity* pGrenade);
    extern void Anim_SQCallNotify(void* pVM, void* pObjCopy, s32 nCode);
    extern s32 Anim_FindBodygroupByName(AnimCStudioHdr* pHdr, s32 nGroup, const char* pszName);
    extern void Anim_SetParticleControlPoint(u8* pTarget, s32 nIdx, u32* pHandleSlot);
    extern void Anim_ResetWeaponSlotA(AnimBaseEntity* pThis, s32 nSlot);
    extern void Anim_ResetWeaponSlotB(AnimBaseEntity* pThis, s32 nSlot);
    extern AnimBaseEntity* Anim_GetViewOwner(AnimBaseEntity* pThis);
    extern void* Anim_GetObserverTarget(AnimBaseEntity* pOwner);
}

static inline AnimBaseEntity* Anim_ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        AnimEntSlot32* pSlot = &g_ClientEntList[(u16)h];
        if ((u32)pSlot->m_nSerial == (h >> 16))
            return (AnimBaseEntity*)pSlot->m_pEntity;
    }
    return 0;
}

// @decomp va=0x1407c88d0 symbol=CBaseAnimating_LookupSeqAndPose status=cleaned name=CBaseAnimating_LookupSeqAndPose subsys=animation
extern "C" DECOMP_NOINLINE void CBaseAnimating_LookupSeqAndPose(AnimBaseEntity* pThis, AnimCStudioHdr* pHdr, s32 nSeq)
{
    void* pSeqDesc;
    if (!pHdr->m_pVirtModel10)
    {
        AnimStudioHdr* pStudio = pHdr->m_pStudioHdr08;
        s32 nClamped = ((u32)nSeq < pStudio->m_nSeqCountC0) ? nSeq : 0;
        pSeqDesc = (u8*)pStudio + pStudio->m_nSeqOffsetC4 + (s64)nClamped * 0xD0;
    }
    else
    {
        pSeqDesc = pHdr->m_pVirtModel10->m_pSeqGroups08[nSeq].m_pSeqDesc08;
    }
    Anim_ComputePose(pHdr, pSeqDesc, nSeq, pThis->m_PoseParamsF34);
}

// @decomp va=0x1407d0380 symbol=CBaseEntity_GetNormalWeapon status=cleaned name=CBaseEntity_GetNormalWeapon subsys=animation
extern "C" DECOMP_NOINLINE AnimBaseEntity* CBaseEntity_GetNormalWeapon(AnimBaseEntity* pThis, s32 nSlot)
{
    if ((u32)nSlot >= 9u)
    {
        Anim_ScriptError("GetNormalWeapon: invalid inventory slot %d", nSlot);
        return 0;
    }
    AnimWeaponInv* pInv = ((IAnimEntityVTable*)pThis)->GetWeaponInventoryA();
    return Anim_ResolveHandle(pInv->m_hNormalWeapons08[nSlot]);
}

// @decomp va=0x1407cf250 symbol=CBaseEntity_GetActiveWeapon status=cleaned name=CBaseEntity_GetActiveWeapon subsys=animation
extern "C" DECOMP_NOINLINE AnimBaseEntity* CBaseEntity_GetActiveWeapon(AnimBaseEntity* pThis, u32 nSlot)
{
    if (nSlot >= 3u)
    {
        Anim_ScriptError("GetActiveWeapon: invalid active slot specified %d", nSlot);
        return 0;
    }
    AnimWeaponInv* pInv = ((IAnimEntityVTable*)pThis)->GetWeaponInventoryA();
    return Anim_ResolveHandle(pInv->m_hActiveWeapons44[nSlot]);
}

// @decomp va=0x1407ce9b0 symbol=CBaseEntity_IsSwitchingWeapon status=cleaned name=CBaseEntity_IsSwitchingWeapon subsys=animation
extern "C" DECOMP_NOINLINE bool CBaseEntity_IsSwitchingWeapon(AnimBaseEntity* pThis, u32 nSlot)
{
    if (nSlot >= 3u)
    {
        Anim_ScriptError("IsSwitching: Invalid weapon slot specified: %d", nSlot);
        return false;
    }
    return nSlot < 2u && pThis->m_nSwitchSlot1700[nSlot] != 0xFFu;
}

// @decomp va=0x1407d4410 symbol=CBaseEntity_GetEffectiveViewEntity status=cleaned name=CBaseEntity_GetEffectiveViewEntity subsys=animation
extern "C" DECOMP_NOINLINE void* CBaseEntity_GetEffectiveViewEntity(AnimBaseEntity* pThis)
{
    AnimBaseEntity* pOwner = Anim_GetViewOwner(pThis);
    if (pOwner)
    {
        if ((pOwner->m_nViewIndex1434 >= 0 && pOwner->m_pViewState16B8[((s64)pOwner->m_nViewIndex1434 << 8) + 0x581D8] != 0)
            || pOwner->m_wObserverMode2806 != 0)
            return Anim_GetObserverTarget(pOwner);
    }
    return pThis;
}



// ============================================================================
// Wave 4 Batch 2: Zero-callee-saved Studio & Animation helpers
// ============================================================================

#include <math.h>

struct Vector
{
    f32 x, y, z;
};

struct StudioGlobals_A2
{
    u8 m_Pad00[0x10];
    s32 m_nTickCount10;           // +0x10
    u8 m_Pad14[0x14];
    f32 m_flCurTime28;            // +0x28
};

struct StudioConVarFloat_A2
{
    u8 m_Pad00[0x68];
    f32 m_flValue68;              // +0x68
};

struct StudioPoseSlot24_A2
{
    u8* m_pEnt00;                 // +0x00
    s32 m_nParamIdx08;            // +0x08
    u8 m_Pad0C[0x0C];
};
static_assert(sizeof(StudioPoseSlot24_A2) == 0x18, "StudioPoseSlot24_A2");

struct StudioBodyPart16_A2
{
    s32 m_nNameOffset00;          // +0x00
    s32 m_nNumModels04;           // +0x04
    u64 m_nRest08;
};
static_assert(sizeof(StudioBodyPart16_A2) == 0x10, "StudioBodyPart16_A2");

struct StudioHdr_A2
{
    u8 m_Pad00[0xF0];
    s32 m_nBodyPartOffsetF0;      // +0xF0
};

struct StudioHdrWrap_A2
{
    u64 m_nPad00;
    StudioHdr_A2* m_pStudioHdr08; // +0x08
};

struct StudioColProp_A2
{
    u64 m_nVTable00;
    u8* m_pOuter08;               // +0x08
    u8 m_Pad10[0x18];
    u32 m_nSolidFlags28;          // +0x28
};

struct StudioColBits28_A2
{
    u32 m_nLow : 8;
    u32 m_bBit08 : 1;
    u32 m_nHigh : 23;
};

struct StudioEntHandleSlot32_A2
{
    u8* m_pEnt00;                 // +0x00
    u32 m_nSerial08;              // +0x08
    u8 m_Pad0C[0x14];
};
static_assert(sizeof(StudioEntHandleSlot32_A2) == 0x20, "StudioEntHandleSlot32_A2");

struct IModelInfo_A2
{
    virtual void M00() = 0;
    virtual void* GetModel08(s32 nModelIdx) = 0;       // +0x08
    virtual void M02() = 0;
    virtual const char* GetModelName18(void* pModel) = 0; // +0x18
};

extern "C"
{
    extern StudioGlobals_A2* g_pStudioGlobals_A2;
    extern StudioConVarFloat_A2* g_pStudioPoseEpsCvar_A2;
    extern StudioEntHandleSlot32_A2 g_StudioEntList_A2[];
    extern IModelInfo_A2* g_pStudioModelInfo_A2;
    extern void* g_pStudioTypeKeyA_A2;
    extern void* g_pStudioTypeKeyB_A2;
    extern void Studio_ScriptError_A2(const char* pszFmt, ...);
    extern void Studio_MarkPoseDirty_A2(u8* pEnt, s32 nFlags);
    extern u8* Studio_FindAssetObj_A2(void* pCtx, s32 nZero, void* pKeyA, void* pKeyB, s32 nZero2);
    extern u8* Studio_GetParentEnt_A2(u8* pOuter);
    extern s32 Studio_TestCollisionTail_A2(u8* pColProp, void* pRay);
    extern void Studio_OnSolidFlagsChanged_A2(u8* pColProp);
}



// ============================================================================
// Wave 4 Batch 3: Prong B Studio animation call-chain routines
// ============================================================================

#include <string.h>

struct StudioAnimSlot24_A3
{
    u64 m_nPad00;
    u8* m_pEnt08;                 // +0x08
    s32 m_nSlotIdx10;             // +0x10
    s32 m_nPad14;
};
static_assert(sizeof(StudioAnimSlot24_A3) == 0x18, "StudioAnimSlot24_A3");

struct StudioAnimBuf_A3
{
    s32 m_nVal00;                 // +0x00
    char m_szA04[0x109];          // +0x04
    char m_szB10D[0x100];         // +0x10D
    u8 m_Pad20D[3];
    s32 m_nVal210;                // +0x210
    char m_szC214[0x100];         // +0x214
    u64 m_nTail314;               // +0x314
};

extern "C"
{
    extern void Studio_MarkLayerDirty_A3(u8* pEnt, s32 nFlags);
    extern void Studio_ResetLayerWeight_A3(StudioAnimSlot24_A3* pSlot, f32 flWeight);
}



// ============================================================================
// Wave 4 Batch 4: Large call-chain Studio bodygroup & animation routines
// ============================================================================

struct IStudioRenderable58_A4
{
    virtual void R00() = 0; virtual void R01() = 0; virtual void R02() = 0; virtual void R03() = 0;
    virtual void R04() = 0; virtual void R05() = 0; virtual void R06() = 0; virtual void R07() = 0;
    virtual void R08() = 0; virtual void R09() = 0; virtual void R0A() = 0;
    virtual void* GetModel58() = 0; // +0x58
};

struct StudioBodyPartFull16_A4
{
    s32 m_nNameOff00;             // +0x00
    s32 m_nNumModels04;           // +0x04
    s32 m_nBase08;                // +0x08
    s32 m_nModelOff0C;            // +0x0C
};
static_assert(sizeof(StudioBodyPartFull16_A4) == 0x10, "StudioBodyPartFull16_A4");

struct StudioModelEntry136_A4
{
    u8 m_Pad00[0x40];
    s32 m_nNameOff40;             // +0x40
    u8 m_Pad44[0x44];
};
static_assert(sizeof(StudioModelEntry136_A4) == 0x88, "StudioModelEntry136_A4");

struct StudioHdrFull_A4
{
    u8 m_Pad00[0xEC];
    s32 m_nNumBodyPartsEC;        // +0xEC
    s32 m_nBodyPartOffF0;         // +0xF0
};

struct StudioHdrHolder_A4
{
    u64 m_nPad00;
    StudioHdrFull_A4* m_pHdr08;   // +0x08
};

struct StudioGrenadeFlag37C_A4
{
    u32 m_nLow : 18;
    u32 m_bBit18 : 1;
    u32 m_nHigh : 13;
};

struct IStudioEngineCheck_A4
{
    virtual void E00() = 0; virtual void E01() = 0; virtual void E02() = 0; virtual void E03() = 0;
    virtual void E04() = 0; virtual void E05() = 0; virtual void E06() = 0; virtual void E07() = 0;
    virtual void E08() = 0; virtual void E09() = 0; virtual void E0A() = 0; virtual void E0B() = 0;
    virtual void E0C() = 0; virtual void E0D() = 0; virtual void E0E() = 0; virtual void E0F() = 0;
    virtual void E10() = 0; virtual void E11() = 0; virtual void E12() = 0; virtual void E13() = 0;
    virtual void E14() = 0; virtual void E15() = 0; virtual void E16() = 0; virtual void E17() = 0;
    virtual void E18() = 0; virtual void E19() = 0; virtual void E1A() = 0; virtual void E1B() = 0;
    virtual void E1C() = 0; virtual void E1D() = 0; virtual void E1E() = 0; virtual void E1F() = 0;
    virtual void E20() = 0; virtual void E21() = 0; virtual void E22() = 0; virtual void E23() = 0;
    virtual void E24() = 0; virtual void E25() = 0; virtual void E26() = 0; virtual void E27() = 0;
    virtual void E28() = 0; virtual void E29() = 0; virtual void E2A() = 0; virtual void E2B() = 0;
    virtual void E2C() = 0; virtual void E2D() = 0; virtual void E2E() = 0; virtual void E2F() = 0;
    virtual void E30() = 0; virtual void E31() = 0; virtual void E32() = 0; virtual void E33() = 0;
    virtual void E34() = 0; virtual void E35() = 0; virtual void E36() = 0; virtual void E37() = 0;
    virtual void E38() = 0; virtual void E39() = 0; virtual void E3A() = 0; virtual void E3B() = 0;
    virtual void E3C() = 0; virtual void E3D() = 0; virtual void E3E() = 0; virtual void E3F() = 0;
    virtual void E40() = 0; virtual void E41() = 0; virtual void E42() = 0; virtual void E43() = 0;
    virtual void E44() = 0; virtual void E45() = 0; virtual void E46() = 0; virtual void E47() = 0;
    virtual void E48() = 0; virtual void E49() = 0; virtual void E4A() = 0; virtual void E4B() = 0;
    virtual void E4C() = 0; virtual void E4D() = 0; virtual void E4E() = 0; virtual void E4F() = 0;
    virtual void E50() = 0; virtual void E51() = 0; virtual void E52() = 0; virtual void E53() = 0;
    virtual void E54() = 0; virtual void E55() = 0; virtual void E56() = 0; virtual void E57() = 0;
    virtual void E58() = 0; virtual void E59() = 0; virtual void E5A() = 0; virtual void E5B() = 0;
    virtual void E5C() = 0; virtual void E5D() = 0; virtual void E5E() = 0; virtual void E5F() = 0;
    virtual void E60() = 0; virtual void E61() = 0; virtual void E62() = 0; virtual void E63() = 0;
    virtual void E64() = 0; virtual void E65() = 0; virtual void E66() = 0; virtual void E67() = 0;
    virtual void E68() = 0; virtual void E69() = 0; virtual void E6A() = 0; virtual void E6B() = 0;
    virtual void E6C() = 0; virtual void E6D() = 0; virtual void E6E() = 0; virtual void E6F() = 0;
    virtual void E70() = 0; virtual void E71() = 0; virtual void E72() = 0; virtual void E73() = 0;
    virtual void E74() = 0; virtual void E75() = 0; virtual void E76() = 0; virtual void E77() = 0;
    virtual void E78() = 0; virtual void E79() = 0; virtual void E7A() = 0; virtual void E7B() = 0;
    virtual void E7C() = 0; virtual void E7D() = 0; virtual void E7E() = 0; virtual void E7F() = 0;
    virtual void E80() = 0; virtual void E81() = 0; virtual void E82() = 0; virtual void E83() = 0;
    virtual void E84() = 0; virtual void E85() = 0; virtual void E86() = 0; virtual void E87() = 0;
    virtual void E88() = 0; virtual void E89() = 0; virtual void E8A() = 0; virtual void E8B() = 0;
    virtual void E8C() = 0; virtual void E8D() = 0; virtual void E8E() = 0; virtual void E8F() = 0;
    virtual void E90() = 0; virtual void E91() = 0; virtual void E92() = 0; virtual void E93() = 0;
    virtual void E94() = 0; virtual void E95() = 0; virtual void E96() = 0; virtual void E97() = 0;
    virtual void E98() = 0; virtual void E99() = 0; virtual void E9A() = 0; virtual void E9B() = 0;
    virtual void E9C() = 0; virtual void E9D() = 0; virtual void E9E() = 0; virtual void E9F() = 0;
    virtual void EA0() = 0; virtual void EA1() = 0; virtual void EA2() = 0; virtual void EA3() = 0;
    virtual void EA4() = 0; virtual void EA5() = 0; virtual void EA6() = 0; virtual void EA7() = 0;
    virtual void EA8() = 0; virtual void EA9() = 0; virtual void EAA() = 0; virtual void EAB() = 0;
    virtual void EAC() = 0; virtual void EAD() = 0; virtual void EAE() = 0; virtual void EAF() = 0;
    virtual void EB0() = 0; virtual void EB1() = 0; virtual void EB2() = 0; virtual void EB3() = 0;
    virtual void EB4() = 0; virtual void EB5() = 0; virtual void EB6() = 0; virtual void EB7() = 0;
    virtual void EB8() = 0; virtual void EB9() = 0; virtual void EBA() = 0; virtual void EBB() = 0;
    virtual void EBC() = 0; virtual void EBD() = 0; virtual void EBE() = 0; virtual void EBF() = 0;
    virtual void EC0() = 0; virtual void EC1() = 0; virtual void EC2() = 0; virtual void EC3() = 0;
    virtual void EC4() = 0; virtual void EC5() = 0; virtual void EC6() = 0; virtual void EC7() = 0;
    virtual void EC8() = 0; virtual void EC9() = 0; virtual void ECA() = 0; virtual void ECB() = 0;
    virtual void ECC() = 0; virtual void ECD() = 0; virtual void ECE() = 0; virtual void ECF() = 0;
    virtual void ED0() = 0; virtual void ED1() = 0; virtual void ED2() = 0; virtual void ED3() = 0;
    virtual void ED4() = 0; virtual void ED5() = 0; virtual void ED6() = 0; virtual void ED7() = 0;
    virtual void ED8() = 0; virtual void ED9() = 0; virtual void EDA() = 0; virtual void EDB() = 0;
    virtual void EDC() = 0; virtual void EDD() = 0; virtual void EDE() = 0; virtual void EDF() = 0;
    virtual void EE0() = 0; virtual void EE1() = 0; virtual void EE2() = 0; virtual void EE3() = 0;
    virtual void EE4() = 0; virtual void EE5() = 0; virtual void EE6() = 0; virtual void EE7() = 0;
    virtual void EE8() = 0; virtual void EE9() = 0; virtual void EEA() = 0; virtual void EEB() = 0;
    virtual void EEC() = 0; virtual void EED() = 0; virtual void EEE() = 0; virtual void EEF() = 0;
    virtual void EF0() = 0; virtual void EF1() = 0; virtual void EF2() = 0; virtual void EF3() = 0;
    virtual void EF4() = 0; virtual void EF5() = 0; virtual void EF6() = 0; virtual void EF7() = 0;
    virtual void EF8() = 0; virtual void EF9() = 0; virtual void EFA() = 0; virtual void EFB() = 0;
    virtual void EFC() = 0;
    virtual bool IsModeA7E8() = 0; // +0x7E8
    virtual void EFE() = 0; virtual void EFF() = 0; virtual void F00() = 0;
    virtual bool IsModeB808() = 0; // +0x808
};

struct StudioCvar6C_A4
{
    u8 m_Pad00[0x6C];
    s32 m_nInt6C;                 // +0x6C
};

struct StudioDataTableCol16_A4
{
    u64 m_nName00;
    s32 m_nType08;                // +0x08
    s32 m_nOffset0C;              // +0x0C
};
static_assert(sizeof(StudioDataTableCol16_A4) == 0x10, "StudioDataTableCol16_A4");

struct StudioDataTable_A4
{
    u32 m_nColCount00;            // +0x00
    u32 m_nRowCount04;            // +0x04
    StudioDataTableCol16_A4* m_pCols08; // +0x08
    u8* m_pRowData10;             // +0x10
    u64 m_nPad18;
    s32 m_nRowStride20;           // +0x20
};

struct StudioSQSlot16_A4
{
    u32 m_nType00;
    u32 m_nPad04;
    union { s32 m_nInt08; f32 m_flFloat08; u64 m_nRaw08; };
};

extern "C"
{
    extern IStudioEngineCheck_A4* g_pStudioEngine_A4;
    extern StudioCvar6C_A4* g_pStudioGrenadeCvar_A4;
    extern const char* g_apszDataTableTypeNames_A4[];
    extern void Studio_LockModelHdr_A4(u8* pEnt);
    extern const char* Studio_GetEntName_A4(u8* pEnt);
    extern s32 Studio_FindBodyGroupSubmodel_A4(StudioHdrHolder_A4* pHdr, s32 nGroup, const char* pszName);
    extern void Studio_SetBodyGroupRaw_A4(u8* pEnt, s32 nGroup, s32 nModel);
    extern bool Studio_ValidateBodyModel_A4(StudioHdrHolder_A4* pHdr, s32 nGroup, s32 nModel);
    extern void Studio_BaseGrenadeOnData_A4(u8* pEnt, s32 nType);
    extern void Studio_CreateGrenadeTrail_A4(u8* pBaseEnt, s32 a, s32 b);
    extern u8* Studio_GetThrowerEnt_A4(u8* pBaseEnt);
    extern void Studio_NotifyGrenadeOwner_A4(u8* pOwner, u8* pBaseEnt);
    extern StudioDataTable_A4* Studio_GetDataTableFromVM_A4(u8* pVM);
}

// ============================================================================
// Wave 4 Batch 5: Cat1 Studio & Client Animation routines (100..219B)
// ============================================================================

struct StudioSQVal16_A5
{
    u32 m_nType00;
    u32 m_nPad04;
    u64 m_nVal08;
};

struct StudioSQVM_A5
{
    u8 m_Pad00[0x58];
    StudioSQVal16_A5* m_pStack58; // +0x58
};

struct IStudioBeamVTable_A5
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0;
    virtual void OnPostInitD0() = 0; // +0xD0
    virtual void V1B() = 0; virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0;
    virtual void V1F() = 0; virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0;
    virtual void V23() = 0; virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0;
    virtual void V27() = 0; virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0;
    virtual void V2B() = 0; virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0;
    virtual void V2F() = 0; virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0;
    virtual void V33() = 0; virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0;
    virtual void V37() = 0; virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0;
    virtual void V3B() = 0; virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0;
    virtual void V3F() = 0; virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0;
    virtual void V43() = 0; virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0;
    virtual void V47() = 0; virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0;
    virtual void V4B() = 0; virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0;
    virtual void V4F() = 0; virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0;
    virtual void V53() = 0; virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0;
    virtual void V57() = 0; virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0;
    virtual void V5B() = 0; virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0;
    virtual void V5F() = 0; virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0;
    virtual void V63() = 0; virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0;
    virtual void V67() = 0; virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0;
    virtual void V6B() = 0; virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0;
    virtual void V6F() = 0; virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0;
    virtual void V73() = 0; virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0;
    virtual void V77() = 0; virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0;
    virtual void V7B() = 0; virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0;
    virtual void V7F() = 0; virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0;
    virtual void V83() = 0; virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0;
    virtual void V87() = 0; virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0;
    virtual void V8B() = 0; virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0;
    virtual void V8F() = 0; virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0;
    virtual void V93() = 0; virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0;
    virtual bool IsSolidTrigger4B8() = 0; // +0x4B8
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0;
    virtual void OnDormantDirty550() = 0; // +0x550
    virtual void VAB() = 0; virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0;
    virtual void VAF() = 0; virtual void VB0() = 0; virtual void VB1() = 0;
    virtual void* GetCustomCol590() = 0; // +0x590
    virtual void UpdateColBounds598() = 0; // +0x598
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0; virtual void VBA() = 0; virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0; virtual void VBE() = 0; virtual void VBF() = 0;
    virtual void VC0() = 0; virtual void VC1() = 0; virtual void VC2() = 0; virtual void VC3() = 0;
    virtual void VC4() = 0; virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0;
    virtual void VC8() = 0; virtual void VC9() = 0; virtual void VCA() = 0; virtual void VCB() = 0;
    virtual void VCC() = 0; virtual void VCD() = 0; virtual void VCE() = 0; virtual void VCF() = 0;
    virtual void VD0() = 0; virtual void VD1() = 0; virtual void VD2() = 0; virtual void VD3() = 0;
    virtual void VD4() = 0; virtual void VD5() = 0; virtual void VD6() = 0; virtual void VD7() = 0;
    virtual void VD8() = 0; virtual void VD9() = 0; virtual void VDA() = 0; virtual void VDB() = 0;
    virtual void VDC() = 0; virtual void VDD() = 0; virtual void VDE() = 0; virtual void VDF() = 0;
    virtual void VE0() = 0; virtual void VE1() = 0; virtual void VE2() = 0; virtual void VE3() = 0;
    virtual void VE4() = 0; virtual void VE5() = 0; virtual void VE6() = 0; virtual void VE7() = 0;
    virtual void VE8() = 0; virtual void VE9() = 0; virtual void VEA() = 0; virtual void VEB() = 0;
    virtual void VEC() = 0; virtual void VED() = 0; virtual void VEE() = 0; virtual void VEF() = 0;
    virtual void VF0() = 0; virtual void VF1() = 0; virtual void VF2() = 0; virtual void VF3() = 0;
    virtual void VF4() = 0; virtual void VF5() = 0; virtual void VF6() = 0; virtual void VF7() = 0;
    virtual void VF8() = 0; virtual void VF9() = 0; virtual void VFA() = 0; virtual void VFB() = 0;
    virtual void VFC() = 0; virtual void VFD() = 0; virtual void VFE() = 0; virtual void VFF() = 0;
    virtual void V100() = 0; virtual void V101() = 0; virtual void V102() = 0; virtual void V103() = 0;
    virtual void V104() = 0; virtual void V105() = 0; virtual void V106() = 0; virtual void V107() = 0;
    virtual void V108() = 0; virtual void V109() = 0; virtual void V10A() = 0; virtual void V10B() = 0;
    virtual void V10C(void* pWpn, s32 nAct, f32 flZero, f32 flTime, bool bFlag) = 0; // +0x860
};

struct StudioAttachRec16_A5
{
    u32 m_nFlags00;
    u32 m_nPad04;
    u64 m_nPad08;
};
static_assert(sizeof(StudioAttachRec16_A5) == 0x10, "StudioAttachRec16_A5");

extern "C"
{
    extern u8 g_StudioEntTag_A5[];
    extern u8* Studio_SQResolveEnt_A5(void* pUnused, StudioSQVal16_A5* pVal, void* pTag);
    extern void Studio_SetEntFlags9E8_A5(u8* pEnt, u64 nFlags);
    extern const char* Studio_GetEntDebugStr_A5(u8* pEnt);
    extern void Studio_SQPushBool_A5(StudioSQVM_A5* pVM, u32 bVal);

    extern StudioAttachRec16_A5 g_aStudioAttachRecs_A5[];
    extern StudioCvar6C_A4* g_pStudioBeamCvar_A5;
    extern void Studio_ColPropReset_A5(u8* pCol);

    extern f32 g_flStudioWpnSwitchTime_A5;
    extern void Studio_WpnPreSwitch_A5(u8* pEnt, void* pArg1, u8* pWpn);
}

// @decomp va=0x1407cfbf0 symbol=CBaseEntity_OnWeaponEquip_A5 status=cleaned name=CBaseEntity_OnWeaponEquip_A5 subsys=animation
extern "C" DECOMP_NOINLINE void CBaseEntity_OnWeaponEquip_A5(u8* pEnt, void* pArg1, u8* pWpn)
{
    Studio_WpnPreSwitch_A5(pEnt, pArg1, pWpn);
    s32 nState = *(s32*)(pWpn + 0x27E0);
    *(u8*)(pWpn + 0x13AB) = 1;
    if ((u32)(nState - 4) <= 1u)
        *(u32*)(pEnt + 0x1720) = *(u32*)(pWpn + 8);
    if (*(u8*)(pEnt + 0x1750))
    {
        u8* pView = *(u8**)(pWpn + 0x16B8);
        if (*(u8*)(pView + 0x275))
        {
            bool bFlag = (*(s32*)(pWpn + 0x27E0) == 2 && *(u8*)(pView + 0x274) != 0);
            ((IStudioBeamVTable_A5*)pEnt)->V10C(pWpn, 0x317, g_flStudioWpnSwitchTime_A5, g_flStudioWpnSwitchTime_A5, bFlag);
        }
    }
}

// ============================================================================
// Wave 4 Batch 6: Straight-Line Studio/Entity Ctors & Animation Helpers
// ============================================================================

struct StudioColPropBits_A6
{
    u32 lo : 8;
    u32 bit8 : 1;
    u32 hi : 23;
};

struct StudioAttachPoolC_A6
{
    u8 m_Pad00[0xC0020];
    void* m_apSlotsC0020[65536];
};

extern "C"
{
    extern void Studio_BaseEntCtorA_A6(u8* pThis);
    extern void Studio_BaseEntCtorB_A6(u8* pThis);
    extern void Studio_BaseEntCtorC_A6(u8* pThis);
    extern void Studio_BaseBeamCtor_A6(u8* pThis);
    extern void* g_StudioVtA0_A6[]; extern void* g_StudioVtA1_A6[]; extern void* g_StudioVtA2_A6[];
    extern void* g_StudioVtA3_A6[]; extern void* g_StudioVtA4_A6[];
    extern void* g_StudioVtB0_A6[]; extern void* g_StudioVtB1_A6[]; extern void* g_StudioVtB2_A6[];
    extern void* g_StudioVtB3_A6[]; extern void* g_StudioVtB4_A6[];
    extern void* g_StudioVtC0_A6[]; extern void* g_StudioVtC1_A6[]; extern void* g_StudioVtC2_A6[];
    extern void* g_StudioVtC3_A6[]; extern void* g_StudioVtC4_A6[];
    extern void* g_StudioVtD0_A6[]; extern void* g_StudioVtD1_A6[]; extern void* g_StudioVtD2_A6[];
    extern void* g_StudioVtD3_A6[]; extern void* g_StudioVtD4_A6[];
    extern void* g_StudioVtE0_A6[]; extern void* g_StudioVtE1_A6[]; extern void* g_StudioVtE2_A6[];
    extern void* g_StudioVtE3_A6[]; extern void* g_StudioVtE4_A6[];
    extern volatile long g_nStudioAttachSeq_A6;
    extern StudioAttachPoolC_A6 g_StudioAttachPoolC_A6;
    extern void Studio_MemSet_A6(void* pDst, s32 nVal, u64 nBytes);
    extern bool Studio_ColPropCheckSolid_A6(u8* pCol);
    extern u8* Studio_ColPropGetParent_A6(u8* pOuter);
    extern void* Studio_ColPropCall27_A6(u8* pCol, void* pArg);
    extern void Studio_ColPropMarkDirty_A6(u8* pCol);
}

// @decomp va=0x1407f3710 symbol=C_PropDoor_Ctor_A6 status=cleaned name=C_PropDoor_Ctor_A6 subsys=animation
extern "C" DECOMP_NOINLINE u8* C_PropDoor_Ctor_A6(u8* pThis)
{
    Studio_BaseEntCtorC_A6(pThis);
    *(void* volatile*)(pThis) = g_StudioVtC0_A6;
    *(void* volatile*)(pThis + 0x10) = g_StudioVtC1_A6;
    *(void* volatile*)(pThis + 0x18) = g_StudioVtC2_A6;
    *(void* volatile*)(pThis + 0x20) = g_StudioVtC3_A6;
    *(void* volatile*)(pThis + 0x28) = g_StudioVtC4_A6;
    *(volatile u32*)(pThis + 0x1388) = 0xFFFFFFFFu;
    *(volatile u32*)(pThis + 0x13D8) = 0xFFFFFFFFu;
    return pThis;
}

// @decomp va=0x1407ec990 symbol=C_ParticleBeam_Ctor_A6 status=cleaned name=C_ParticleBeam_Ctor_A6 subsys=animation
extern "C" DECOMP_NOINLINE u8* C_ParticleBeam_Ctor_A6(u8* pThis)
{
    Studio_BaseBeamCtor_A6(pThis);
    *(void* volatile*)(pThis) = g_StudioVtD0_A6;
    *(void* volatile*)(pThis + 0x10) = g_StudioVtD1_A6;
    *(void* volatile*)(pThis + 0x18) = g_StudioVtD2_A6;
    *(void* volatile*)(pThis + 0x20) = g_StudioVtD3_A6;
    *(void* volatile*)(pThis + 0x28) = g_StudioVtD4_A6;
    *(volatile u32*)(pThis + 0xA08) = 0xFFFFFFFFu;
    return pThis;
}




// ============================================================================
// Wave 4 Batch 7: Studio Entity Ctors & Collision Bounds
// ============================================================================

struct IStudioOrigin40_A7
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual AnimVec3* GetAbsOrigin40() = 0; // +0x40
};

extern "C"
{
    extern void Studio_TransformAABB_A7(const AnimMatrix3x4* pMat, const AnimVec3* pMins, const AnimVec3* pMaxs, AnimVec3* pOutMin, AnimVec3* pOutMax);
}


// ============================================================================
// Wave 4 Batch 8: Compact Animation Helpers
// ============================================================================



// ============================================================================
// Wave 4 Batch 12: Clean br=0 Animation Constructors
// ============================================================================

#include <string.h>

extern "C"
{
    extern void Anim_BaseOverlayCtor_A12(u8* pThis);
    extern void* g_AnimOverlayVt0_A12[];
    extern void* g_AnimOverlayVt1_A12[];
    extern void* g_AnimOverlayVt2_A12[];
    extern void* g_AnimOverlayVt3_A12[];
    extern void* g_AnimOverlayVt4_A12[];
}

// @decomp va=0x1407e19d0 symbol=C_BaseAnimatingOverlay_Ctor_A12 status=cleaned name=C_BaseAnimatingOverlay_Ctor_A12 subsys=animation
extern "C" DECOMP_NOINLINE u8* C_BaseAnimatingOverlay_Ctor_A12(u8* pThis)
{
    Anim_BaseOverlayCtor_A12(pThis);
    *(void* volatile*)(pThis + 0x00) = g_AnimOverlayVt0_A12;
    *(void* volatile*)(pThis + 0x10) = g_AnimOverlayVt1_A12;
    *(void* volatile*)(pThis + 0x18) = g_AnimOverlayVt2_A12;
    *(void* volatile*)(pThis + 0x20) = g_AnimOverlayVt3_A12;
    *(void* volatile*)(pThis + 0x28) = g_AnimOverlayVt4_A12;
    *(volatile u64*)(pThis + 0x28AC) = 0xFFFFFFFFFFFFFFFFULL;
    *(volatile u64*)(pThis + 0x28AC) = 0xFFFFFFFFFFFFFFFFULL;
    *(volatile u32*)(pThis + 0x280C) = 0;
    *(volatile u8*)(pThis + 0x2810) = 0;
    *(volatile u64*)(pThis + 0x28A0) = 0;
    *(volatile u16*)(pThis + 0x2824) = 0;
    *(volatile u8*)(pThis + 0x2801) = 1;
    *(volatile u64*)(pThis + 0x2804) = 0x42C80000ULL;
    *(volatile u64*)(pThis + 0x2494) = 0;
    *(volatile u32*)(pThis + 0x249C) = 0;
    return pThis;
}



// ============================================================================
// Wave 4 Batch 13: Animation Constructors, Pool Allocator & Pose Helpers
// ============================================================================

struct IAnimStudioDraw430_A13
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0;
    virtual void SubmitDraw430(void* pModel, void* pInfo, void* pPos, void* pMat, u16 wFlags, u32 nMask, u32 a7, u32 a8, void* a9, void* a10) = 0; // +0x430
};

struct AnimRegTable_A13
{
    u8 m_Pad00[0xC0020];
    void* m_apEntriesC0020[4096];
};

struct AnimPoolSlot64_A13
{
    u64 m_q00;
    u64 m_q08;
    u64 m_q10;
    u64 m_q18;
    u64 m_q20;
    u64 m_q28;
    u32 m_n30;
    u32 m_n34;
    void* m_pOwner38;
};
static_assert(sizeof(AnimPoolSlot64_A13) == 0x40, "AnimPoolSlot64_A13");

extern "C"
{
    __declspec(dllimport) void __stdcall Anim_EnterCritSec_A13(void* pCs);
    __declspec(dllimport) void __stdcall Anim_LeaveCritSec_A13(void* pCs);

    extern void Anim_BaseEntCtor_A13(u8* pThis);
    extern void* g_AnimEntVt0_A13[];
    extern void* g_AnimEntVt1_A13[];
    extern void* g_AnimEntVt2_A13[];
    extern void* g_AnimEntVt3_A13[];
    extern void* g_AnimEntVt4_A13[];
    extern volatile long g_nAnimRegCounter_A13;
    extern AnimRegTable_A13 g_AnimRegTable_A13;

    extern u8 g_AnimPoolAlloc_A13[64];
    extern u8 g_AnimPoolCritSec_A13[40];
    extern s32 g_nAnimPoolCap_A13;
    extern AnimPoolSlot64_A13* g_pAnimPoolData_A13;
    extern s32 Anim_PoolAllocIdx_A13(void* pPool);
    extern void Anim_PoolGrow_A13(void* pPool, s32 nNewCap, u8 bFlag);

    extern void Anim_UpdateAbsPos_A13(u8* pEnt);
}



// ============================================================================
// Wave 4 Batch 15: Tight-Block Animation, StudioHdr & ViewModel Helpers
// ============================================================================

struct IAnimModelHolder_A15
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0;
    virtual void* GetModel58() = 0;                           // +0x58
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0;
    virtual void* GetModelPtr110() = 0;                       // +0x110
};

struct IAnimEntOwner_A15
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V0A() = 0; virtual void V0B() = 0;
    virtual void V0C() = 0; virtual void V0D() = 0; virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0;
    virtual void V14() = 0; virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0;
    virtual void V18() = 0; virtual void V19() = 0; virtual void V1A() = 0; virtual void V1B() = 0;
    virtual void V1C() = 0; virtual void V1D() = 0; virtual void V1E() = 0; virtual void V1F() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V2A() = 0; virtual void V2B() = 0;
    virtual void V2C() = 0; virtual void V2D() = 0; virtual void V2E() = 0; virtual void V2F() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0;
    virtual void V34() = 0; virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0;
    virtual void V38() = 0; virtual void V39() = 0; virtual void V3A() = 0; virtual void V3B() = 0;
    virtual void V3C() = 0; virtual void V3D() = 0; virtual void V3E() = 0; virtual void V3F() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual void V44() = 0; virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0;
    virtual void V48() = 0; virtual void V49() = 0; virtual void V4A() = 0; virtual void V4B() = 0;
    virtual void V4C() = 0; virtual void V4D() = 0; virtual void V4E() = 0; virtual void V4F() = 0;
    virtual void V50() = 0; virtual void V51() = 0; virtual void V52() = 0; virtual void V53() = 0;
    virtual void V54() = 0; virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0;
    virtual void V58() = 0; virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0;
    virtual void V5C() = 0; virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0;
    virtual void V60() = 0; virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0;
    virtual void V64() = 0; virtual void V65() = 0; virtual void V66() = 0; virtual void V67() = 0;
    virtual void V68() = 0; virtual void V69() = 0; virtual void V6A() = 0; virtual void V6B() = 0;
    virtual void V6C() = 0; virtual void V6D() = 0; virtual void V6E() = 0; virtual void V6F() = 0;
    virtual void V70() = 0; virtual void V71() = 0; virtual void V72() = 0; virtual void V73() = 0;
    virtual void V74() = 0; virtual void V75() = 0; virtual void V76() = 0; virtual void V77() = 0;
    virtual void V78() = 0; virtual void V79() = 0; virtual void V7A() = 0; virtual void V7B() = 0;
    virtual void V7C() = 0; virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0;
    virtual void V80() = 0; virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0;
    virtual void V84() = 0; virtual void V85() = 0; virtual void V86() = 0; virtual void V87() = 0;
    virtual void V88() = 0; virtual void V89() = 0; virtual void V8A() = 0; virtual void V8B() = 0;
    virtual void V8C() = 0; virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0;
    virtual void V90() = 0; virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0;
    virtual void V94() = 0; virtual void V95() = 0; virtual void V96() = 0;
    virtual bool IsVisible4B8() = 0;                          // +0x4B8
    virtual void V98() = 0; virtual void V99() = 0; virtual void V9A() = 0; virtual void V9B() = 0;
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0; virtual void VA9() = 0;
    virtual void* GetViewTarget550() = 0;                     // +0x550
    virtual void VAB() = 0; virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0;
    virtual void VAF() = 0; virtual void VB0() = 0; virtual void VB1() = 0;
    virtual void* GetParent590() = 0;                         // +0x590
    virtual void UpdateBounds598() = 0;                       // +0x598
};

struct AnimAsyncEntry40_A15
{
    s32 m_nHandle00;              // +0x00
    u32 m_nPad04;
    u8 m_bReady08;                // +0x08
    u8 m_Pad09[0x17];
    void* m_pData20;              // +0x20
};
static_assert(sizeof(AnimAsyncEntry40_A15) == 0x28, "AnimAsyncEntry40_A15");

extern "C"
{
    extern u8* Anim_GetModelStudioHdr_A15(void* pModel);
    extern u8 g_AnimAsyncCritSec_A15[40];
    extern AnimAsyncEntry40_A15 g_aAnimAsyncTable_A15[0x4B0];

    extern u8* Anim_GetOwnerEnt_A15(u8* pEnt);
    extern s32 Anim_GetAltSkin_A15(u8* pOwner);
    extern void Anim_UnlockStudioHdr_A15(u8* pEnt);
    extern s32 Anim_GetBodyGroupVal_A15(u8* pHdr, s32 nGroup, void* pOut);
    extern void Anim_WarnPrint_A15(const char* pszFmt, s32 nCount);
    extern bool Anim_SetupBonesBase_A15(u8* pEnt, u8* pCache, s32 nMaxBones, void* pBoneToWorld, void* pTime);
    extern AnimEntSlot32 g_aAnimClientEnts_A15[];
    extern void Anim_ApplyViewModelOffset_A15(void* pOwner, void* pBoneToWorld, u32 nZero);
}

