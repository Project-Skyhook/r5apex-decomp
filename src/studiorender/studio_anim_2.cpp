// @decomp-flags /fp:precise
// Studio Render & Client Entity Animation / Weapon / Collision Routines (Unit 2)
// Source Engine studiorender & client animating entity layer

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

struct AnimMatrix3x4
{
    f32 m[3][4];
};

struct AnimEntSlot32
{
    void* m_pEntity;              // +0x00
    u32 m_nSerial;                // +0x08
    u32 m_nPad0C;
    u8 m_Pad10[0x10];
};
static_assert(sizeof(AnimEntSlot32) == 0x20, "AnimEntSlot32 size");

struct AnimRenderFlag16
{
    u32 m_nFlags00;               // +0x00
    u32 m_nPad04[3];
};
static_assert(sizeof(AnimRenderFlag16) == 0x10, "AnimRenderFlag16 size");

struct AnimConVarInt
{
    u8 m_Pad00[0x6C];
    s32 m_nInt6C;                 // +0x6C
};

#pragma pack(push, 1)
struct AnimPickupTypeInfo
{
    u8 m_bInitialized00;          // +0x00
    char m_szModel01[0x80];       // +0x01
    char m_szSound81[0x80];       // +0x81
};
#pragma pack(pop)
static_assert(sizeof(AnimPickupTypeInfo) == 0x101, "AnimPickupTypeInfo size");

struct AnimNpcSettings
{
    u8 m_Pad00[0x178C];
    s32 m_nLockAttachCount178C;   // +0x178C
    s32 m_nLockAttach1790;        // +0x1790
    u8 m_Pad1794[0x334];
};
static_assert(sizeof(AnimNpcSettings) == 0x1AC8, "AnimNpcSettings size");

struct AnimNamedEntry48
{
    u8 m_Pad00[0x18];
    const char* m_pszName18;      // +0x18
    u8 m_Pad20[0x10];
};
static_assert(sizeof(AnimNamedEntry48) == 0x30, "AnimNamedEntry48 size");

struct AnimStrResult
{
    const char* m_pszVal00;       // +0x00
};

struct AnimBoneSub44
{
    u8 m_Pad00[0x28];
    s32 m_nNameOffset28;          // +0x28
};
static_assert(sizeof(AnimBoneSub44) == 0x2C, "AnimBoneSub44 size");

struct AnimBoneGroup12
{
    s32 m_nPad00;                 // +0x00
    s32 m_nSubCount04;            // +0x04
    s32 m_nSubOffset08;           // +0x08
};
static_assert(sizeof(AnimBoneGroup12) == 0x0C, "AnimBoneGroup12 size");

struct AnimModelBoneInfo
{
    u8 m_Pad00[0xB0];
    s32 m_nGroupCountB0;          // +0xB0
    s32 m_nGroupOffsetB4;         // +0xB4
};

struct AnimStudioModel88
{
    u8 m_Pad00[0x54];
    s32 m_nNumMeshes54;           // +0x54
    u8 m_Pad58[0x30];
};
static_assert(sizeof(AnimStudioModel88) == 0x88, "AnimStudioModel88 size");

struct AnimActSrc
{
    char m_szA00[0x40];           // +0x00
    char m_szB40[0x100];          // +0x40
    char m_szC140[0x40];          // +0x140
};

struct IAnimModelPrecache
{
    virtual void P00() = 0; virtual void P01() = 0;
    virtual s32 Precache10(const char* pszModel) = 0; // +0x10
};

struct IAnimSoundPrecache
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void Precache40(s32 a, const char* pszSound, s32 b, void* c) = 0; // +0x40
};

struct IAnimModelInfo
{
    virtual void M00() = 0;
    virtual void* GetModel08(s32 nIdx) = 0;            // +0x08
    virtual void M02() = 0;
    virtual const char* GetModelName18(void* pModel) = 0; // +0x18
    virtual void M04() = 0; virtual void M05() = 0; virtual void M06() = 0; virtual void M07() = 0;
    virtual void M08() = 0; virtual void M09() = 0; virtual void M0A() = 0; virtual void M0B() = 0;
    virtual void M0C() = 0; virtual void M0D() = 0; virtual void M0E() = 0; virtual void M0F() = 0;
    virtual void M10() = 0; virtual void M11() = 0; virtual void M12() = 0; virtual void M13() = 0;
    virtual void M14() = 0; virtual void M15() = 0; virtual void M16() = 0; virtual void M17() = 0;
    virtual void M18() = 0; virtual void M19() = 0; virtual void M1A() = 0; virtual void M1B() = 0;
    virtual void M1C() = 0; virtual void M1D() = 0; virtual void M1E() = 0;
    virtual AnimModelBoneInfo* GetBoneInfoF8(void* pModel) = 0; // +0xF8
};

struct AnimGlobalVars
{
    u8 m_Pad00[0x10];
    union
    {
        s32 m_nCurTimeBits10;     // +0x10
        f32 m_flCurTime10;        // +0x10
    };
    u8 m_Pad14[0x0C];
    f32 m_flInterp20;             // +0x20
    f32 m_flTime24;               // +0x24
    f32 m_flRealTime28;           // +0x28
    u8 m_Pad2C[0x10];
    s32 m_nMode3C;                // +0x3C
    s32 m_nTick40;                // +0x40
    f32 m_flTickInterval44;       // +0x44
};

struct AnimConVarFloat
{
    u8 m_Pad00[0x68];
    f32 m_flValue68;              // +0x68
};

struct AnimBodyPart16
{
    s32 m_nNameOffset00;          // +0x00
    s32 m_nNumModels04;           // +0x04
    s32 m_nBase08;                // +0x08
    s32 m_nModelOffset0C;         // +0x0C
};
static_assert(sizeof(AnimBodyPart16) == 0x10, "AnimBodyPart16 size");

struct AnimStudioHdr
{
    u8 m_Pad00[0x0C];
    s32 m_nNameOffset0C;          // +0x0C
    u8 m_Pad10[0x5C];
    Vector m_vecHullMin6C;        // +0x6C
    u8 m_Pad78[0x3C];
    s32 m_nHitboxSetOffsetB4;     // +0xB4
    u8 m_PadB8[0x08];
    s32 m_nNumSeqC0;              // +0xC0
    u8 m_PadC4[0x1C];
    s32 m_nNumSkinRefE0;          // +0xE0
    s32 m_nNumSkinFamiliesE4;     // +0xE4
    s32 m_nSkinIndexE8;           // +0xE8
    s32 m_nBodyGroupCountEC;      // +0xEC
    s32 m_nBodyGroupOffsetF0;     // +0xF0
    s32 m_nNumAttachmentsF4;      // +0xF4
    s32 m_nAttachOffsetF8;        // +0xF8
};

struct AnimVSeq24
{
    u64 m_nPad00;
    void* m_pSeq08;               // +0x08
    u64 m_nPad10;
};
static_assert(sizeof(AnimVSeq24) == 0x18, "AnimVSeq24 size");

struct AnimVirtualModel
{
    u64 m_nPad00;
    AnimVSeq24* m_pSeqs08;        // +0x08
    u8 m_Pad10[0x10];
    s32 m_nSeqCount20;            // +0x20
};

struct AnimCStudioHdr
{
    u64 m_nPad00;
    AnimStudioHdr* m_pStudioHdr08;// +0x08
    AnimVirtualModel* m_pVModel10;// +0x10
};

struct AnimAttachment60
{
    s32 m_nNameOffset00;          // +0x00
    u8 m_Pad04[0x38];
};
static_assert(sizeof(AnimAttachment60) == 0x3C, "AnimAttachment60 size");

struct AnimEventInfo12
{
    s32 m_nEventId00;             // +0x00
    u32 m_nPad04;
    u32 m_nPad08;
};
static_assert(sizeof(AnimEventInfo12) == 0x0C, "AnimEventInfo12 size");

struct AnimSeqEvent
{
    s32 m_nEvent00;               // +0x00
    u32 m_nPad04;
    const char* m_pszOptions08;   // +0x08
    f32 m_flCycle10;              // +0x10
    u32 m_nPad14;
    u32 m_nFlags18;               // +0x18
    u8 m_Pad1C[0x14];
};
static_assert(__builtin_offsetof(AnimSeqEvent, m_flCycle10) == 0x10, "m_flCycle10");
static_assert(__builtin_offsetof(AnimSeqEvent, m_nFlags18) == 0x18, "m_nFlags18");

struct AnimGlobalCheck34
{
    u8 m_Pad00[0x34];
    s32 m_nVal34;                 // +0x34
};

struct AnimSQUserData
{
    u8 m_Pad00[0x40];
    char m_szName40[0x18];        // +0x40
    u64 m_nTypeTag58;             // +0x58
    u64 m_nKey60;                 // +0x60
};

struct AnimDataTableHashEntry32
{
    u64 m_nKey00;                 // +0x00
    u64 m_nPad08;
    void* m_pVal10;               // +0x10
    u64 m_nPad18;
};
static_assert(sizeof(AnimDataTableHashEntry32) == 0x20, "AnimDataTableHashEntry32 size");

struct AnimDataTableHashMap
{
    u8 m_Pad00[0x1000];
    AnimDataTableHashEntry32 m_Entries1000[0x40000];
};

struct AnimBeamDrawState
{
    u8 m_Pad00[0x1D0];
    u8 m_nMode1D0;                // +0x1D0
};

struct IAnimBeamRenderer
{
    virtual void B00() = 0; virtual void B01() = 0; virtual void B02() = 0; virtual void B03() = 0;
    virtual void B04() = 0;
    virtual void Draw28(AnimBeamDrawState* pState, void* pEnt, void* pCtx, s64 nZero) = 0; // +0x28
};

struct AnimBeamView
{
    u8 m_Pad00[0x48];
    u8 m_nBeamFlags48;            // +0x48
    u8 m_Pad49[0x9CF];
    u32 m_hBeamTargetsA18[10];    // +0xA18
};
static_assert(__builtin_offsetof(AnimBeamView, m_hBeamTargetsA18) == 0xA18, "m_hBeamTargetsA18");

struct AnimWeaponInfo;
struct AnimWeaponInv;

struct IAnimNetworkable
{
    virtual void N00() = 0; virtual void N01() = 0;
    virtual void Release10() = 0;                      // +0x10
    virtual void N03() = 0;
    virtual void OnPostDataChanged20(s32 nZero) = 0;   // +0x20
};

struct AnimLayerResetView
{
    u8 m_Pad00[0xEE8];
    u8 m_bSuppressNotifyEE8;      // +0xEE8
    u8 m_PadEE9[0x6F7];
    u8 m_bLayerActive15E0[4];     // +0x15E0
    u8 m_Pad15E4[0x10];
    s32 m_nLayerSeq15F4[4];       // +0x15F4
    f32 m_flLayerWeight1604[4];   // +0x1604
    f32 m_flLayerRate1614[4];     // +0x1614
    f32 m_flLayerBlendIn1624[4];  // +0x1624
    f32 m_flLayerBlendOut1634[4]; // +0x1634
};
static_assert(__builtin_offsetof(AnimLayerResetView, m_bLayerActive15E0) == 0x15E0, "m_bLayerActive15E0");
static_assert(__builtin_offsetof(AnimLayerResetView, m_nLayerSeq15F4) == 0x15F4, "m_nLayerSeq15F4");
static_assert(__builtin_offsetof(AnimLayerResetView, m_flLayerBlendOut1634) == 0x1634, "m_flLayerBlendOut1634");

struct AnimPlayerSlotView
{
    u8 m_Pad00[0x16B8];
    u32 m_hWeapons16B8[9];        // +0x16B8
    u8 m_Pad16DC[0x30];
    u32 m_hActiveSlot170C[3];     // +0x170C
    u8 m_Pad1718[0x00];
};
struct AnimPlayerSlotMapView
{
    u8 m_Pad00[0x16B8];
    u32 m_hWeapons16B8[9];        // +0x16B8
    u8 m_Pad16DC[0x38];
    u8 m_nSlotMap1714[2];         // +0x1714
    u8 m_Pad1716[0x16B];
    u8 m_bAltAnim1881;            // +0x1881
};
static_assert(__builtin_offsetof(AnimPlayerSlotView, m_hActiveSlot170C) == 0x170C, "m_hActiveSlot170C");
static_assert(__builtin_offsetof(AnimPlayerSlotMapView, m_nSlotMap1714) == 0x1714, "m_nSlotMap1714");
static_assert(__builtin_offsetof(AnimPlayerSlotMapView, m_bAltAnim1881) == 0x1881, "m_bAltAnim1881");

struct AnimRealmPage
{
    u8 m_Pad00[0xA04];
    u32 m_nNextA04[256];          // +0xA04
    u32 m_hEntsE04[256];          // +0xE04
};
static_assert(__builtin_offsetof(AnimRealmPage, m_hEntsE04) == 0xE04, "m_hEntsE04");

struct AnimRealmMgr
{
    u8 m_Pad00[0xA94];
    u32 m_hPagesA94[64];          // +0xA94
    u32 m_nPageCountB94;          // +0xB94
};
static_assert(__builtin_offsetof(AnimRealmMgr, m_nPageCountB94) == 0xB94, "m_nPageCountB94");

struct AnimSQHandleResult
{
    void* m_pVal00;               // +0x00
    u32 m_nPad08;                 // +0x08
    u32 m_nType0C;                // +0x0C
};
static_assert(sizeof(AnimSQHandleResult) == 0x10, "AnimSQHandleResult size");

struct AnimWeaponView
{
    u8 m_Pad00[0x1344];
    s32 m_nState1344;             // +0x1344
    u8 m_bCanSelect1348;          // +0x1348
    u8 m_Pad1349[0x36F];
    AnimWeaponInfo* m_pWeaponInfo16B8; // +0x16B8
    u8 m_Pad16C0[0x335];
    u8 m_bFastDeploy19F5;         // +0x19F5
    u8 m_Pad19F6[0xAEE];
    s32 m_nSubMode24E4;           // +0x24E4
    u8 m_Pad24E8[0x2F8];
    s32 m_nMode27E0;              // +0x27E0
    u8 m_Pad27E4[0x1FB];
    u8 m_bSubFlags29DF[4];        // +0x29DF
};
static_assert(__builtin_offsetof(AnimWeaponView, m_nState1344) == 0x1344, "m_nState1344");
static_assert(__builtin_offsetof(AnimWeaponView, m_pWeaponInfo16B8) == 0x16B8, "m_pWeaponInfo16B8");
static_assert(__builtin_offsetof(AnimWeaponView, m_bFastDeploy19F5) == 0x19F5, "m_bFastDeploy19F5");
static_assert(__builtin_offsetof(AnimWeaponView, m_nSubMode24E4) == 0x24E4, "m_nSubMode24E4");
static_assert(__builtin_offsetof(AnimWeaponView, m_nMode27E0) == 0x27E0, "m_nMode27E0");
static_assert(__builtin_offsetof(AnimWeaponView, m_bSubFlags29DF) == 0x29DF, "m_bSubFlags29DF");

struct AnimWeaponInv
{
    u8 m_Pad00[0x08];
    u32 m_hNormalWeapons08[9];    // +0x08
    u32 m_hOffhand2C[6];          // +0x2C
    u32 m_hActiveWeapons44[3];    // +0x44
};

struct AnimCharOffhandView
{
    u8 m_Pad00[0x16B0];
    AnimWeaponInv m_Inv16B0;      // +0x16B0..0x16FF (m_hActiveWeapons44 is at +0x16F4)
    u32 m_nPad1700;               // +0x1700
    u32 m_hSavedWep1704[2];       // +0x1704
    u8 m_Pad170C[0x0A];
    u8 m_nOffhandMap1716[3];      // +0x1716
};
static_assert(__builtin_offsetof(AnimCharOffhandView, m_hSavedWep1704) == 0x1704, "m_hSavedWep1704");
static_assert(__builtin_offsetof(AnimCharOffhandView, m_nOffhandMap1716) == 0x1716, "m_nOffhandMap1716");

struct AnimWeaponInfo
{
    u8 m_Pad00[0x264];
    s32 m_nCategory264;           // +0x264
};

struct AnimWeaponTableEntry
{
    u64 m_nPad00;
    u64 m_nPad08;
    AnimWeaponInfo* m_pInfo10;    // +0x10
};
static_assert(sizeof(AnimWeaponTableEntry) == 0x18, "AnimWeaponTableEntry size");

struct AnimPhysQueue
{
    void* m_pA00;                 // +0x00
    void* m_pB08;                 // +0x08
};

struct AnimSQArg16
{
    void* m_pVal00;               // +0x00
    u32 m_nPad08;                 // +0x08
    u32 m_nType0C;                // +0x0C
};
static_assert(sizeof(AnimSQArg16) == 0x10, "AnimSQArg16 size");

struct IAnimSQRefCounted
{
    virtual void R00() = 0;
    virtual void Release08() = 0; // +0x08
    s32 m_nRefCount08;            // +0x08
};

struct AnimSQObj16
{
    u64 m_nType00;                // +0x00
    union
    {
        u64 m_nVal08;             // +0x08
        s32 m_nInt08;             // +0x08
        f32 m_flFloat08;          // +0x08
        u8* m_pPtr08;             // +0x08
        IAnimSQRefCounted* m_pRef08; // +0x08
    };
};
static_assert(sizeof(AnimSQObj16) == 0x10, "AnimSQObj16 size");

struct AnimSQVMStack
{
    u8 m_Pad00[0x54];
    s32 m_nStackBottom54;         // +0x54
    AnimSQObj16* m_pStackBase58;  // +0x58
    u8 m_Pad60[0x18];
    s32 m_nTop78;                 // +0x78
    u8 m_Pad7C[0x0C];
    AnimSQObj16* m_pValues88;     // +0x88
};

#pragma pack(push, 4)
struct AnimActivityRecord
{
    s32 m_nType00;                // +0x00
    char m_szNameA04[0x109];      // +0x04..0x10C
    char m_szNameB10D[0x100];     // +0x10D..0x20C
    u8 m_Pad20D[0x03];
    s32 m_nFlags210;              // +0x210
    char m_szNameC214[0x100];     // +0x214..0x313
    u64 m_nTail314;               // +0x314
};
#pragma pack(pop)
static_assert(__builtin_offsetof(AnimActivityRecord, m_szNameB10D) == 0x10D, "m_szNameB10D");
static_assert(__builtin_offsetof(AnimActivityRecord, m_nFlags210) == 0x210, "m_nFlags210");
static_assert(__builtin_offsetof(AnimActivityRecord, m_nTail314) == 0x314, "m_nTail314");

struct AnimThinkFn24
{
    void* m_pFn00;                // +0x00
    u64 m_nPad08;                 // +0x08
    s32 m_nOffset10;              // +0x10
    u32 m_nPad14;                 // +0x14
};
static_assert(sizeof(AnimThinkFn24) == 0x18, "AnimThinkFn24 size");

struct AnimBaseEntity;

struct AnimLayerSlot24
{
    u64 m_nPad00;                 // +0x00
    AnimBaseEntity* m_pOwner08;   // +0x08
    s32 m_nIdx10;                 // +0x10
    u32 m_nPad14;
};
static_assert(sizeof(AnimLayerSlot24) == 0x18, "AnimLayerSlot24 size");

struct IAnimMemAlloc
{
    virtual void A00() = 0;
    virtual void* Alloc08(u64 nSize) = 0;              // +0x08
    virtual void A02() = 0; virtual void A03() = 0;
    virtual void A04() = 0;
    virtual void Free28(void* pMem) = 0;               // +0x28
};

struct IAnimRenderable
{
    virtual void R00() = 0; virtual void R01() = 0;
    virtual const Vector* GetRenderOrigin10() = 0;     // +0x10
    virtual void R03() = 0;
    virtual bool ShouldDraw20() = 0;                   // +0x20
    virtual void R05() = 0; virtual void R06() = 0; virtual void R07() = 0;
    virtual void R08() = 0; virtual void R09() = 0; virtual void R0A() = 0;
    virtual void* GetModel58() = 0;                    // +0x58
    virtual void R0C() = 0; virtual void R0D() = 0; virtual void R0E() = 0; virtual void R0F() = 0;
    virtual bool SetupBones80(void* pOut, s32 nMaxBones, s32 nMask, f32 flCurTime) = 0; // +0x80
    virtual void R11() = 0; virtual void R12() = 0; virtual void R13() = 0;
    virtual void R14() = 0; virtual void R15() = 0; virtual void R16() = 0; virtual void R17() = 0;
    virtual void R18() = 0; virtual void R19() = 0;
    virtual s32 LookupAttachmentD0(const char* pszName) = 0; // +0xD0
    virtual void R1B() = 0;
    virtual void GetAttachmentMatE0(s32 nAttach, AnimMatrix3x4* pMat) = 0; // +0xE0
};

struct IAnimPoseTarget
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual const Vector* GetAbsOrigin() = 0;          // +0x40
    virtual const Vector* GetAbsAngles() = 0;          // +0x48
};

struct IAnimPhysObj
{
    virtual void P00() = 0; virtual void P01() = 0; virtual void P02() = 0; virtual void P03() = 0;
    virtual void P04() = 0; virtual void P05() = 0; virtual void P06() = 0; virtual void P07() = 0;
    virtual void P08() = 0; virtual void P09() = 0; virtual void P0A() = 0; virtual void P0B() = 0;
    virtual void P0C() = 0;
    virtual void SetGameData68(void* pData) = 0;       // +0x68
    virtual void P0E() = 0; virtual void P0F() = 0; virtual void P10() = 0; virtual void P11() = 0;
    virtual void P12() = 0; virtual void P13() = 0; virtual void P14() = 0; virtual void P15() = 0;
    virtual void P16() = 0;
    virtual void WakeB8() = 0;                         // +0xB8
    virtual void SleepC0() = 0;                        // +0xC0
    virtual void P19() = 0;
    virtual void P1A() = 0; virtual void P1B() = 0; virtual void P1C() = 0; virtual void P1D() = 0;
    virtual void P1E() = 0; virtual void P1F() = 0; virtual void P20() = 0; virtual void P21() = 0;
    virtual void P22() = 0; virtual void P23() = 0; virtual void P24() = 0; virtual void P25() = 0;
    virtual void P26() = 0; virtual void P27() = 0; virtual void P28() = 0; virtual void P29() = 0;
    virtual void ApplyOffset150(const Vector* pPosOff, const Vector* pAngOff) = 0; // +0x150
};

struct IAnimPhysMgr
{
    virtual void M00() = 0; virtual void M01() = 0; virtual void M02() = 0; virtual void M03() = 0;
    virtual void Destroy20(void* pObj) = 0;            // +0x20
};

struct IAnimEntityVTable
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual const Vector* GetAbsOrigin() = 0;          // +0x40
    virtual const Vector* GetAbsAngles() = 0;          // +0x48
    virtual void V0A() = 0; virtual void V0B() = 0; virtual void V0C() = 0; virtual void V0D() = 0;
    virtual void V0E() = 0; virtual void V0F() = 0;
    virtual void* GetScriptDesc80() = 0;               // +0x80 (slot 16)
    virtual void V11() = 0;
    virtual void V12() = 0; virtual void V13() = 0; virtual void V14() = 0; virtual void V15() = 0;
    virtual void V16() = 0; virtual void V17() = 0; virtual void V18() = 0; virtual void V19() = 0;
    virtual void OnPostSpawnD0() = 0;                  // +0xD0 (slot 26)
    virtual void V1B() = 0;
    virtual void OnParseDoneE0() = 0;                  // +0xE0 (slot 28)
    virtual void SetKeyValueE8(const char* pszKey, const char* pszVal) = 0; // +0xE8 (slot 29)
    virtual bool GetKeyValueF0(const char* pszKey, char* pszOut, s32 nMaxLen) = 0; // +0xF0 (slot 30)
    virtual void V1F() = 0;
    virtual void InitClientEntity100(s32 nEntNum, s32 nSerial, u8 bFlag) = 0; // +0x100 (slot 32)
    virtual void V21() = 0;
    virtual AnimBaseEntity* GetBaseAnimating110() = 0; // +0x110 (slot 34)
    virtual void V23() = 0;
    virtual AnimBaseEntity* GetOverlayTarget120() = 0; // +0x120 (slot 36)
    virtual void V25() = 0;
    virtual void V26() = 0;
    virtual bool IsSpecial138() = 0;                   // +0x138 (slot 39)
    virtual bool IsSpecial140() = 0;                   // +0x140 (slot 40)
    virtual void V29() = 0;
    virtual void V2A() = 0; virtual void V2B() = 0; virtual void V2C() = 0; virtual void V2D() = 0;
    virtual void V2E() = 0; virtual void V2F() = 0; virtual void V30() = 0; virtual void V31() = 0;
    virtual void V32() = 0; virtual void V33() = 0; virtual void V34() = 0; virtual void V35() = 0;
    virtual AnimBaseEntity* GetOwner1B0() = 0;         // +0x1B0 (slot 54)
    virtual void V37() = 0; virtual void V38() = 0; virtual void V39() = 0;
    virtual void V3A() = 0; virtual void V3B() = 0; virtual void V3C() = 0; virtual void V3D() = 0;
    virtual void V3E() = 0;
    virtual void OnModelReset1F8(u8 bFlag) = 0;        // +0x1F8 (slot 63)
    virtual void DestroyPhysics200() = 0;              // +0x200 (slot 64)
    virtual void V41() = 0;
    virtual void V42() = 0;
    virtual s32 GetPhysObjects218(IAnimPhysObj** ppOut, s32 nMax) = 0; // +0x218 (slot 67)
    virtual bool IsParentFlagSet() = 0;                // +0x220 (slot 68)
    virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0; virtual void V48() = 0;
    virtual void V49() = 0; virtual void V4A() = 0;
    virtual void OnNewModelDone258() = 0;              // +0x258 (slot 75)
    virtual void V4C() = 0;
    virtual void V4D() = 0;
    virtual const Vector* GetEyePos270(Vector* pOut) = 0; // +0x270 (slot 78)
    virtual void V4F() = 0; virtual void V50() = 0;
    virtual void V51() = 0;
    virtual u32 GetSolidFlags290() = 0;                // +0x290 (slot 82)
    virtual bool GetAttachmentPos298(s32 nAttach, Vector* pOut) = 0; // +0x298 (slot 83)
    virtual void V54() = 0;
    virtual void V55() = 0; virtual void V56() = 0; virtual void V57() = 0; virtual void V58() = 0;
    virtual void V59() = 0; virtual void V5A() = 0; virtual void V5B() = 0; virtual void V5C() = 0;
    virtual void V5D() = 0; virtual void V5E() = 0; virtual void V5F() = 0; virtual void V60() = 0;
    virtual void V61() = 0; virtual void V62() = 0; virtual void V63() = 0; virtual void V64() = 0;
    virtual void OnStateChanged328() = 0;              // +0x328 (slot 101)
    virtual void V66() = 0; virtual void V67() = 0; virtual void V68() = 0; virtual void V69() = 0;
    virtual void V6A() = 0; virtual void V6B() = 0; virtual void V6C() = 0; virtual void V6D() = 0;
    virtual void V6E() = 0; virtual void V6F() = 0; virtual void V70() = 0; virtual void V71() = 0;
    virtual void V72() = 0; virtual void V73() = 0;
    virtual void SetPlaybackOffset3A0(f32 flVal) = 0;  // +0x3A0 (slot 116)
    virtual void V75() = 0;
    virtual void V76() = 0; virtual void V77() = 0;
    virtual bool IsClientCreated3C0() = 0;             // +0x3C0 (slot 120)
    virtual bool IsClientHighlight3C8() = 0;           // +0x3C8 (slot 121)
    virtual void V7A() = 0; virtual void V7B() = 0; virtual void V7C() = 0;
    virtual void V7D() = 0; virtual void V7E() = 0; virtual void V7F() = 0; virtual void V80() = 0;
    virtual void V81() = 0; virtual void V82() = 0; virtual void V83() = 0; virtual void V84() = 0;
    virtual void V85() = 0;
    virtual void DispatchImpact430(void* pHitEnt, void* a3, void* a4, void* a5, u16 a6, s32 a7, s32 a8, s32 a9, void* a10, s64 a11) = 0; // +0x430 (slot 134)
    virtual void V87() = 0; virtual void V88() = 0;
    virtual void V89() = 0;
    virtual const char* GetClassname450() = 0;         // +0x450 (slot 138)
    virtual void V8B() = 0; virtual void V8C() = 0;
    virtual void V8D() = 0; virtual void V8E() = 0; virtual void V8F() = 0; virtual void V90() = 0;
    virtual void V91() = 0; virtual void V92() = 0; virtual void V93() = 0; virtual void V94() = 0;
    virtual void V95() = 0; virtual void V96() = 0;
    virtual bool IsPlayer4B8() = 0;                    // +0x4B8 (slot 151)
    virtual bool NotifyTarget4C0() = 0;                // +0x4C0 (slot 152)
    virtual void V99() = 0; virtual void V9A() = 0;
    virtual bool Check4D8() = 0;                       // +0x4D8 (slot 155)
    virtual void V9C() = 0; virtual void V9D() = 0; virtual void V9E() = 0; virtual void V9F() = 0;
    virtual void VA0() = 0; virtual void VA1() = 0; virtual void VA2() = 0; virtual void VA3() = 0;
    virtual void VA4() = 0; virtual void VA5() = 0; virtual void VA6() = 0; virtual void VA7() = 0;
    virtual void VA8() = 0;
    virtual AnimBaseEntity* GetOwnerTarget548() = 0;   // +0x548 (slot 169)
    virtual void* OnFlagsChanged550() = 0;             // +0x550 (slot 170)
    virtual void VAB() = 0;
    virtual void VAC() = 0; virtual void VAD() = 0; virtual void VAE() = 0; virtual void VAF() = 0;
    virtual void VB0() = 0; virtual void VB1() = 0;
    virtual void* GetVehicle590() = 0;                 // +0x590 (slot 178)
    virtual bool IsNPC598() = 0;                       // +0x598 (slot 179)
    virtual void VB4() = 0; virtual void VB5() = 0; virtual void VB6() = 0; virtual void VB7() = 0;
    virtual void VB8() = 0; virtual void VB9() = 0;
    virtual AnimBaseEntity* GetActiveWeapon5D0() = 0;  // +0x5D0 (slot 186)
    virtual void VBB() = 0;
    virtual void VBC() = 0; virtual void VBD() = 0;
    virtual bool IsLooping5F0() = 0;                   // +0x5F0 (slot 190)
    virtual void VBF() = 0;
    virtual void VC0() = 0;
    virtual void* GetModData608() = 0;                 // +0x608 (slot 193)
    virtual void VC2() = 0; virtual void VC3() = 0;
    virtual bool IsActiveOwner620() = 0;               // +0x620 (slot 196)
    virtual void VC5() = 0; virtual void VC6() = 0; virtual void VC7() = 0; virtual void VC8() = 0;
    virtual const Vector* GetEyeAngles648(Vector* pOut) = 0; // +0x648 (slot 201)
    virtual void VCA() = 0; virtual void VCB() = 0; virtual void VCC() = 0; virtual void VCD() = 0;
    virtual f32 GetGrenadeSpeed670() = 0;              // +0x670 (slot 206)
    virtual void VCF() = 0; virtual void VD0() = 0; virtual void VD1() = 0;
    virtual void VD2() = 0; virtual void VD3() = 0; virtual void VD4() = 0; virtual void VD5() = 0;
    virtual void VD6() = 0; virtual void VD7() = 0; virtual void VD8() = 0; virtual void VD9() = 0;
    virtual void VDA() = 0; virtual void VDB() = 0; virtual void VDC() = 0; virtual void VDD() = 0;
    virtual void VDE() = 0; virtual void VDF() = 0; virtual void VE0() = 0; virtual void VE1() = 0;
    virtual void VE2() = 0; virtual void VE3() = 0; virtual void VE4() = 0; virtual void VE5() = 0;
    virtual void VE6() = 0; virtual void VE7() = 0; virtual void VE8() = 0; virtual void VE9() = 0;
    virtual void VEA() = 0; virtual void VEB() = 0; virtual void VEC() = 0; virtual void VED() = 0;
    virtual void VEE() = 0; virtual void VEF() = 0; virtual void VF0() = 0; virtual void VF1() = 0;
    virtual void VF2() = 0;
    virtual void OnAnimFinished798(AnimCStudioHdr* pWrap, s32 nSeq, f32 flCycle) = 0; // +0x798 (slot 243)
    virtual void VF4() = 0; virtual void VF5() = 0; virtual void VF6() = 0; virtual void VF7() = 0;
    virtual void VF8() = 0; virtual void VF9() = 0;
    virtual void ClearDelayedEvents7D0() = 0;          // +0x7D0 (slot 250)
    virtual void HandleAnimEvent7D8(s32 nEvent, const char* pszOptions) = 0; // +0x7D8 (slot 251)
    virtual void OnSeqStarted7E0(s32 nSeq) = 0;        // +0x7E0 (slot 252)
    virtual void VFD() = 0; virtual void VFE() = 0; virtual void VFF() = 0;
    virtual void V100() = 0; virtual void V101() = 0; virtual void V102() = 0;
    virtual void SwitchWeapon818(s32 nSlot, AnimBaseEntity* pWep) = 0; // +0x818 (slot 259)
    virtual bool CanSwitchWeapon820(AnimBaseEntity* pWep, s32 nFlag) = 0; // +0x820 (slot 260)
    virtual bool ShouldRecordSwitch828(s32 nSlot) = 0; // +0x828 (slot 261)
    virtual void V106() = 0; virtual void V107() = 0;
    virtual void OnWeaponEquipped840(u32 nSlot, AnimBaseEntity* pOld, AnimBaseEntity* pNew) = 0; // +0x840 (slot 264)
    virtual AnimWeaponInv* GetWeaponInventoryA() = 0;  // +0x848 (slot 265)
    virtual AnimWeaponInv* GetWeaponInventory850() = 0;// +0x850 (slot 266)
};

struct AnimCollisionProp
{
    u64 m_pVTable00;              // +0x00
    AnimBaseEntity* m_pOuter08;   // +0x08
    Vector m_vecMins10;           // +0x10
    Vector m_vecMaxs1C;           // +0x1C
    u32 m_nSolidFlags28;          // +0x28
    u8 m_nSolidType2C;            // +0x2C
    u8 m_Pad2D[0x0A];
    u8 m_bSurroundingDirty37;     // +0x37
    u8 m_Pad38[0x06];
    u16 m_wPartitionHandle3E;     // +0x3E
    u8 m_Pad40[0x20];
    Vector m_vecSurroundMin60;    // +0x60
    Vector m_vecSurroundMax6C;    // +0x6C

    DECOMP_NOINLINE Vector GetCollisionAngles();
};
static_assert(__builtin_offsetof(AnimCollisionProp, m_bSurroundingDirty37) == 0x37, "m_bSurroundingDirty37");
static_assert(__builtin_offsetof(AnimCollisionProp, m_vecSurroundMin60) == 0x60, "m_vecSurroundMin60");
static_assert(__builtin_offsetof(AnimCollisionProp, m_vecSurroundMax6C) == 0x6C, "m_vecSurroundMax6C");

struct AnimBaseEntity
{
    void* m_pVTable00;            // +0x00
    u32 m_hRef08;                 // +0x08
    u32 m_nPad0C;
    void* m_pVt10;                // +0x10
    void* m_pVt18;                // +0x18
    void* m_pVt20;                // +0x20
    void* m_pVt28;                // +0x28
    u64 m_nPad30;
    s32 m_nEntIndex38;            // +0x38
    u8 m_Pad3C[0x1C];
    u32 m_nEntFlags58;            // +0x58
    u8 m_Pad5C[0x24];
    void* m_pScriptInst80;        // +0x80
    void* m_pScriptKey88;         // +0x88
    u8 m_bHasScriptScope90;       // +0x90
    u8 m_Pad91[0x17];
    s16 m_wModelIndexA8;          // +0xA8
    u8 m_PadAA[0x0E];
    Vector m_vecEyeOffsetB8;      // +0xB8
    f32 m_flCycleC4;              // +0xC4
    u8 m_PadC8[0x50];
    u32 m_hMoveParent118;         // +0x118
    u8 m_Pad11C[0x0C];
    Vector m_vecLocalVel128;      // +0x128
    u8 m_Pad134[0x0C];
    Vector m_vecAbsOrigin140;     // +0x140
    Vector m_vecAbsAngles14C;     // +0x14C
    u8 m_Pad158[0x44];
    f32 m_flUpdateTime19C;        // +0x19C
    u8 m_Pad1A0[0x18];
    Vector m_HighlightColors1B8[16]; // +0x1B8
    u8 m_Pad278[0x58];
    u64 m_nHighlightCache2D0;     // +0x2D0
    u64 m_nHighlightCache2D8;     // +0x2D8
    u64 m_nHighlightCache2E0;     // +0x2E0
    u32 m_nPad2E8;
    s32 m_nHighlightTime2EC;      // +0x2EC
    u8 m_Pad2F0[0x20];
    u32 m_nCurHighlightCtx310;    // +0x310
    u8 m_Pad314[0xC8];
    u32 m_hOwner3DC;              // +0x3DC
    u8 m_Pad3E0[0x0C];
    u32 m_nDormantFlags3EC;       // +0x3EC
    u8 m_Pad3F0[0x4C];
    u32 m_hOwner43C;              // +0x43C
    u8 m_Pad440[0x11];
    u8 m_nSolidType451;           // +0x451
    u8 m_nMoveType452;            // +0x452
    u8 m_nMoveCollide453;         // +0x453
    u32 m_nPad454;
    AnimCollisionProp m_ColProp458; // +0x458..0x4CF
    u8 m_Pad4D0[0x10];
    u8 m_bOwnerHidden4E0;         // +0x4E0
    u8 m_Pad4E1[0x3F];
    u8 m_bClientOnly520;          // +0x520
    char m_szName521[0x18F];      // +0x521
    void* m_pUsePromptA6B0;       // +0x6B0
    void* m_pUsePromptB6B8;       // +0x6B8
    u8 m_Pad6C0[0x40];
    AnimThinkFn24 m_ThinkMain700; // +0x700
    u8 m_ThinkData718[0x18];      // +0x718
    u8 m_bTimeDisabled730;        // +0x730
    u8 m_Pad731[0x03];
    u32 m_hNetEnt734;             // +0x734
    u8 m_Pad738[0x0A];
    u16 m_wEntSlot742;            // +0x742
    u8 m_Pad744[0x34];
    IAnimPhysObj* m_pPhysObj778;  // +0x778
    u64 m_nPad780;
    AnimNamedEntry48* m_pEntries788; // +0x788
    u8 m_Pad790[0x10];
    s32 m_nEntryCount7A0;         // +0x7A0
    u8 m_Pad7A4[0x48];
    s32 m_nParentAttachType7EC;   // +0x7EC
    s32 m_nParentAttachIdx7F0;    // +0x7F0
    s32 m_nParentAttachAlt7F4;    // +0x7F4
    u8 m_Pad7F8[0x78];
    AnimMatrix3x4 m_matRgfl870;   // +0x870
    u8 m_Pad8A0[0x140];
    u32 m_nRealmHeadA9E0;         // +0x9E0
    u32 m_nRealmHeadB9E4;         // +0x9E4
    u64 m_nRealmMask9E8;          // +0x9E8
    u8 m_Pad9F0[0x38];
    u32 m_nAnimStateFlagsA28;     // +0xA28
    u16 m_wPadA2C;
    u8 m_bAnimActiveA2E;          // +0xA2E
    u8 m_bAnimSubA2F;             // +0xA2F
    u8 m_bAnimSubA30;             // +0xA30
    u8 m_PadA31[0xEB];
    u8 m_bAnimDoneB1C;            // +0xB1C
    u8 m_PadB1D[0x03];
    s32 m_nParentedFlagB20;       // +0xB20
    u8 m_PadB24[0x64];
    void* m_pPickupDataB88;       // +0xB88
    u8 m_PadB90[0x30];
    u8 m_PoseStateBC0[0x284];     // +0xBC0
    s32 m_nSequenceE44;           // +0xE44
    u8 m_PadE48[0x08];
    s32 m_nBodyE50;               // +0xE50
    u8 m_PadE54[0x08];
    s32 m_nAnimParityE5C;         // +0xE5C
    u8 m_PadE60[0x88];
    u8 m_bSuppressNotifyEE8;      // +0xEE8
    u8 m_PadEE9[0x17];
    u8 m_bAnimPlayingF00;         // +0xF00
    u8 m_PadF01[0x08];
    u8 m_bAnimPausedF09;          // +0xF09
    u8 m_PadF0A[0x0E];
    f32 m_flAnimEndTimeF18;       // +0xF18
    union
    {
        s32 m_nPrevCycleBitsF1C;  // +0xF1C
        f32 m_flPrevCycleF1C;     // +0xF1C
    };
    f32 m_flPlaybackRateF20;      // +0xF20
    u8 m_PadF24[0x08];
    s32 m_nSeqF2C;                // +0xF2C
    u8 m_PadF30[0x111];
    u8 m_bPickupFlag1041;         // +0x1041
    u8 m_Pad1042[0x9E];
    AnimCStudioHdr* m_pStudioHdr10E0; // +0x10E0
    u8 m_Pad10E8[0x10];
    s32 m_nLockAttach10F8;        // +0x10F8
    s32 m_nChestAttach10FC;       // +0x10FC
    s32 m_nCachedLockModel1100;   // +0x1100
    u8 m_Pad1104[0xD4];
    AnimActSrc* m_pSrcList11D8[8];// +0x11D8
    s32 m_nSrcCount1218;          // +0x1218
    u32 m_nPad121C;
    void* m_pActList1220[16];     // +0x1220
    s32 m_nActCount12A0;          // +0x12A0
    u8 m_bListBuilt12A4;          // +0x12A4
    u8 m_Pad12A5[0x5B];
    u32 m_hWeaponOwner1300;       // +0x1300
    u32 m_nPad1304;
    AnimLayerSlot24 m_AnimLayers1308[9]; // +0x1308..0x13DF
    u8 m_Pad13E0[0x0C];
    f32 m_flDoorAngle13EC;        // +0x13EC
    f32 m_flDoorTime13F0;         // +0x13F0
    u8 m_Pad13F4[0x3C];
    s32 m_nModType1430;           // +0x1430
    u8 m_Pad1434[0x44];
    f32 m_flLayerCycle1478[9];    // +0x1478
    u8 m_Pad149C[0x1D4];
    u8 m_bUseViewModelSpace1670;  // +0x1670
    u8 m_Pad1671[0x37];
    f32 m_flNextTime16A8;         // +0x16A8
    u8 m_Pad16AC[0x1C];
    u32 m_hViewOwner16C8;         // +0x16C8
    u8 m_Pad16CC[0x0C];
    u32 m_hViewOwner16D8;         // +0x16D8
    u8 m_Pad16DC[0x1C];
    s32 m_nDamageBase16F8;        // +0x16F8
    s32 m_nDamageArmor16FC;       // +0x16FC
    s32 m_nNpcDamageBase1700;     // +0x1700
    s32 m_nNpcDamageArmor1704;    // +0x1704
    u8 m_Pad1708[0x88];
    f32 m_flRangeStart1790;       // +0x1790
    f32 m_flRangeEnd1794;         // +0x1794
    u8 m_Pad1798[0x29C];
    s32 m_nNpcClass1A34;          // +0x1A34
    u8 m_Pad1A38[0x89];
    u8 m_bInTransition1AC1;       // +0x1AC1
    u16 m_wPad1AC2;
    u32 m_hViewWep1AC4;           // +0x1AC4
    s32 m_nSlotMapA1AC8[2];       // +0x1AC8
    s32 m_nSlotMapB1AD0[2];       // +0x1AD0
    u8 m_Pad1AD8[0x530];
    f32 m_flOwnerExpire2008;      // +0x2008
    u8 m_Pad200C[0x484];
    u8 m_bHasOwnerExpire2490;     // +0x2490
    u8 m_Pad2491[0x3F];
    f32 m_flBaseTime24D0;         // +0x24D0
    u8 m_Pad24D4[0x318];
    s32 m_nWeaponMode27EC;        // +0x27EC
    u8 m_Pad27F0[0xB8];
    f32 m_flFallbackDamage28A8;   // +0x28A8
    u32 m_hAltOwner28AC;          // +0x28AC
    u8 m_Pad28B0[0x128];
    u16 m_wWeaponIdx29D8;         // +0x29D8

    DECOMP_NOINLINE Vector GetAbsOriginCopy();
    DECOMP_NOINLINE Vector GetWorldSpaceSize();
    DECOMP_NOINLINE Vector GetHighlightColor(u32 nCtx, u32 nSlot);
    DECOMP_NOINLINE Vector GetBeamMidpoint();
    DECOMP_NOINLINE Vector LocalToEyeWorld(const Vector* pBase, const Vector* pOff);
};
static_assert(__builtin_offsetof(AnimBaseEntity, m_nEntIndex38) == 0x38, "m_nEntIndex38");
static_assert(__builtin_offsetof(AnimBaseEntity, m_wModelIndexA8) == 0xA8, "m_wModelIndexA8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nHighlightCache2D0) == 0x2D0, "m_nHighlightCache2D0");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nHighlightTime2EC) == 0x2EC, "m_nHighlightTime2EC");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nCurHighlightCtx310) == 0x310, "m_nCurHighlightCtx310");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nSolidType451) == 0x451, "m_nSolidType451");
static_assert(__builtin_offsetof(AnimBaseEntity, m_wEntSlot742) == 0x742, "m_wEntSlot742");
static_assert(__builtin_offsetof(AnimBaseEntity, m_pEntries788) == 0x788, "m_pEntries788");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nEntryCount7A0) == 0x7A0, "m_nEntryCount7A0");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nLockAttach10F8) == 0x10F8, "m_nLockAttach10F8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_pSrcList11D8) == 0x11D8, "m_pSrcList11D8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nActCount12A0) == 0x12A0, "m_nActCount12A0");
static_assert(__builtin_offsetof(AnimBaseEntity, m_bUseViewModelSpace1670) == 0x1670, "m_bUseViewModelSpace1670");
static_assert(__builtin_offsetof(AnimBaseEntity, m_hViewOwner16C8) == 0x16C8, "m_hViewOwner16C8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nNpcClass1A34) == 0x1A34, "m_nNpcClass1A34");
static_assert(__builtin_offsetof(AnimBaseEntity, m_flCycleC4) == 0xC4, "m_flCycleC4");
static_assert(__builtin_offsetof(AnimBaseEntity, m_ColProp458) == 0x458, "m_ColProp458");
static_assert(__builtin_offsetof(AnimBaseEntity, m_bOwnerHidden4E0) == 0x4E0, "m_bOwnerHidden4E0");
static_assert(__builtin_offsetof(AnimBaseEntity, m_bTimeDisabled730) == 0x730, "m_bTimeDisabled730");
static_assert(__builtin_offsetof(AnimBaseEntity, m_pPhysObj778) == 0x778, "m_pPhysObj778");
static_assert(__builtin_offsetof(AnimBaseEntity, m_matRgfl870) == 0x870, "m_matRgfl870");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nRealmMask9E8) == 0x9E8, "m_nRealmMask9E8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_bAnimActiveA2E) == 0xA2E, "m_bAnimActiveA2E");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nBodyE50) == 0xE50, "m_nBodyE50");
static_assert(__builtin_offsetof(AnimBaseEntity, m_bSuppressNotifyEE8) == 0xEE8, "m_bSuppressNotifyEE8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_flAnimEndTimeF18) == 0xF18, "m_flAnimEndTimeF18");
static_assert(__builtin_offsetof(AnimBaseEntity, m_pStudioHdr10E0) == 0x10E0, "m_pStudioHdr10E0");
static_assert(__builtin_offsetof(AnimBaseEntity, m_AnimLayers1308) == 0x1308, "m_AnimLayers1308");
static_assert(__builtin_offsetof(AnimBaseEntity, m_flDoorAngle13EC) == 0x13EC, "m_flDoorAngle13EC");
static_assert(__builtin_offsetof(AnimBaseEntity, m_flLayerCycle1478) == 0x1478, "m_flLayerCycle1478");
static_assert(__builtin_offsetof(AnimBaseEntity, m_flNextTime16A8) == 0x16A8, "m_flNextTime16A8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_nDamageBase16F8) == 0x16F8, "m_nDamageBase16F8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_flRangeStart1790) == 0x1790, "m_flRangeStart1790");
static_assert(__builtin_offsetof(AnimBaseEntity, m_hViewWep1AC4) == 0x1AC4, "m_hViewWep1AC4");
static_assert(__builtin_offsetof(AnimBaseEntity, m_flFallbackDamage28A8) == 0x28A8, "m_flFallbackDamage28A8");
static_assert(__builtin_offsetof(AnimBaseEntity, m_wWeaponIdx29D8) == 0x29D8, "m_wWeaponIdx29D8");

struct AnimDoorView
{
    u8 m_Pad00[0x1330];
    void* m_pWeaponData1330;      // +0x1330
    u8 m_Pad1338[0x4C];
    u8 m_bDoorLocked1384;         // +0x1384
    u8 m_Pad1385[0x03];
    u32 m_hDoorPartner1388;       // +0x1388
};

struct AnimCharSlotView
{
    u8 m_Pad00[0x1700];
    u8 m_nNormalMap1700[2];       // +0x1700
    u8 m_Pad1702[0x14];
    u8 m_nOffhandMap1716[3];      // +0x1716
    u8 m_bOffhandFlag1719[3];     // +0x1719
};

struct AnimPickupList
{
    void* m_pVTable00;            // +0x00
    u8 m_Pad08[0x10];
    void* m_pMemory18;            // +0x18
    u64 m_nCount20;               // +0x20
    s64 m_nAlloc28;               // +0x28
};

extern "C"
{
    extern AnimEntSlot32 g_ClientEntList_141F33F58[];
    extern AnimGlobalVars* g_pClientGlobals_14171F448;
    extern AnimWeaponTableEntry* g_pWeaponInfoTable_142327DE8;
    extern AnimConVarFloat* g_pConVarCycleTol;
    extern IAnimPhysMgr* g_pPhysMgr_14D4D96F0;
    extern AnimPhysQueue* g_pPhysQueue_1417242E8;
    extern u8 g_bPhysDeferA_14D4DD016;
    extern u8 g_bPhysDeferB_14D4DD017;
    extern u8 g_PhysDeferList_1657152A8[8];
    extern u8 g_DoorStringPool_1647CCF48[8];
    extern Vector g_vecAnimZero_167215070;
    extern Vector g_vecAnimZeroOrig_167215060;
    extern void* g_pAnimFinishCallback;
    extern void* g_pAnimScriptVM;
    extern IAnimMemAlloc* g_pGlobalMemAlloc;
    extern void* g_pVtGrenade00;
    extern void* g_pVtGrenade10;
    extern void* g_pVtGrenade18;
    extern void* g_pVtGrenade20;
    extern void* g_pVtGrenade28;
    extern void* g_pVtViewModel00;
    extern void* g_pVtViewModel10;
    extern void* g_pVtViewModel18;
    extern void* g_pVtViewModel20;
    extern void* g_pVtViewModel28;
    extern void* g_pVtPickupBase;
    extern u8 g_SQEntTypeTag[8];

    extern void DevWarning_8ddb70(const char* pszFmt, ...);
    extern void Anim_UpdateAbsOrigin_140620060(AnimBaseEntity* pThis);
    extern bool Collision_CheckKind_1407F16F0(AnimCollisionProp* pCol);
    extern bool Anim_PropDoor_IsOpen_1407F6B60(AnimBaseEntity* pThis);
    extern void* Anim_InternString_14047BDA0(void* pPool, const char* pszStr);
    extern bool ClientWeapon_CheckFloat1A28_140A5C6F0(AnimBaseEntity* pWep);
    extern s32 FindHandleIn16B8_7d0800(AnimBaseEntity* pOwner, AnimBaseEntity* pWep);
    extern void Anim_MarkDirty7D7E40_1407D7E40(AnimBaseEntity* pThis, s32 nFlags);
    extern void Anim_FreePhysNow_140A87DA0(IAnimPhysObj* pPhys);
    extern void AppendPhysicsPointer_140AA6BA0(void* pList, IAnimPhysObj** ppPhys);
    extern void Anim_SetParentInternal_14061AE90(AnimBaseEntity* pThis, AnimBaseEntity* pParent, u8 bFlag, s32 nAttach);
    extern void Bounds_SetMinMax_14061F1A0(AnimBaseEntity* pThis, const Vector* pOrig, const Vector* pAng);
    extern void* CParticleSystemMgr_GetPrecachedDef_140b1afc0(AnimBaseEntity* pEnt, s32 nIdx);
    extern void Anim_LockStudioHdr_1407CA870(AnimBaseEntity* pThis);
    extern void Anim_OnBodyChanged(AnimBaseEntity* pThis);
    extern void* Anim_GetScriptInstance(AnimBaseEntity* pThis);
    extern void Anim_SQCall1055BF0(void* pVM, void* pFn, AnimSQArg16* pArgs, s32 nArgCount, void* pA, void* pB);
    extern const Vector* Anim_Beam_GetEndPos_1407EB410(AnimBaseEntity* pThis);
    extern const Vector* Anim_Beam_GetStartPos_1407EB330(AnimBaseEntity* pThis);
    extern void Anim_ColProp_WorldToLocal(AnimCollisionProp* pCol, const Vector* pWorld, Vector* pLocal);
    extern void Anim_ColProp_LocalToWorld(AnimCollisionProp* pCol, const Vector* pLocal, Vector* pWorld);
    extern void Anim_UpdateRgfl(AnimBaseEntity* pThis);
    extern void Anim_TransformAABB(const AnimMatrix3x4* pMat, const Vector* pMins, const Vector* pMaxs, Vector* pOutMin, Vector* pOutMax);
    extern void Anim_ColProp_ComputeWorldBounds(AnimCollisionProp* pCol, Vector* pOutMin, Vector* pOutMax);
    extern void Anim_AngleVectors(const Vector* pAng, Vector* pFwd, Vector* pRight, Vector* pUp);
    extern void Anim_Beam_Dtor(void* pThis);
    extern void Anim_Grenade_Dtor(void* pThis);
    extern void Anim_ViewModel_Dtor(void* pThis);
    extern IAnimMemAlloc* Anim_CreateGlobalMemAlloc();
    extern void Anim_FreeSizedBlock(void* pMem, u64 nSize);
    extern void Anim_PickupList_Clear(void* pVec);
    extern void Anim_PickupList_BaseDtor(void* pThis);
    extern void Anim_SQNewArray(AnimSQVMStack* pVM, s32 nInitial);
    extern void Anim_SQArrayAppend(AnimSQVMStack* pVM, s32 nSlot);
    extern AnimBaseEntity* Anim_SQGetEntity(AnimBaseEntity* pThis, AnimSQObj16* pObj, void* pTag);
    extern AnimRenderFlag16 g_EntRenderFlags[];
    extern AnimConVarInt* g_pConVarFlags;
    extern AnimPickupTypeInfo g_PickupTypes[];
    extern IAnimModelPrecache* g_pModelPrecache;
    extern IAnimSoundPrecache* g_pSoundPrecache;
    extern IAnimModelInfo* g_pModelInfo;
    extern AnimNpcSettings* g_pNpcSettingsTable;
    extern char g_szKeyValueBuf[0x100];

    extern void Anim_ColProp_MarkDirty_1407F12F0(AnimCollisionProp* pCol);
    extern void Anim_StrNCpy(char* pszDst, const char* pszSrc, s32 nMaxLen);
    extern bool Anim_PropDoor_CheckInternal(AnimBaseEntity* pDoor, void* pArg);
    extern const char* Anim_GetEntityDesc(AnimBaseEntity* pEnt);
    extern const char* C_BaseEntity_GetEntityOrModelName(AnimBaseEntity* pEnt);
    extern bool Anim_BaseViewModel_GetAttachment(AnimBaseEntity* pThis, s32 nAttach, AnimMatrix3x4* pMat);
    extern void Anim_TransformViewPos(void* pCtx, Vector* pPos, s32 nFlag);
    extern s32 Anim_FindBodygroupPart(AnimCStudioHdr* pHdr, s32 nGroup, const char* pszName);
    extern void Anim_SetBodygroupInternal(AnimBaseEntity* pThis, s32 nGroup, s32 nModel);
    extern void Anim_SetModelByIndex(AnimBaseEntity* pThis, s32 nModelIdx);
    extern void Anim_FreeActEntry_14117FCF0(void* pEntry, s32 nSize);
    extern void FormatCount_256(char* pszBuf, const char* pszFmt, ...);
    extern void Anim_AddActivityEntry_1407CD110(AnimBaseEntity* pThis, const char* pszEntry, s32 nFlag);
    extern AnimGlobalCheck34* g_pGlobalCheck34_14D4D9700;
    extern u8 g_EventTable[8];
    extern AnimEventInfo12* g_pEventInfoTable;
    extern AnimConVarInt* g_pConVarBeamDraw;
    extern AnimConVarInt* g_pConVarBeamForce;
    extern u8 g_BeamRenderer[8];
    extern u64 g_nLastDataTableKey;
    extern void* g_pLastDataTableVal;
    extern AnimDataTableHashMap g_DataTableMap;

    extern AnimCStudioHdr* CBaseAnimating_GetModelPtr(AnimBaseEntity* pThis);
    extern f32 ComputeCycle_1407C3970(AnimBaseEntity* pThis, f32 flTime);
    extern bool CheckEntityFlagsA28_7c3310(AnimBaseEntity* pThis);
    extern void Anim_CalcAnimPose_1407C1AD0(AnimBaseEntity* pThis, f32 flCycle, u8 bFlag, f32 flCurTime, Vector* pOutPos, Vector* pOutAng);
    extern void Anim_SetLocalOrigin_14061E9A0(AnimBaseEntity* pThis, const Vector* pOrigin);
    extern void Anim_SetLocalAngles_14061ECA0(AnimBaseEntity* pThis, const Vector* pAngles);
    extern s32 BaseAnimating_LookupActivityByName(AnimBaseEntity* pThis, const char* pszName);
    extern void Anim_StartSequence_1407C3650(AnimBaseEntity* pThis, s32 nSeq, f32 flBlend, u8 bLoop);
    extern s32 StudioModel_GetEntryField0C_140B416E0(AnimCStudioHdr* pHdr, s32 nSeq);
    extern s32 Anim_LookupEventIndex(void* pTable, const char* pszName);
    extern s32 Anim_NextSeqEvent(AnimCStudioHdr* pHdr, s32 nSeq, AnimSeqEvent* pOut, f32 flStart, f32 flEnd, s32 nCursor);
    extern s32 Anim_StrICmp(const char* a, const char* b);
    extern void Anim_SetSeqInternal(AnimBaseEntity* pThis, s32 nSeq);
    extern void Anim_ResetPoseState(void* pState);
    extern void Anim_ResetLayer(AnimBaseEntity* pTarget, s32 nLayer);
    extern AnimBaseEntity* GetValidHandle_867ba0(void* pCtx, s32 nArg);
    extern bool Anim_IsWeaponBlocked_1407CF1D0(AnimWeaponInv* pInv, AnimBaseEntity* pWep);
    extern AnimBaseEntity* Anim_GetActiveWep(AnimBaseEntity* pThis, s32 nSlot);
    extern bool Anim_InvHasWep(AnimWeaponInv* pInv, AnimBaseEntity* pWep);
    extern void Anim_SetActiveOffhand(AnimBaseEntity* pThis, s32 nSlot, AnimBaseEntity* pWep);
    extern u8 Anim_CheckRecentlyUpdated(AnimBaseEntity* pEnt);
    extern s32 Anim_GetSequenceActivity(AnimCStudioHdr* pHdr, s32 nSeq);
    extern void Anim_SetAbsOrigin_14061EF30(AnimBaseEntity* pThis, const Vector* pOrigin);
    extern void Anim_SQTypeToStr(AnimSQVMStack* pVM, AnimSQObj16* pObj, AnimSQObj16* pOut);
    extern void Anim_SQThrowError(AnimSQVMStack* pVM, const char* pszFmt, const char* pszExpected, const char* pszGot);
    extern u8 g_bViewModelAnimEnabled;
    extern u8 g_bRealmListReady;
    extern AnimRealmMgr* g_pRealmMgr;

    extern void Anim_OnWeaponDeactivate(AnimBaseEntity* pThis, AnimBaseEntity* pWep);
    extern bool Anim_WeaponIsDeployed(AnimBaseEntity* pWep);
    extern bool Anim_WeaponDeploy(AnimBaseEntity* pWep, u8 bFast);
    extern bool Anim_WeaponHolster(AnimBaseEntity* pWep, s32 nZero);
    extern void Anim_UpdateSecondarySlot(AnimBaseEntity* pThis, AnimBaseEntity* pWep);
    extern u8 Anim_GetWeaponSlot(AnimWeaponInv* pInv, AnimBaseEntity* pWep);
    extern s32 Anim_GetWeaponSlotFromEnt(AnimBaseEntity* pThis, AnimBaseEntity* pWep);
    extern bool Anim_WeaponHasAmmo(AnimBaseEntity* pWep);
    extern s32 Anim_GetWeaponAltAct(AnimBaseEntity* pWep, s32 nAct);
    extern s32 Anim_GetWeaponAct(AnimBaseEntity* pWep, s32 nAct);
    extern s32 Anim_SelectWeightedSequence(AnimBaseEntity* pThis, s32 nAct, void* pParam, s32 nFlag);
    extern s32 Anim_TransitionSeq(AnimBaseEntity* pThis, s32 nCurSeq, s32 nNewSeq);
    extern void Anim_ResetSequence7C4D20(AnimBaseEntity* pThis, s32 nSeq);
    extern void Anim_SQInitArray(void* pVM, AnimSQHandleResult* pOut, u8 bFlag);
    extern void Anim_SQPushToArray(void* pVM, void* pArr, AnimSQArg16* pArg);
    extern bool Anim_IsValidOrigin(const Vector* pOrig);
    extern bool Anim_PickupCheck1(AnimBaseEntity* pThis);
    extern void Anim_PickupUpdate(void* pData, void* pArg);
    extern void Anim_PickupPostUpdate(AnimBaseEntity* pThis);
    extern bool Anim_PickupCheck2(AnimBaseEntity* pThis);
    extern void Anim_PickupFallback(AnimBaseEntity* pThis, void* pArg);

    // Batch 10 externs
    extern Vector g_vecAnimRefDefaultPos;
    extern f32 g_qAnimRefDefaultRot[4];
    extern Vector g_vecBeamEndPos;
    extern AnimConVarInt* g_pConVarWepSkip;

    extern void Anim_SetLayerWeight7BFCF0(AnimLayerSlot24* pSlot, f32 flWeight);
    extern bool Anim_StudioHdrValid33D9C0(AnimCStudioHdr* pHdr);
    extern f32 Anim_AdvanceCycleB42080(f32 flCurTime, f32 flPrevCycle, f32 flStartTime, f32 flRate, AnimCStudioHdr* pHdr, s32 nSeq, f32* pPoseParams, u8* pbWrapped);
    extern f32 Anim_GetMaxCycle7C3D70(void* pThis, AnimCStudioHdr* pHdr, s32 nSeq);
    extern f32 Anim_GetSeqDuration5F99D0(void* pThis, AnimCStudioHdr* pHdr, s32 nSeq);
    extern void* Anim_GetModBodyGroupsA3CEA0(void* pMod);
    extern void Anim_ApplyBodyGroupEntry7E2D10(AnimBaseEntity* pVM, AnimBaseEntity* pWep, const char* pszName, s32 nVal);
    extern s32 Anim_FindBodygroupByName7CABC0(AnimBaseEntity* pEnt, const char* pszName);
    extern void Anim_SetBodygroup7CAC60(AnimBaseEntity* pEnt, s32 nGroup, s32 nVal);
    extern bool Anim_Weapon_IsCat1_7D48A0(AnimBaseEntity* pWep);
    extern bool Anim_Weapon_IsCat2_7D48E0(AnimBaseEntity* pWep);
    extern void Anim_PlayerNotifyWepSwitch6814B0(void* pThis, s32 nType, s32 nEvent);
    extern bool Anim_InitHitboxCache7C3FB0(void* pAcc);
    extern AnimMatrix3x4* Anim_GetBoneMatrix7C3E40(void* pAcc, s32 nBone);
    extern void Anim_CalcHitboxCenterB41FC0(void* pBox, AnimMatrix3x4* pMat, f32 flScale, Vector* pOut);
    extern void* Anim_GetSeqDesc1D1F80(AnimCStudioHdr* pHdr, s32 nSeq);
    extern void Anim_PrecacheSeqEvents7BF310(void* pDesc);
    extern bool Anim_ShouldFireClientEventB4D4F0(s32 nEventId);
    extern void Anim_ResetScriptedFlags7C31C0(AnimBaseEntity* pThis);
    extern void Anim_GetSeqRefPose7C2BF0(AnimBaseEntity* pThis, s32 nSeq, f32 flCycle, Vector* pPos, void* pQuat, void* pMat);
    extern void Anim_AnglesToQuat42EB10(const Vector* pAng, void* pQuat);
    extern void Anim_PlaySeqInternal7C2F90(AnimBaseEntity* pThis, s32 nSeq, f32 flTime);
    extern void Anim_PlayerUpdateAnim8695E0(void* pPl);
    extern void Anim_WepOffhandFireA44520(void* pWep, s32 a, s32 b);
    extern bool Anim_WepOffhandCheckA5AC80(void* pWep);
    extern void Anim_WepOffhandAltA44E00(void* pWep, u8 bFlag);
    extern void Anim_WepOffhandMode4_A4D620(void* pWep, void* a, void* b);
    extern u8 Anim_PlayerCheck869300(void* pPl);
    extern void Anim_WepOffhandFinish4_A5B180(void* pWep);
    extern void Anim_WepOffhandDeployA43B60(void* pWep, u8 bFast);
    extern void Anim_WepSetStateA43910(AnimBaseEntity* pWep, s32 nState);
    extern bool Anim_WepCheckA3DDB0(AnimBaseEntity* pWep);
    extern void Anim_SwitchBack7CF820_1407CF820(AnimBaseEntity* pThis, s32 nSlot, AnimBaseEntity* pWep, u8 nMode);

    // Batch 11 externs
    extern void (*g_pfnEnterCriticalSection_1412969C0)(void* pCS);
    extern void (*g_pfnLeaveCriticalSection_1412969B0)(void* pCS);
    extern u8 g_ParticleCS_16432BFC8[40];
    extern u8 g_bParticleQueueActive;
    extern AnimConVarInt* g_pConVarParticleQueue;
    extern s32 g_nParticleCmdCount;
    extern s32 g_nParticleMatIdx;
    extern AnimMatrix3x4 g_ParticleMatPool[];
    extern void* g_pParticleTimerCtx;
    extern const char* g_pszDataTableTypeNames[];

    extern void Anim_SQPushBool1061CD0(AnimSQVMStack* pVM, u32 bVal);
    extern void Anim_SetRealmMask7DC660(AnimBaseEntity* pThis, u64 nMask);
    extern void Anim_SetParentScript7D9F90(AnimBaseEntity* pThis, AnimBaseEntity* pParent, u8 bKeepLocal, f32 flBlend, u8 bByIdx, const char* pszAttach, s32 nAttachIdx);
    extern bool Anim_ValidateBodygroup7CA9F0(AnimCStudioHdr* pHdr, s32 nGroup, s32 nVal);
    extern u16 Server_GetInvalidId_140C73030();
    extern u32 Anim_AttachParticleInternal7F9D20(AnimBaseEntity* pEnt, s32 nIdx, s32 nAttachType, s32 nAttachIdx, const Vector* pPos, AnimMatrix3x4* pMat, s32 nA, s32 nB, u8 bFlag);
    extern void Anim_AnglesToMatrix42CFC0(const Vector* pAng, AnimMatrix3x4* pOut);
    extern void* Anim_SQGetDataTable7F1B40(AnimSQVMStack* pVM);
    extern void Anim_RemoveSyncChildAt7CE100(void* pThis, s32 nIdx);
    extern const char* Anim_GetSeqName7C87B0(void* pThis, s32 nSeq);
    extern void Anim_FlushParticleQueue7FB960();
    extern void Anim_ParticleSetDormantB19220(void* pEff, u8 bDormant);
    extern void Anim_ParticleSetAlphaB158F0(void* pEff, f32 flAlpha);
    extern void Anim_ParticleSetCPPos7FB280(u32 hEff, s32 nCP, const Vector* pPos);
    extern void Anim_ParticleSetCPEnt7FB410(u32 hEff, s32 nCP, AnimBaseEntity* pEnt);
    extern void Anim_ParticleSetParam6_B1C6F0(void* pEff, f32 flVal, u8 bFlag);
    extern void Anim_ParticleSetCPVec5A8B20(void* pEff, s32 nCP, const Vector* pVec);
    extern void Anim_ParticleSetCPAttach7FB590(u32 hEff, s32 nCP, AnimBaseEntity* pEnt, s32 nAttachType, s32 nAttachIdx, const Vector* pOff);
    extern void Anim_ParticleSetFlag9_736920(void* pEff, u32 nMask, u8 bFlag, s32 nVal);

    // Batch 12 externs
    extern bool (*g_pfnTryEnterCriticalSection)(void* pCS);
    extern void (*g_pfnLeaveCriticalSection2)(void* pCS);
    extern u8 g_SpatialCS[40];
    extern u8 g_SpatialPartition[8];
    extern Vector g_vecGrenadeMins;
    extern Vector g_vecGrenadeMaxs;
    extern s32 g_nGlobalFrameTick;
    extern volatile long g_nDirtyEntCount;
    extern void* g_DirtyEntList[];

    extern void Anim_ParticleStopB18DF0_140B18DF0(void* pEff, s32 nZeroA, u8 bFlagA, s32 nZeroB, u8 bFlagB);
    extern void Anim_ColProp_SetBounds7EFEA0(AnimCollisionProp* pCol, const Vector* pMins, const Vector* pMaxs);
    extern void Anim_ColProp_CalcWorldAABB7F18B0(void* pCol, Vector* pOutMin);
    extern void Anim_PartitionUpdate2EEA50(void* pPart, u16 wHandle, Vector* pMin, Vector* pMax);
    extern void Anim_EntRecordEvent61C930(AnimBaseEntity* pEnt, const char* pszTag);
    extern f32 Anim_PropDoor_EvalAngle7F4740(AnimBaseEntity* pDoor, f32 flTime, void* a, void* b);
    extern f32 Anim_PropDoor_EvalDelta7F7400(AnimBaseEntity* pDoor, f32 flTime, f32 flAngle);
    extern void Anim_UpdateAbsAngles620060(AnimBaseEntity* pEnt);

    // Batch 13 externs
    extern AnimConVarInt* g_pConVarInterpA;
    extern AnimConVarInt* g_pConVarInterpB;

    extern void Anim_Dtor716530(void* pThis);
    extern void Anim_DtorECCD0(void* pThis);
    extern AnimBaseEntity* Anim_GrenadeGetOwner7E1810(AnimBaseEntity* pEnt);
    // Batch 16 externs
    extern void* g_pScriptVM;
    extern u8 g_bLinksEnabled;
    extern AnimRealmMgr* g_pLinkMgr;
    extern void* g_pBeamVt00;
    extern void* g_pBeamVt10;
    extern void* g_pBeamVt18;
    extern void* g_pBeamVt20;
    extern void* g_pBeamVt28;
    extern volatile long g_nBeamSlotCounter;
    extern volatile long g_nLayerGlobalSeq;
    extern u8 g_ScriptNameCS[40];
    extern s64 g_nScriptNameEntCount;
    extern u8 g_EventDictObj[8];
    extern AnimEventInfo12* g_pEventInfoTable;

    extern void Anim_FreeLayerBlock117FCF0(void* pMem, u64 nSize);
    extern void Anim_BaseEntCtor6161B0(void* pThis);
    extern void Anim_ResetLayer7C1360(AnimBaseEntity* pThis, s32 nLayer);
    extern AnimBaseEntity* Anim_FindReplacementWep7CFAB0(AnimBaseEntity* pThis, s32 nSlot);
    extern bool Anim_WeaponInvHas7CE580(AnimWeaponInv* pInv, AnimBaseEntity* pWep);
    extern bool Anim_WeaponInvIsActive7CF1D0(AnimWeaponInv* pInv, AnimBaseEntity* pWep);
    extern void Anim_EquipWeapon7CE9F0(AnimBaseEntity* pThis, s32 nSlot, AnimBaseEntity* pWep);
    extern void Anim_SetSequence7C9A70(AnimBaseEntity* pThis, s32 nSeq);
    extern void Anim_ResetPoseState898F30(void* pPoseState);
    extern s32 Anim_LookupSeq7C4CB0(AnimBaseEntity* pThis, const char* pszSeq);
    extern const char* Anim_GetDebugName7DBD40(AnimBaseEntity* pThis);
    extern s32 Anim_FindEventNameC95E10(void* pDict, const char* pszName);
    extern s32 Anim_GetNextSeqEvent7BF7A0(AnimCStudioHdr* pHdr, s32 nSeq, AnimSeqEvent* pOut, f32 flStart, f32 flEnd, s32 nStartIdx);
    extern s32 Anim_StrICmp466D30(const char* a, const char* b);
    extern s32 Anim_GetSeqCycleGroupB41F40(AnimCStudioHdr* pHdr, s32 nSeq);
    extern char* Anim_StrNCpy11BD6D0(char* dst, const char* src, u64 n);

    // Batch 17 externs
    extern IAnimPhysObj* Anim_VPhysicsCreate852EC0(AnimBaseEntity* pThis, s32 nModelIdx, const Vector* pOrig, const Vector* pAng, void* pParams);
    extern void Anim_ParticleListSetCP904470(void* pList, s32 nIdx, s32 nCP, AnimBaseEntity* pTarget, s32 nAttachType, s32 nAttachIdx, const Vector* pOff, u64 nZero);
    extern u32 Anim_Rand466C70();
    extern void Anim_Snprintf47CBE0(char* pszBuf, s32 nSize, const char* pszFmt, ...);
    extern void Anim_Error464C60(const char* pszMsg);
    extern void* Anim_SQCreateInst1056680(void* pVM, void* pDesc, void* pThis, u32 nFlags);
    extern void Anim_GrenadeThinkFn3B2080_1403B2080();
    extern AnimThinkFn24 Anim_SetThink7D7180_1407D7180(AnimBaseEntity* pThis, AnimThinkFn24 fn, f32 flTime, void* pCtx);
    extern void FadeEnt_SetTick_1407D7290(AnimBaseEntity* pThis, f32 flTime, s32 nZero);
    extern void Anim_PropDoor_BasePostData5F5FC0(void* pNet, s32 nType, s32 a3, f32 flArg);
    extern void* Anim_GrenadeFind81160(void* pThis, Vector* pAngles, u32 nFlags);
    extern void Anim_GrenadeCalc14B0(AnimBaseEntity* pThis, Vector* pOut, void* pNode, f32 flArg4);
    extern const Vector* Anim_GrenadePredict9E5110(AnimBaseEntity* pThis, Vector* pTmp, f32 flTime, f32 flArg4);
    extern void Anim_GrenadeArc84D0C0(Vector* pOrigin, f32 flSpeed, f32 flRange, f32 flArg4, Vector* pOutDelta, Vector* pOutVel);

    extern AnimConVarInt* g_pConVarUniqueScope;
    extern AnimConVarInt* g_pConVarGrenadeDormant_142302C88;
    extern AnimConVarFloat* g_pConVarGrenadeGravity;
    extern f32 g_flGrenadeCurTime_142331660;
    extern u8 g_ScriptKeyPool[8];
    extern s32 g_nDoorTickCount;
    extern u32 g_hLocalPlayerHandle;

    // Batch 18 externs
    extern void* Anim_CtorE25B0(void* pMem);
    extern void* Anim_CtorE8970(void* pMem);
    extern void* Anim_CtorEB130(void* pMem);
    extern void* Anim_CtorEC990(void* pMem);
    extern void* Anim_CtorF3710(void* pMem);
    extern void* Anim_CtorE19D0(void* pMem);
    extern void Anim_InitClientEnt6171F0(void* pEnt, s32 nEntNum, s32 nSerial, u8 bFlag);
    extern void Anim_BeamBaseDtor616890(void* pThis);
    extern void Anim_BeamBase219_621930(void* pThis, void* a2, void* pOther);
    extern void* Anim_RTDynamicCast(void* pPtr, s32 nVfDelta, void* pSrcType, void* pDstType, s32 bIsRef);
    extern bool Anim_PropDoor_Check7F6BE0(AnimBaseEntity* pDoor, void* pArg);
    extern s32 Anim_LookupNetVar7DCAA0(AnimBaseEntity* pThis, const char* pszName);
    extern void Anim_GetNetFloat8899D0(AnimBaseEntity* pNet, const char* pszName, s32 nIdx, f32* pOut);
    extern void Anim_GetNetFloatDefault889BA0(const char* pszName, s32 nIdx, f32* pOut);
    extern void Anim_GetNetInt889920(AnimBaseEntity* pNet, const char* pszName, s32 nIdx, s32* pOut);
    extern void Anim_GetNetIntDefault889AF0(const char* pszName, s32 nIdx, s32* pOut);
    extern s32 Anim_PartAllocHandle4363F0(void* pPool);
    extern void Anim_PartGrow2EE270(void* pPool, s32 nNewCap, u8 bFlag);
    extern s32 Anim_FindNamedEntry7D6F10(AnimBaseEntity* pThis, const char* pszName);
    extern s32 Anim_AddNamedEntry7D6FA0(AnimBaseEntity* pThis, const char* pszName);
    extern void Anim_SetThinkFlag7D7390(AnimBaseEntity* pThis, u8 bFlag);
    extern bool Anim_BaseEntPhaseCheck618120(AnimBaseEntity* pThis);

    extern u8 g_RTTI_BaseEnt[8];
    extern u8 g_RTTI_BeamTarget[8];
    extern u32 g_hPhaseRefEnt;
    extern u8 g_PartPool[8];
    extern u8 g_PartPoolCS[40];
    extern s32 g_nPartPoolCap;
    extern u8* g_pPartPoolEntries;

    // Batch 19 externs
    extern s32 Anim_GetWeaponSlot7D0800(AnimBaseEntity* pThis, AnimBaseEntity* pWep);
    extern f32 Anim_SeqDuration1D6100(AnimCStudioHdr* pHdr, s32 nSeq, f32* pPoseParams);
    extern void Anim_ComputeBeamBounds7EBBE0(AnimBaseEntity* pThis, Vector* pMins, Vector* pMaxs);
    extern void Anim_UpdateBeamPos61F1A0(AnimBaseEntity* pThis, void* pA, void* pB);
    extern bool Anim_GetWeaponMuzzle7C5110(AnimBaseEntity* pOwner, Vector* pPos, Vector* pAng);
    extern bool Anim_ViewModelCheck618460(void* pRenderable);
    extern void Anim_ConcatMatrix42C060(const AnimMatrix3x4* pA, const AnimMatrix3x4* pB, AnimMatrix3x4* pOut);
    extern void Anim_MatrixAngles42AAA0(const AnimMatrix3x4* pMat, Vector* pAng);
    extern void Anim_PropDoor_UpdateState7F4D90(AnimBaseEntity* pDoor, AnimBaseEntity* pUser);
    extern void Anim_PropDoor_PlaySound7F44E0(AnimBaseEntity* pDoor, const char* pszSound, s32 nZero);
    extern void Anim_PropDoor_Open7F4970(AnimBaseEntity* pDoor, f32 flTime, AnimBaseEntity* pUser);
    extern void Anim_PropDoor_Close7F4CC0(AnimBaseEntity* pDoor, f32 flTime);
    extern void Anim_PropDoor_Think7F6240();
    extern void Anim_WepDeactivateA3CA50(AnimBaseEntity* pWep);
    extern void Anim_WepActivateA3C5E0(AnimBaseEntity* pWep);
    extern void Anim_CalcRefMatrix7C24F0(AnimBaseEntity* pThis, s32 nSeq, const Vector* pPos, const Vector* pAng, AnimMatrix3x4* pOut);
    extern void Anim_MatrixToQuat42ECF0(const AnimMatrix3x4* pMat, f32* pQuat);
    extern void Anim_QuatNormalize42E090(f32* pQuat);
    extern const char* Anim_ParseToken83B530(const char* pData, char* pszToken);
    struct AnimParticleEffectView;
    extern AnimParticleEffectView* Anim_ParticleCreate5A8D70(s32 nZeroA, const char* pszName, const Vector* pPos, s32 nZeroB);
    extern void Anim_ParticleSetCPOrient5A8BF0(AnimParticleEffectView* pEff, s32 nCP, const Vector* pFwd, const Vector* pRight, const Vector* pUp);

    // Batch 20 externs
    extern u8 g_SQEntTypeTag[8];
    extern const char* g_pszDTTypeNames[];
    extern f32 g_flVecEpsilon;
    extern Vector g_vecPhysMins;
    extern Vector g_vecPhysMaxs;
    extern void* Anim_SQGetEntity1056980(void* pVM, AnimSQObj16* pObj, void* pTag);
    extern void Anim_SetRealmBits7DC660(AnimBaseEntity* pThis, u64 nBits);
    extern const char* Anim_GetEntName7DC230(AnimBaseEntity* pThis);
    extern bool Anim_CheckVisible6184C0(AnimBaseEntity* pThis);
    extern void Anim_TransformViewPos626C10(void* pPlayer, Vector* pPos, s32 nZero);
    extern void Anim_SetParentEx7D9F90(AnimBaseEntity* pThis, void* pParent, u8 bKeepLocal, f32 flBlend, u8 bByIdx, const char* pszAttach, s32 nAttachIdx);
    extern f32 Anim_GetSeqCycleRate7C8930(AnimBaseEntity* pThis, s32 nSeq);
    extern bool Anim_ValidateBodyGroup7CA9F0(AnimCStudioHdr* pHdr, s32 nGroup, s32 nVal);
    extern void Anim_SetBodyGroupInternal7CAC60(AnimBaseEntity* pThis, s32 nGroup, s32 nVal);
    extern void* Anim_SQGetDataTable7F1B40(AnimSQVMStack* pVM);
    extern void Anim_RemoveSynced7CE100(AnimBaseEntity* pThis, s32 nIdx);

    // Batch 21 externs
    extern bool Anim_StudioHdrValid33D9C0(AnimCStudioHdr* pHdr);
    extern f32 Anim_AdvanceCycleB42080(f32 flCurTime, f32 flPrevCycle, f32 flStartTime, f32 flRate, AnimCStudioHdr* pHdr, s32 nSeq, f32* pPoseParams, u8* pFinished);
    extern f32 Anim_GetEndCycle7C3D70(AnimBaseEntity* pThis, AnimCStudioHdr* pHdr, s32 nSeq);
    extern f32 Anim_ComputeFinish5F99D0(AnimBaseEntity* pThis, AnimCStudioHdr* pHdr, s32 nSeq);
    extern void* Anim_GetWepBodyListA3CEA0(void* pWepData);
    extern void Anim_ApplyBodyEntry7E2D10(AnimBaseEntity* pFirst, AnimBaseEntity* pSecond, const char* pszName, s32 nVal);
    extern s32 Anim_FindBodyGroupByName7CABC0(AnimBaseEntity* pThis, const char* pszName);
    extern bool Anim_WeaponIsCategory1_7D48A0(AnimBaseEntity* pWep);
    extern void Anim_PlayerAnimEvent6814B0(AnimBaseEntity* pThis, s32 nEvent, s32 nArg);
    extern AnimConVarInt* g_pConVarWepSwitch;
    extern AnimCStudioHdr* Anim_GetModelPtr5A7500(AnimBaseEntity* pEnt);
    extern void* Anim_GetSeqDesc1D1F80(AnimCStudioHdr* pHdr, s32 nSeq);
    extern void Anim_EnsureSeqLoaded7BF310(void* pSeqDesc);
    extern bool Anim_CheckEventFilterB4D4F0(s32 nEvent);
    extern Vector g_vecBeamTmp;
    extern Vector g_vecRefZero;
    extern __m128 g_quatRefIdent;
    extern void Anim_UpdateRgfl61F810(AnimBaseEntity* pThis);
    extern void Anim_GetRefPose7C2BF0(AnimBaseEntity* pThis, s32 nSeq, f32 flZero, Vector* pPos, __m128* pQuat, s64 nZero);
    extern void Anim_AngleQuaternion42EB10(const Vector* pAng, __m128* pQuat);

    // Batch 22 externs
    extern bool Anim_BaseShouldDraw6183C0(void* pRenderable);
    extern bool Anim_ColProp_IsRotated7F16F0(AnimCollisionProp* pCol);
    extern void Anim_TransformAABB42F4C0(const AnimMatrix3x4* pMat, const Vector* pMin, const Vector* pMax, Vector* pOutMin, Vector* pOutMax);
    extern void* Anim_CreatePhysObj852EC0(AnimBaseEntity* pThis, s32 nModelIdx, const Vector* pOrg, const Vector* pAng, void* pZero);
    extern void Anim_PhysBodyInitAA5E90(void* pBody);
    extern void Anim_PhysBodyActivateAA66A0(void* pBody);
    extern const char* Anim_FieldTypeToName716240(s32 nType);
    extern void Anim_TraceFilterAdd8FE730(void* pList);
    extern void Anim_GlobalCheckA_8A26A0();
    extern void Anim_GlobalCheckB_8A2540();
    extern void Anim_DoTrace7D2CA0(AnimBaseEntity* pThis, void* pArg2, void* pFilter);
    extern void* g_pTraceFilterVt;
}

static inline bool Anim_IsClientOnly(AnimBaseEntity* pThis)
{
    if (!pThis)
    {
        DevWarning_8ddb70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return pThis->m_bClientOnly520 != 0;
}

static inline AnimBaseEntity* Anim_ResolveHandle(const u32& rh)
{
    u32 h = rh;
    if (h != 0xFFFFFFFFu)
    {
        if (g_ClientEntList_141F33F58[(u16)h].m_nSerial == (h >> 16))
            return (AnimBaseEntity*)g_ClientEntList_141F33F58[(u16)h].m_pEntity;
    }
    return 0;
}

// ============================================================================
// Verified Exact Matches (16 functions, 1,556B)
// ============================================================================

// @decomp va=0x1407d86e0 symbol=BaseEnt_GetMoveParent status=cleaned name=BaseEnt_GetMoveParent subsys=animation
extern "C" DECOMP_NOINLINE AnimBaseEntity* BaseEnt_GetMoveParent(AnimBaseEntity* pThis)
{
    return Anim_ResolveHandle(pThis->m_hMoveParent118);
}

// @decomp va=0x1407f88a0 symbol=PropDoor_GetPartner status=cleaned name=PropDoor_GetPartner subsys=animation
extern "C" DECOMP_NOINLINE AnimBaseEntity* PropDoor_GetPartner(AnimDoorView* pThis)
{
    return Anim_ResolveHandle(pThis->m_hDoorPartner1388);
}

// @decomp va=0x1407d9d30 symbol=BaseEnt_HasOwner status=cleaned name=BaseEnt_HasOwner subsys=animation
extern "C" DECOMP_NOINLINE bool BaseEnt_HasOwner(AnimBaseEntity* pThis)
{
    return Anim_ResolveHandle(pThis->m_hOwner3DC) != 0;
}

// @decomp va=0x1407dc3b0 symbol=?GetAbsOriginCopy@AnimBaseEntity@@QEAA?AUVector@@XZ status=cleaned name=AnimBaseEntity::GetAbsOriginCopy subsys=animation
DECOMP_NOINLINE Vector AnimBaseEntity::GetAbsOriginCopy()
{
    Anim_UpdateAbsOrigin_140620060(this);
    return m_vecAbsOrigin140;
}

// @decomp va=0x1407ef900 symbol=?GetCollisionAngles@AnimCollisionProp@@QEAA?AUVector@@XZ status=cleaned name=C_CollisionProperty::vfunc_16 subsys=animation
DECOMP_NOINLINE Vector AnimCollisionProp::GetCollisionAngles()
{
    if (Collision_CheckKind_1407F16F0(this))
        return *((IAnimPoseTarget*)m_pOuter08)->GetAbsAngles();
    return g_vecAnimZero_167215070;
}

// @decomp va=0x1407d5030 symbol=?GetHighlightColor@AnimBaseEntity@@QEAA?AUVector@@II@Z status=cleaned name=AnimBaseEntity::GetHighlightColor subsys=animation
DECOMP_NOINLINE Vector AnimBaseEntity::GetHighlightColor(u32 nCtx, u32 nSlot)
{
    Vector result;
    if (nCtx <= 7u)
        result = m_HighlightColors1B8[nCtx * 2u + nSlot];
    else
    {
        DevWarning_8ddb70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8);
        memset(&result, 0, sizeof(result));
    }
    return result;
}

// @decomp va=0x1407c3a50 symbol=BaseAnimating_SetParentedFlag status=cleaned name=BaseAnimating_SetParentedFlag subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SetParentedFlag(AnimBaseEntity* pThis)
{
    if (Anim_ResolveHandle(pThis->m_hMoveParent118))
    {
        pThis->m_nParentedFlagB20 = 1;
        return;
    }
    DevWarning_8ddb70("Valid only if parented.");
}

// @decomp va=0x1407d9dc0 symbol=BaseEnt_IsFollowingParent status=cleaned name=BaseEnt_IsFollowingParent subsys=animation
extern "C" DECOMP_NOINLINE bool BaseEnt_IsFollowingParent(AnimBaseEntity* pThis)
{
    return (pThis->m_nDormantFlags3EC & 1) != 0
        && pThis->m_nMoveType452 == 0
        && Anim_ResolveHandle(pThis->m_hMoveParent118) != 0;
}

// @decomp va=0x1407d8690 symbol=BaseEnt_IsMoveParentFlagged status=cleaned name=BaseEnt_IsMoveParentFlagged subsys=animation
extern "C" DECOMP_NOINLINE bool BaseEnt_IsMoveParentFlagged(AnimBaseEntity* pThis)
{
    IAnimEntityVTable* pParent = (IAnimEntityVTable*)Anim_ResolveHandle(pThis->m_hMoveParent118);
    return pParent && pParent->IsParentFlagSet();
}

// @decomp va=0x1407f7740 symbol=C_PropDoor_vfunc_217 status=cleaned name=C_PropDoor::vfunc_217 subsys=animation
extern "C" DECOMP_NOINLINE void C_PropDoor_vfunc_217(AnimBaseEntity* pThis)
{
    const char* pszPrompt;
    if (((AnimDoorView*)pThis)->m_bDoorLocked1384)
    {
        pszPrompt = "#SURVIVAL_LOCKED_DOOR";
    }
    else if (Anim_PropDoor_IsOpen_1407F6B60(pThis))
    {
        pszPrompt = "#SURVIVAL_OPEN_DOOR";
    }
    else
    {
        pszPrompt = "#SURVIVAL_CLOSE_DOOR";
    }
    void* pInterned = Anim_InternString_14047BDA0(&g_DoorStringPool_1647CCF48, pszPrompt);
    pThis->m_pUsePromptA6B0 = pInterned;
    pThis->m_pUsePromptB6B8 = pInterned;
}

// @decomp va=0x1407e8460 symbol=C_BaseViewModel_vfunc_19 status=cleaned name=C_BaseViewModel::vfunc_19 subsys=animation
extern "C" DECOMP_NOINLINE s32 C_BaseViewModel_vfunc_19(AnimBaseEntity* pThis)
{
    AnimBaseEntity* pWep = Anim_ResolveHandle(pThis->m_hViewWep1AC4);
    if (pWep)
    {
        if (ClientWeapon_CheckFloat1A28_140A5C6F0(pWep))
        {
            s32 nRes = pThis->m_nSlotMapB1AD0[pWep->m_nModType1430];
            if (nRes)
                return nRes;
        }
        return pThis->m_nSlotMapA1AC8[pWep->m_nModType1430];
    }
    return -1;
}

// @decomp va=0x1407d48e0 symbol=Weapon_IsCategory2 status=cleaned name=Weapon_IsCategory2 subsys=animation
extern "C" DECOMP_NOINLINE bool Weapon_IsCategory2(AnimBaseEntity* pThis)
{
    s32 nMode = pThis->m_nWeaponMode27EC;
    if (nMode != 0)
        return nMode == 3;
    AnimBaseEntity* pOwner = Anim_ResolveHandle(pThis->m_hWeaponOwner1300);
    if (pOwner && FindHandleIn16B8_7d0800(pOwner, pThis) == 1)
        return true;
    return g_pWeaponInfoTable_142327DE8[pThis->m_wWeaponIdx29D8].m_pInfo10->m_nCategory264 == 2;
}

// @decomp va=0x1407da5e0 symbol=BaseEnt_SetMoveType status=cleaned name=BaseEnt_SetMoveType subsys=animation
extern "C" DECOMP_NOINLINE void BaseEnt_SetMoveType(AnimBaseEntity* pThis, s32 nType)
{
    if ((u32)nType <= 0x10u)
    {
        if (Anim_ResolveHandle(pThis->m_hMoveParent118))
            DevWarning_8ddb70("Can't change movetype of an entity that is parented to another entity.");
        pThis->m_nMoveType452 = (u8)nType;
        pThis->m_nMoveCollide453 = 0;
        return;
    }
    DevWarning_8ddb70("type(%d) must be in interval [0, %d)", nType, 0x11);
}

// @decomp va=0x1407f92e0 symbol=Particle_ValidateAttachParams status=cleaned name=Particle_ValidateAttachParams subsys=animation
extern "C" DECOMP_NOINLINE bool Particle_ValidateAttachParams(
    AnimBaseEntity* pEnt, s32 nIdx, s32 nAttachType, s32 nAttachIdx)
{
    if (!CParticleSystemMgr_GetPrecachedDef_140b1afc0(pEnt, nIdx))
    {
        DevWarning_8ddb70("Invalid particle system index %d", nIdx);
        return false;
    }
    if (!pEnt)
    {
        DevWarning_8ddb70("Entity is null");
        return false;
    }
    if ((u32)nAttachType <= 0x37u)
    {
        if (nAttachIdx <= 0 && (u32)(nAttachType - 6) <= 1u)
        {
            DevWarning_8ddb70("Invalid attachmentIndex '%d' for attachment type '%d'.", nAttachIdx, nAttachType);
            return false;
        }
        return true;
    }
    DevWarning_8ddb70("Invalid attach type '%d'.", nAttachType);
    return false;
}

// @decomp va=0x1407da670 symbol=BaseEnt_SetParent status=cleaned name=BaseEnt_SetParent subsys=animation
extern "C" DECOMP_NOINLINE void BaseEnt_SetParent(
    AnimBaseEntity* pThis, AnimBaseEntity* pParent, u8 bKeepLocal, u8 bFlag, s32 nAttach)
{
    if (!pThis)
    {
        DevWarning_8ddb70("IsClientOnly called on a null entity.\n");
    }
    else if (pThis->m_bClientOnly520)
    {
        goto do_set;
    }
    if (!((IAnimEntityVTable*)pThis)->IsClientCreated3C0())
    {
        DevWarning_8ddb70("You cannot change the parent of a server entity in client script");
        return;
    }
do_set:
    pThis->m_nMoveType452 = 0;
    pThis->m_nMoveCollide453 = 0;
    s32 nEffAttach = bFlag ? nAttach : (nAttach >= 0 ? nAttach : 0);
    Anim_SetParentInternal_14061AE90(pThis, pParent, bFlag, nEffAttach);
    if (!bKeepLocal)
        Bounds_SetMinMax_14061F1A0(pThis, &g_vecAnimZeroOrig_167215060, &g_vecAnimZero_167215070);
    ((IAnimEntityVTable*)pThis)->OnStateChanged328();
}

// @decomp va=0x1407d76a0 symbol=BaseEnt_DestroyVPhysics status=cleaned name=BaseEnt_DestroyVPhysics subsys=animation
extern "C" DECOMP_NOINLINE void BaseEnt_DestroyVPhysics(AnimBaseEntity* pThis)
{
    IAnimPhysObj* pPhys = pThis->m_pPhysObj778;
    if (!pPhys)
        return;
    pPhys->SetGameData68(0);
    g_pPhysMgr_14D4D96F0->Destroy20(pPhys);
    if (pThis->m_nEntFlags58 & 1)
        g_pPhysMgr_14D4D96F0->Destroy20(pThis);
    IAnimPhysObj* pDefer = pPhys;
    if (!((g_pPhysQueue_1417242E8 && g_pPhysQueue_1417242E8->m_pA00 && g_pPhysQueue_1417242E8->m_pB08 && g_bPhysDeferA_14D4DD016) || g_bPhysDeferB_14D4DD017))
        Anim_FreePhysNow_140A87DA0(pPhys);
    else
        AppendPhysicsPointer_140AA6BA0(g_PhysDeferList_1657152A8, &pDefer);
    pThis->m_pPhysObj778 = 0;
}

// ============================================================================
// Batch 6 Verified Match (1 function, 118B)
// ============================================================================

// @decomp va=0x1407e88f0 symbol=?GetBeamMidpoint@AnimBaseEntity@@QEAA?AUVector@@XZ status=cleaned name=C_Beam::vfunc_78 subsys=animation
DECOMP_NOINLINE Vector AnimBaseEntity::GetBeamMidpoint()
{
    const Vector* pEnd = Anim_Beam_GetEndPos_1407EB410(this);
    const Vector* pStart = Anim_Beam_GetStartPos_1407EB330(this);
    Vector out;
    out.x = (pStart->x + pEnd->x) * 0.5f;
    out.y = (pStart->y + pEnd->y) * 0.5f;
    out.z = (pStart->z + pEnd->z) * 0.5f;
    return out;
}

// ============================================================================
// Batch 7 & 8 Verified Matches (3 functions, 945B) + 3 Targeted Flips
// ============================================================================

// @decomp va=0x1407cd800 symbol=Anim_RebuildActivityList status=cleaned name=Anim_RebuildActivityList subsys=animation
extern "C" DECOMP_NOINLINE void Anim_RebuildActivityList(AnimBaseEntity* pThis, u8 bClear)
{
    if (pThis->m_bListBuilt12A4)
        return;
    if (bClear)
    {
        for (s32 i = pThis->m_nActCount12A0 - 1; i >= 0; --i)
        {
            Anim_FreeActEntry_14117FCF0(pThis->m_pActList1220[i], 0x31C);
            s32 nLast = pThis->m_nActCount12A0 - 1;
            pThis->m_nActCount12A0 = nLast;
            pThis->m_pActList1220[i] = pThis->m_pActList1220[nLast];
            pThis->m_pActList1220[pThis->m_nActCount12A0] = 0;
        }
    }
    for (s32 i = 0; i < pThis->m_nSrcCount1218; ++i)
    {
        AnimActSrc* pSrc = pThis->m_pSrcList11D8[i];
        char szBuf[0x100];
        memset(szBuf, 0, sizeof(szBuf));
        FormatCount_256(szBuf, "%s %s %s", pSrc->m_szC140, pSrc->m_szA00, pSrc->m_szB40);
        Anim_AddActivityEntry_1407CD110(pThis, szBuf, 0);
    }
    pThis->m_bListBuilt12A4 = 1;
}

// @decomp va=0x1407c33b0 symbol=BaseAnimating_PlayScriptedAnim status=cleaned name=BaseAnimating_PlayScriptedAnim subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_PlayScriptedAnim(AnimBaseEntity* pThis, const char* pszAnim)
{
    if (!pThis->m_pStudioHdr10E0 && ((IAnimRenderable*)((u8*)pThis + 0x10))->GetModel58())
        Anim_LockStudioHdr_1407CA870(pThis);
    AnimCStudioHdr* pWrap = pThis->m_pStudioHdr10E0;
    if (g_pGlobalCheck34_14D4D9700->m_nVal34 > 0 && !pWrap)
    {
        DevWarning_8ddb70("Tried to play an animation '%s' on an entity with no model(%s)\n",
            pszAnim, C_BaseEntity_GetEntityOrModelName(pThis));
        return;
    }
    s32 nSeq = BaseAnimating_LookupActivityByName(pThis, pszAnim);
    if (nSeq == -1)
    {
        AnimStudioHdr* pHdr = pWrap->m_pStudioHdr08;
        if (pHdr->m_nNameOffset0C)
            DevWarning_8ddb70("Anim Sequence '%s' not found for model '%s'",
                pszAnim, (const char*)pHdr + pHdr->m_nNameOffset0C);
        else
            DevWarning_8ddb70("Anim Sequence '%s' not found for model '%s'", pszAnim, (const char*)0);
        return;
    }
    Anim_StartSequence_1407C3650(pThis, nSeq, 0.0f, 1);
    if (strncmp(pszAnim, "ACT_", 4) == 0)
    {
        if (!pThis->m_pStudioHdr10E0 && ((IAnimRenderable*)((u8*)pThis + 0x10))->GetModel58())
            Anim_LockStudioHdr_1407CA870(pThis);
        if (StudioModel_GetEntryField0C_140B416E0(pThis->m_pStudioHdr10E0, nSeq) & 1)
            pThis->m_nAnimStateFlagsA28 |= 0x4000u;
    }
}

// @decomp va=0x1407c3500 symbol=BaseAnimating_PlayScriptedAnimNoLoop status=cleaned name=BaseAnimating_PlayScriptedAnimNoLoop subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_PlayScriptedAnimNoLoop(AnimBaseEntity* pThis, const char* pszAnim)
{
    if (!pThis->m_pStudioHdr10E0 && ((IAnimRenderable*)((u8*)pThis + 0x10))->GetModel58())
        Anim_LockStudioHdr_1407CA870(pThis);
    AnimCStudioHdr* pWrap = pThis->m_pStudioHdr10E0;
    if (g_pGlobalCheck34_14D4D9700->m_nVal34 > 0 && !pWrap)
    {
        DevWarning_8ddb70("Tried to play an animation '%s' on an entity with no model(%s)\n",
            pszAnim, C_BaseEntity_GetEntityOrModelName(pThis));
        return;
    }
    s32 nSeq = BaseAnimating_LookupActivityByName(pThis, pszAnim);
    if (nSeq == -1)
    {
        AnimStudioHdr* pHdr = pWrap->m_pStudioHdr08;
        if (pHdr->m_nNameOffset0C)
            DevWarning_8ddb70("Anim Sequence '%s' not found for model '%s'",
                pszAnim, (const char*)pHdr + pHdr->m_nNameOffset0C);
        else
            DevWarning_8ddb70("Anim Sequence '%s' not found for model '%s'", pszAnim, (const char*)0);
        return;
    }
    Anim_StartSequence_1407C3650(pThis, nSeq, 0.0f, 0);
    if (strncmp(pszAnim, "ACT_", 4) == 0)
    {
        if (!pThis->m_pStudioHdr10E0 && ((IAnimRenderable*)((u8*)pThis + 0x10))->GetModel58())
            Anim_LockStudioHdr_1407CA870(pThis);
        if (StudioModel_GetEntryField0C_140B416E0(pThis->m_pStudioHdr10E0, nSeq) & 1)
            pThis->m_nAnimStateFlagsA28 |= 0x4000u;
    }
}

// @decomp va=0x1407c3c50 symbol=BaseAnimating_SetStartTime status=cleaned name=BaseAnimating_SetStartTime subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SetStartTime(AnimBaseEntity* pThis, f32 flTime)
{
    if (flTime < 0.0f)
    {
        DevWarning_8ddb70("Anim_SetStartTime: Time given needs to be positive");
        return;
    }
    if (!pThis->m_bAnimActiveA2E)
    {
        DevWarning_8ddb70("Anim_SetStartTime: Not playing a scripted animation");
        return;
    }
    if (!CBaseAnimating_GetModelPtr(pThis))
    {
        DevWarning_8ddb70("Anim_SetStartTime: No model pointer on this entity");
        return;
    }
    AnimGlobalVars* pGlobals = g_pClientGlobals_14171F448;
    pThis->m_flAnimEndTimeF18 = flTime;
    f32 flCycle = ComputeCycle_1407C3970(pThis, pGlobals->m_flCurTime10);
    if (pThis->m_flCycleC4 != flCycle)
    {
        pThis->m_flCycleC4 = flCycle;
        Anim_MarkDirty7D7E40_1407D7E40(pThis, 8);
    }
    if (CheckEntityFlagsA28_7c3310(pThis))
    {
        Vector vecPos, vecAng;
        Anim_CalcAnimPose_1407C1AD0(pThis, flCycle, 1, g_pClientGlobals_14171F448->m_flCurTime10, &vecPos, &vecAng);
        Anim_SetLocalOrigin_14061E9A0(pThis, &vecPos);
        Anim_SetLocalAngles_14061ECA0(pThis, &vecAng);
    }
}

static FORCEINLINE AnimBaseEntity* ResolveWeaponHandle(u32 h)
{
    unsigned id;
    _addcarry_u32(0, h, 0, &id);
    if (id == ~0u)
        return nullptr;
    const auto& slot = g_ClientEntList_141F33F58[static_cast<u16>(h)];
    return slot.m_nSerial == (h >> 16) ? reinterpret_cast<AnimBaseEntity*>(slot.m_pEntity) : nullptr;
}

// @decomp va=0x1407cfab0 symbol=CombatChar_GetActiveWeapon status=cleaned name=CombatChar_GetActiveWeapon subsys=animation
extern "C" DECOMP_NOINLINE AnimBaseEntity* CombatChar_GetActiveWeapon(AnimBaseEntity* pThis, u32 nArg)
{
    bool isPlayer = ((IAnimEntityVTable*)pThis)->IsPlayer4B8();
    _ReadWriteBarrier();
    AnimBaseEntity* pBest = nullptr;
    if (isPlayer)
    {
        u8* player = static_cast<u8*>(((IAnimEntityVTable*)pThis)->OnFlagsChanged550());
        char slot = static_cast<s8>((player + 0x1714)[nArg]);
        if (slot != -1 && u8(slot) < 9)
        {
            AnimBaseEntity* active = ResolveWeaponHandle(reinterpret_cast<u32*>(player)[0x16b8 / 4 + slot]);
            _ReadBarrier();
            if (active && reinterpret_cast<AnimWeaponView*>(active)->m_bCanSelect1348)
                return active;
        }
    }
    if (nArg == 1)
        return nullptr;
    AnimWeaponInv* pInv = ((IAnimEntityVTable*)pThis)->GetWeaponInventoryA();
    for (s64 i = 0; i < 9; ++i)
    {
        if ((u32)i < 9u)
        {
            AnimBaseEntity* pWep = ResolveWeaponHandle(pInv->m_hNormalWeapons08[(s32)i]);
            if (pWep
                && (u32)(((AnimWeaponView*)pWep)->m_nMode27E0 - 1) > 4u
                && ((AnimWeaponView*)pWep)->m_pWeaponInfo16B8->m_nCategory264 != 2
                && ((AnimWeaponView*)pWep)->m_bCanSelect1348
                && !Anim_IsWeaponBlocked_1407CF1D0(pInv, pWep))
            {
                pBest = pWep;
            }
        }
    }
    return pBest;
}

// @decomp va=0x1407cf4b0 symbol=CombatChar_FindSlotWeapon status=cleaned name=CombatChar_FindSlotWeapon subsys=animation
extern "C" DECOMP_NOINLINE AnimBaseEntity* CombatChar_FindSlotWeapon(AnimBaseEntity* pThis, u32 nArg)
{
    if (nArg >= 3)
    {
        DevWarning_8ddb70("Invalid active slot specified %d", nArg);
        return nullptr;
    }
    AnimBaseEntity* pBest;
    if (((IAnimEntityVTable*)pThis)->IsPlayer4B8())
    {
        void* pCtx = ((IAnimEntityVTable*)pThis)->OnFlagsChanged550();
        pBest = Anim_ResolveHandle(reinterpret_cast<u32*>(static_cast<u8*>(pCtx) + 0x170c)[nArg]);
        if (pBest)
            goto done;
    }
    pBest = nullptr;
    {
        AnimWeaponInv* pInv = ((IAnimEntityVTable*)pThis)->GetWeaponInventoryA();
        for (s64 i = 0; i <= 1; ++i)
        {
            if ((u32)i < 9u)
            {
                AnimBaseEntity* pWep = Anim_ResolveHandle(pInv->m_hNormalWeapons08[(s32)i]);
                if (pWep
                    && (u32)(((AnimWeaponView*)pWep)->m_nMode27E0 - 1) > 4u
                    && ((AnimWeaponView*)pWep)->m_pWeaponInfo16B8->m_nCategory264 != 2
                    && ((AnimWeaponView*)pWep)->m_bCanSelect1348
                    && !Anim_IsWeaponBlocked_1407CF1D0(pInv, pWep))
                {
                    pBest = pWep;
                }
            }
        }
    }
done:
    return pBest;
}

// @decomp va=0x1407cf9c0 symbol=CombatChar_FindBestWeapon status=cleaned name=CombatChar_FindBestWeapon subsys=animation
extern "C" DECOMP_NOINLINE AnimBaseEntity* CombatChar_FindBestWeapon(AnimBaseEntity* pThis, s32 nArg)
{
    if (((IAnimEntityVTable*)pThis)->IsPlayer4B8())
    {
        void* pCtx = ((IAnimEntityVTable*)pThis)->OnFlagsChanged550();
        AnimBaseEntity* pRes = GetValidHandle_867ba0(pCtx, nArg);
        if (pRes)
            return pRes;
    }
    AnimBaseEntity* pBest = 0;
    AnimWeaponInv* pInv = ((IAnimEntityVTable*)pThis)->GetWeaponInventoryA();
    for (s64 i = 0; i < 9; ++i)
    {
        if ((u32)i < 9u)
        {
            AnimBaseEntity* pWep = Anim_ResolveHandle(pInv->m_hNormalWeapons08[(s32)i]);
            if (pWep
                && (u32)(((AnimWeaponView*)pWep)->m_nMode27E0 - 1) > 4u
                && ((AnimWeaponView*)pWep)->m_pWeaponInfo16B8->m_nCategory264 != 2
                && ((AnimWeaponView*)pWep)->m_bCanSelect1348
                && !Anim_IsWeaponBlocked_1407CF1D0(pInv, pWep))
            {
                pBest = pWep;
            }
        }
    }
    return pBest;
}

// ============================================================================
// Batch 9 Verified Match (1 function, 318B) + 3 Targeted Flips
// ============================================================================

// @decomp va=0x1407c1360 symbol=BaseAnimating_ResetLayer status=cleaned name=BaseAnimating_ResetLayer subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_ResetLayer(AnimLayerResetView* pThis, s32 nLayer)
{
    if (pThis->m_bLayerActive15E0[nLayer])
    {
        pThis->m_bLayerActive15E0[nLayer] = 0;
        if (!pThis->m_bSuppressNotifyEE8)
            Anim_MarkDirty7D7E40_1407D7E40((AnimBaseEntity*)pThis, 8);
    }
    if (pThis->m_nLayerSeq15F4[nLayer])
    {
        pThis->m_nLayerSeq15F4[nLayer] = 0;
        if (!pThis->m_bSuppressNotifyEE8)
            Anim_MarkDirty7D7E40_1407D7E40((AnimBaseEntity*)pThis, 0x28);
    }
    if (pThis->m_flLayerRate1614[nLayer] != 1.0f)
    {
        pThis->m_flLayerRate1614[nLayer] = 1.0f;
        if (!pThis->m_bSuppressNotifyEE8)
            Anim_MarkDirty7D7E40_1407D7E40((AnimBaseEntity*)pThis, 8);
    }
    if (pThis->m_flLayerWeight1604[nLayer] != 0.0f)
    {
        pThis->m_flLayerWeight1604[nLayer] = 0.0f;
        if (!pThis->m_bSuppressNotifyEE8)
            Anim_MarkDirty7D7E40_1407D7E40((AnimBaseEntity*)pThis, 8);
    }
    if (pThis->m_flLayerBlendIn1624[nLayer] != 0.2f)
    {
        pThis->m_flLayerBlendIn1624[nLayer] = 0.2f;
        if (!pThis->m_bSuppressNotifyEE8)
            Anim_MarkDirty7D7E40_1407D7E40((AnimBaseEntity*)pThis, 8);
    }
    if (pThis->m_flLayerBlendOut1634[nLayer] != 0.2f)
    {
        pThis->m_flLayerBlendOut1634[nLayer] = 0.2f;
        if (!pThis->m_bSuppressNotifyEE8)
            Anim_MarkDirty7D7E40_1407D7E40((AnimBaseEntity*)pThis, 8);
    }
}

// ============================================================================
// Batch 11-12 Verified Matches (3 functions, 572B)
// ============================================================================

struct AnimWeaponNameInfo
{
    u8 m_Pad00[0x06];
    char m_szName06[0x40];        // +0x06
};

struct AnimWeaponOffhandCheckView
{
    u8 m_Pad00[0x16B8];
    AnimWeaponNameInfo* m_pInfo16B8; // +0x16B8
    u8 m_Pad16C0[0x1120];
    s32 m_nMode27E0;              // +0x27E0
    u8 m_Pad27E4[0x1F4];
    u16 m_wWeaponIdx29D8;         // +0x29D8
};

// @decomp va=0x1407cf8d0 symbol=CombatChar_SetSelectedOffhand status=cleaned name=CombatChar_SetSelectedOffhand subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_SetSelectedOffhand(
    AnimBaseEntity* pThis, u32 nSlot, AnimBaseEntity* pEnt)
{
    if (nSlot >= 3u)
    {
        DevWarning_8ddb70("SetSelectedOffhand(): Invalid weapon slot specified: %d", nSlot);
        return;
    }
    AnimWeaponOffhandCheckView* pWep = pEnt ? (AnimWeaponOffhandCheckView*)((IAnimEntityVTable*)pEnt)->GetModData608() : nullptr;
    if (!pWep)
    {
        DevWarning_8ddb70("SetSelectedOffhand(): Entity was not a weapon or null.");
        return;
    }
    if ((u32)(pWep->m_nMode27E0 - 1) > 4u)
    {
        const u16 index = pWep->m_wWeaponIdx29D8;
        if (index == Server_GetInvalidId_140C73030())
            DevWarning_8ddb70("SetSelectedOffhand(): Weapon %s is not an offhand.", "");
        else
            DevWarning_8ddb70("SetSelectedOffhand(): Weapon %s is not an offhand.", pWep->m_pInfo16B8->m_szName06);
        return;
    }
    Anim_SwitchBack7CF820_1407CF820(pThis, (s32)nSlot, (AnimBaseEntity*)pWep, 0);
}

struct AnimParticleLink24
{
    AnimParticleLink24* m_pNext00; // +0x00
    AnimParticleLink24* m_pPrev08; // +0x08
    void* m_pEffect10;             // +0x10
};
static_assert(sizeof(AnimParticleLink24) == 0x18, "AnimParticleLink24 size");

struct AnimParticleEffectView
{
    u8 m_Pad00[0x778];
    AnimParticleLink24* m_pLinkHead778; // +0x778
    u8 m_Pad780[0x20];
    u8 m_nFlags7A0;               // +0x7A0
    u8 m_Pad7A1[0x13];
    u32 m_hCPEnts7B4[64];         // +0x7B4
};
static_assert(__builtin_offsetof(AnimParticleEffectView, m_hCPEnts7B4) == 0x7B4, "m_hCPEnts7B4");

struct AnimParticleSlot40
{
    u32 m_hHandle00;              // +0x00
    u32 m_nSerial04;              // +0x04
    u8 m_bPending08;              // +0x08
    u8 m_bFlag09;                 // +0x09
    u8 m_Pad0A[0x06];
    AnimParticleLink24 m_Link10;  // +0x10..+0x27
};
static_assert(sizeof(AnimParticleSlot40) == 0x28, "AnimParticleSlot40 size");

extern "C"
{
    extern AnimParticleSlot40 g_ParticleSlots_1647CCFD0[0x4B0];
}

// @decomp va=0x1407fa1e0 symbol=Particle_IsEffectActive status=cleaned name=Particle_IsEffectActive subsys=animation
extern "C" DECOMP_NOINLINE bool Particle_IsEffectActive(u32 hEff)
{
    if (hEff == 0xFFFFFFFFu)
        return false;
    g_pfnEnterCriticalSection_1412969C0(g_ParticleCS_16432BFC8);
    u32 nIdx = hEff & 0xFFFFu;
    bool bActive;
    if (nIdx < 0x4B0u && g_ParticleSlots_1647CCFD0[nIdx].m_hHandle00 == hEff
        && (g_ParticleSlots_1647CCFD0[nIdx].m_Link10.m_pEffect10 || g_ParticleSlots_1647CCFD0[nIdx].m_bPending08))
    {
        bActive = true;
    }
    else
    {
        bActive = false;
    }
    g_pfnLeaveCriticalSection_1412969B0(g_ParticleCS_16432BFC8);
    return bActive;
}

// @decomp va=0x1407fa2b0 symbol=Particle_StopEffectNow status=cleaned name=Particle_StopEffectNow subsys=animation
extern "C" DECOMP_NOINLINE void Particle_StopEffectNow(u32 hEff, u8 bFlagA, u8 bFlagB)
{
    u32 nIdx = hEff & 0xFFFFu;
    if (nIdx >= 0x4B0u)
        return;
    AnimParticleSlot40* pSlot = &g_ParticleSlots_1647CCFD0[nIdx];
    if (pSlot->m_hHandle00 != hEff)
        return;
    AnimParticleEffectView* pEff = (AnimParticleEffectView*)pSlot->m_Link10.m_pEffect10;
    if (!pEff)
        return;
    Anim_ParticleStopB18DF0_140B18DF0(pEff, 0, bFlagA, 0, bFlagB);
    if (bFlagA)
        pEff->m_nFlags7A0 |= 0x20u;
    AnimParticleSlot40* pCur = (pSlot->m_hHandle00 == hEff) ? pSlot : 0;
    AnimParticleLink24* pLink = &pCur->m_Link10;
    AnimParticleEffectView* pOwner = (AnimParticleEffectView*)pLink->m_pEffect10;
    if (pOwner)
    {
        if (pLink->m_pPrev08)
        {
            pLink->m_pPrev08->m_pNext00 = pLink->m_pNext00;
            if (pLink->m_pNext00)
                pLink->m_pNext00->m_pPrev08 = pLink->m_pPrev08;
        }
        else if (pOwner->m_pLinkHead778 == pLink)
        {
            AnimParticleLink24* pNext = pLink->m_pNext00;
            pOwner->m_pLinkHead778 = pNext;
            if (pNext)
                pNext->m_pPrev08 = 0;
        }
        pLink->m_pPrev08 = 0;
        pLink->m_pNext00 = 0;
        pLink->m_pEffect10 = 0;
    }
}

// ============================================================================
// Batch 16 Verified Match (1 function, 259B)
// ============================================================================

// @decomp va=0x1407d52d0 symbol=BaseEnt_SetHighlightColor status=cleaned name=BaseEnt_SetHighlightColor subsys=animation
extern "C" DECOMP_NOINLINE void BaseEnt_SetHighlightColor(
    AnimBaseEntity* pThis, u32 nCtx, u32 nParamIdx, const Vector* pColor)
{
    if (!((IAnimEntityVTable*)pThis)->IsClientHighlight3C8()
        && !pThis->m_bClientOnly520
        && !((IAnimEntityVTable*)pThis)->IsSpecial140()
        && !((IAnimEntityVTable*)pThis)->IsSpecial138())
    {
        DevWarning_8ddb70("Server entity should be managed from server script.\n");
        return;
    }
    if (nCtx <= 7u)
    {
        if (nParamIdx <= 1u)
        {
            Vector* pDst = &pThis->m_HighlightColors1B8[nParamIdx + nCtx * 2];
            pDst->x = pColor->x;
            pDst->y = pColor->y;
            pDst->z = pColor->z;
            pThis->m_nHighlightTime2EC = g_pClientGlobals_14171F448->m_nCurTimeBits10;
            if (nCtx == pThis->m_nCurHighlightCtx310)
            {
                pThis->m_nHighlightCache2D0 = 0;
                pThis->m_nHighlightCache2D8 = 0;
                pThis->m_nHighlightCache2E0 = 0;
            }
        }
        else
        {
            DevWarning_8ddb70("Highlight: function parameter id should be >= 0 and < %d. Actual value is %d.\n", 2, nParamIdx);
        }
    }
    else
    {
        DevWarning_8ddb70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, nCtx);
    }
}

// ============================================================================
// Batch 17 Verified Match (1 function, 271B)
// ============================================================================

// @decomp va=0x1407dfbd0 symbol=C_BaseGrenade_Detonate status=cleaned name=C_BaseGrenade_Detonate subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseGrenade_Detonate(AnimBaseEntity* pThis)
{
    AnimThinkFn24 fn;
    fn.m_pFn00 = (void*)&Anim_GrenadeThinkFn3B2080_1403B2080;
    fn.m_nPad08 = 0;
    fn.m_nOffset10 = 0;
    Anim_SetThink7D7180_1407D7180(pThis, fn, 0.0f, 0);
    AnimThinkFn24 clear;
    clear.m_pFn00 = 0;
    clear.m_nPad08 = 0;
    clear.m_nOffset10 = -1;
    *(AnimThinkFn24*)pThis->m_ThinkData718 = clear;
    if (*((u8*)pThis + 0x484) != 0)
    {
        Anim_ColProp_MarkDirty_1407F12F0(&pThis->m_ColProp458);
        *((u8*)pThis + 0x484) = 0;
    }
    u32 nDorm = pThis->m_nDormantFlags3EC;
    if ((nDorm & 0x24u) != 0x24u || g_pConVarGrenadeDormant_142302C88->m_nInt6C == 0)
    {
        pThis->m_nDormantFlags3EC = nDorm | 0x24u;
        ((IAnimEntityVTable*)pThis)->OnFlagsChanged550();
        ((IAnimEntityVTable*)pThis)->OnStateChanged328();
    }
    Anim_SetAbsOrigin_14061EF30(pThis, &g_vecAnimZeroOrig_167215060);
    FadeEnt_SetTick_1407D7290(pThis, g_flGrenadeCurTime_142331660 + 0.016f, 0);
}

// ============================================================================
// Batch 23 Verified Match (1 function, 80B)
// ============================================================================

// @decomp va=0x1407ce500 symbol=BaseAnimating_SetCycle7CE500 status=cleaned name=BaseAnimating_SetCycle7CE500 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SetCycle7CE500(AnimBaseEntity* pThis, f32 flCycle)
{
    f32 flCur = pThis->m_flCycleC4;
    if (flCur != flCycle)
    {
        pThis->m_flCycleC4 = flCycle;
        Anim_MarkDirty7D7E40_1407D7E40(pThis, 8);
        flCur = pThis->m_flCycleC4;
    }
    s32 nCurTime = g_pClientGlobals_14171F448->m_nCurTimeBits10;
    pThis->m_flPrevCycleF1C = flCur;
    *(s32*)((u8*)pThis + 0xF18) = nCurTime;
}
