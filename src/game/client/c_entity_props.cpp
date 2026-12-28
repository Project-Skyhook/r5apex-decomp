#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <math.h>
#include <stdio.h>

// ---------------------------------------------------------------------------
// Source Engine client entity interfaces: CHLClient, CClientEntityList,
// ClientModeShared, C_TitanSoul, C_NPC_SentryTurret, C_Player,
// C_PropSurvival, C_PlayerVehicle, CInput, and CPrediction
// ---------------------------------------------------------------------------

struct CConVarInt
{
    u8 pad0[0x6c];
    int m_nValue; // +0x6c
};

struct CGlobalVarsClient
{
    double m_dbCurTime; // +0x00
    u8 pad08[0x18];
    float m_flInterpAmount; // +0x20
    u8 pad24[0x18];
    int m_nSignonState; // +0x3c
};

struct CEntInfoSlot
{
    void* m_pEntity;
    int m_nSerialNumber;
    int m_pad0c;
    void* m_pPrev;
    void* m_pNext;
};

struct CEntInfoTable
{
    void* m_pHeader;
    CEntInfoSlot m_Slots[0x4000];
};

struct CMatrix3x4
{
    float m[3][4];
};

struct CJobSlot
{
    u64 f00;
    u64 f08;
    u32 f10;
    u64 f14;
    u32 f1c;
    u64 f20;
    u64 f28;
    u8 pad30[0x10];
};

struct CRuiObjectSlot
{
    int m_hRui;       // +0x00
    int m_nRef;       // +0x04
    void* m_pAsset;   // +0x08
    u8 pad10[0x70];
    u8 m_bFlag80;     // +0x80
    u8 pad81[0x0f];
};

struct CSQObjectArg
{
    u64 m_Val;
    u32 m_Pad;
    u32 m_Type;
};

struct CScriptVmState
{
    void* m_pVM;
};

struct CActiveHudNode
{
    u8 pad0[0x31c];
    int m_nSlot;             // +0x31c
    struct CActiveHudOwner* m_pOwner; // +0x320
    class IHudBarElem* m_pBar;        // +0x328
    CActiveHudNode* m_pNext;          // +0x330
};

struct CActiveHudOwner
{
    u8 pad0[0x288];
    class IHudBarElem* m_pSubBar; // +0x288
};

class IHudBarElem
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void SetBarColor(const u8* color) = 0; // +0x778
    virtual void SetSubBarColor(const u8* color) = 0; // +0x780
};

class IClientUnknownEnt
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void* GetClientRenderable() = 0; // +0x18
    virtual void vf20() = 0;
    virtual void* GetClientEntity() = 0; // +0x28
    virtual struct CPlayerEnt* GetBaseEntity() = 0; // +0x30
};

class IEntityListBase
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual IClientUnknownEnt* GetClientUnknownFromHandle(u32* hEnt) = 0; // +0x18
};

class IRenderViewClient
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void PreRenderView() = 0; // +0x40
    virtual void vf48() = 0; virtual void vf50() = 0;
    virtual void RenderView(void* view, void* hudView, int clearFlags) = 0; // +0x58
};

class IModelRenderable
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual CMatrix3x4* GetRenderToWorldTransform() = 0; // +0xc0
};

struct CModelSlotEntry
{
    u8 pad0[0xac8];
    IModelRenderable* m_pRenderable; // +0xac8
};

class IMemAllocClient
{
public:
    virtual void vf00() = 0;
    virtual void* Alloc(size_t sz) = 0; // +0x08
    virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void Free(void* p) = 0; // +0x28
};

class IEngineClientEnt
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void GetScreenSize(int& w, int& h) = 0; // +0x80
    virtual int GetViewportYOffset() = 0; // +0x88
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0;
    virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual int GetLocalPlayerIndex() = 0; // +0x1b0
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0;
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0;
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0;
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0;
    virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual bool IsGamepadDisabled() = 0; // +0x2d8
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0;
    virtual bool IsInReplayMode() = 0; // +0x4f0
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0;
    virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0;
    virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0;
    virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0;
    virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0;
    virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0;
    virtual void vf5f8() = 0; virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0;
    virtual bool IsInGame() = 0; // +0x618
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual bool IsPlayingDemo() = 0; // +0x7c0
    virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0;
    virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0; virtual void vf800() = 0;
    virtual bool IsConnected() = 0; // +0x808
    virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0;
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0;
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0;
    virtual void vf870() = 0; virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0;
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0; virtual void vf8c8() = 0;
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void vf8f0() = 0; virtual void vf8f8() = 0; virtual void vf900() = 0; virtual void vf908() = 0;
    virtual void vf910() = 0; virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0;
    virtual void vf930() = 0; virtual void vf938() = 0; virtual void vf940() = 0; virtual void vf948() = 0;
    virtual void vf950() = 0; virtual void vf958() = 0; virtual void vf960() = 0; virtual void vf968() = 0;
    virtual void vf970() = 0; virtual void vf978() = 0; virtual void vf980() = 0; virtual void vf988() = 0;
    virtual void vf990() = 0;
    virtual bool IsWindowActive() = 0; // +0x998
};

class IClientModeVGui
{
public:
    virtual void* GetRootPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void GetSize(void* vpanel, int& w, int& h) = 0; // +0x60
    virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void RequestFocus(int dir) = 0; // +0x78
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual int CreateContext() = 0; // +0xd0
    virtual void vfd8() = 0;
    virtual void AssociatePanelWithContext(int ctx, void* vpanel) = 0; // +0xe0
    virtual void ActivateContext(int ctx) = 0; // +0xe8
    virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void SetVisible(bool bVis) = 0; // +0x130
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void* GetParent() = 0; // +0x170
    virtual void vf178() = 0;
    virtual void SetParent(void* pParent) = 0; // +0x180
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void GetScreenSize(int& w, int& h) = 0; // +0x1a8
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0;
    virtual void SetSurfaceScheme(int scheme) = 0; // +0x218
    virtual void SetViewportScheme(int scheme) = 0; // +0x220
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0;
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0;
    virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0; virtual void vf2c0() = 0;
    virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0;
    virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0;
    virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0;
    virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0;
    virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0;
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0;
    virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0;
    virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void SetKeyBoardInputEnabled(bool state) = 0; // +0x468
    virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual bool IsKeyBoardInputEnabled() = 0; // +0x488
    virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0;
    virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0;
    virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0;
    virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0;
    virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0;
    virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0;
    virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0;
    virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0; virtual void vf608() = 0;
    virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0;
    virtual void vf650() = 0; virtual void vf658() = 0; virtual void vf660() = 0; virtual void vf668() = 0;
    virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0;
    virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0; virtual void vf6a8() = 0;
    virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0; virtual void vf6c8() = 0;
    virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0;
    virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0; virtual void vf708() = 0;
    virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0; virtual void vf728() = 0;
    virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0;
    virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0; virtual void vf768() = 0;
    virtual void vf770() = 0; virtual void vf778() = 0; virtual void vf780() = 0; virtual void vf788() = 0;
    virtual void vf790() = 0; virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0;
    virtual void vf7f0() = 0; virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0;
    virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0;
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0;
    virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void ReloadScheme(const char* filename) = 0; // +0x860
    virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0; virtual void vf880() = 0;
    virtual void vf888() = 0; virtual void vf890() = 0;
    virtual IClientModeVGui* GetViewportPanel() = 0; // +0x898
};

class IClientModeBase
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void EnableWithRootPanel(void* pRoot) = 0; // +0x30
    virtual void vf38() = 0;
    virtual void Layout(bool bForce) = 0; // +0x40
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0;
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0;
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void ReloadSchemeWithRoot(void* pRoot) = 0; // +0x148
};

struct CClientModeSharedObj : public IClientModeBase
{
    u8 pad08[0x08];
    IClientModeVGui* m_pViewport; // +0x10
    u32 m_hLastWeapon;            // +0x18
    int m_nScheme;                // +0x1c
    int m_nRootWidth;             // +0x20
    int m_nRootHeight;            // +0x24
    int m_nInputContextDepth;     // +0x28
    u8 m_bNoJoy;                  // +0x2c
};

struct CHudNodeEntry
{
    struct CHudElemFlags* m_pElem; // +0x00
    u16 m_nPad08;                  // +0x08
    u16 m_nNext;                   // +0x0a
    u32 m_nPad0c;                  // +0x0c
};

struct CHudElemFlags
{
    u8 pad0[0xb0];
    u32 m_nFlags; // +0xb0
};

struct CHudElemList
{
    u8 pad0[0x70];
    CHudNodeEntry* m_pNodes; // +0x70
    u8 pad78[0x10];
    u16 m_nHead;             // +0x88
};

class ICameraSystem
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0;
    virtual bool IsFirstPerson(int entIndex) = 0; // +0x90
};

class ICommandLineEnt
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0;
    virtual int FindParm(const char* psz) = 0; // +0x58
};

class IVGuiScreenMgr
{
public:
    virtual void LoadScreens(const char* path) = 0; // +0x00
};

class IEntityPredictable
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0;
    virtual const Vector* GetAbsOrigin() = 0; // +0x48
    virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual void vfd0() = 0;
    virtual bool GetAttachment(int idx, Vector& pos, Vector& ang) = 0; // +0xd8
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0;
    virtual void AddToNonWorldTimeList() = 0; // +0x410
    virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0;
    virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0;
    virtual bool IsPlayer() = 0; // +0x4b8
};

struct CSentryTurretEnt : public IEntityPredictable
{
    u8 pad08[0x08];
    IEntityPredictable* m_pRenderable; // +0x10 (subobject vptr)
    u8 pad18[0x1a34];
    int m_nEyeAttachment; // +0x1a4c
};

struct CViewOriginBuf
{
    u32 m_Pad00;
    Vector m_Origin; // +0x04
};

struct CPlayerEnt : public IEntityPredictable
{
    u8 pad08[0x30];
    int m_nEntIndex;            // +0x38
    u8 pad3c[0x70];
    int m_nFieldAC;             // +0xac
    u8 padb0[0x30];
    CViewOriginBuf* m_pBufE0;   // +0xe0
    CViewOriginBuf* m_pBufE8;   // +0xe8
    u8 padf0[0xa4];
    u8 m_bFlag194;              // +0x194
    u8 pad195[0x1ff];
    u32 m_nEntityFlags;         // +0x394
    u8 pad398[0x3a9];
    u8 m_bFlag741;              // +0x741
    u8 pad742[0x02];
    u8 m_bFlag744;              // +0x744
    u8 pad745[0xb7];
    u8 m_bPredictable;          // +0x7fc
    u8 pad7fd[0x217];
    u8 m_bOldA14;               // +0xa14
    u8 m_bSavedA15;             // +0xa15
    u8 m_bOldA16;               // +0xa16
    u8 padA17[0x11];
    u32 m_nFlagsA28;            // +0xa28
    u8 m_bFlagA2C;              // +0xa2c
    u8 padA2D;
    u8 m_bFlagA2E;              // +0xa2e
    u8 padA2F[0x4c5];
    int m_nFieldEF4;            // +0xef4
    u8 padEF8[0x1c];
    int m_nFieldF14;            // +0xf14
    u8 padF18[0x104];
    int m_nSaved101C;           // +0x101c
    u8 pad1020[0x08];
    u8 m_bSaved1028;            // +0x1028
    u8 pad1029[0x13];
    int m_nSaved103C;           // +0x103c
    int m_nSaved1040;           // +0x1040
    u8 pad1044[0x2b4];
    u16 m_nPropIndex12F8;       // +0x12f8
    u16 m_nPropIndexPrev12FA;   // +0x12fa
    u8 pad12FC[0x04];
    u16 m_nPropItem1300;        // +0x1300
    u8 pad1302[0x4e];
    int m_nVehSaved[3];         // +0x1350..+0x1358
    int m_nVehCur[3];           // +0x135c..+0x1364
    int m_nVehPrevQ[3];         // +0x1368..+0x1370
    int m_nVehCurrQ[3];         // +0x1374..+0x137c
    float m_flVehDelta[3];      // +0x1380..+0x1388
    u8 pad138C[0x368];
    u32 m_hOverrideWeapon;      // +0x16f4
    u8 pad16F8[0x344];
    int m_nMoveField1A3C;       // +0x1a3c
    u8 pad1A40[0x218];
    u8 m_Buf1C58[0x264];        // +0x1c58
    Vector m_vecEyeAngles;      // +0x1ebc
    u8 pad1EC8[0x23c];
    u8 m_Buf2104[0x84];         // +0x2104
    Vector m_vecWorldViewAng;   // +0x2188
    u8 pad2194[0x8c];
    void* m_pPlayerData2220;    // +0x2220
    u8 pad2228[0x7e4];
    Vector m_vecMove2A0C;       // +0x2a0c
    u8 pad2A18[0x684];
    Vector m_vecMove309C;       // +0x309c
    u8 pad30A8[0x9d2];
    u8 m_bFlag3A7A;             // +0x3a7a
    u8 pad3A7B[0x17];
    u8 m_bIsLocalPlayer;        // +0x3a92
    u8 m_bFlag3A93;             // +0x3a93
    u8 pad3A94[0x148];
    float m_flSafeHealthFrac;   // +0x3bdc
};

struct CMoveDataEnt
{
    u32 pad00;
    int m_nField04;    // +0x04
    u8 pad08[0x1c];
    int m_nField24;    // +0x24
    u8 pad28[0x50];
    Vector m_vec78;    // +0x78
    u8 pad84[0x94];
    Vector m_vec118;   // +0x118
    Vector m_vec124;   // +0x124
};

struct CWeaponStringEnt
{
    u8 pad0[0x2838];
    const char* m_pszName; // +0x2838
};

struct CInputState
{
    u8 pad0[0x08];
    u8 m_bMouseInitialized; // +0x08
    u8 m_bMouseActive;      // +0x09
    u8 pad0a;
    u8 m_bGamepadActive;    // +0x0b
    u8 pad0c[0x0c];
    void* m_pKeyList;       // +0x18
    u8 pad20[0xe28];
    void* m_pMouseWindow;   // +0xe48
    void* m_pPrevFocus;     // +0xe50
};

class IInputSystemClient
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void* GetAttachedWindow() = 0; // +0x40
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void ReleaseMouse(void* hwnd, void* pCursor) = 0; // +0x60
    virtual bool ShouldDrawCursor(void* pPlayer) = 0; // +0x68
    virtual void SetCursorPos(void* hwnd, int x, int y) = 0; // +0x70
    virtual int GetInputDeviceMode() = 0; // +0x78
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0;
    virtual bool IsGamepadEnabled() = 0; // +0x108
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void ResetInputState() = 0; // +0x148
};

class IInputDeviceMgr
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0;
    virtual void* GetCursorHandle(int idx) = 0; // +0x108
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void ResetMouseAccum() = 0; // +0x148
};

class IStringTableEnt
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0;
    virtual const char* GetString(int idx) = 0; // +0x50
};

struct CGlobalInputEnt
{
    void** vftable;
};

// Globals
extern int g_nRenderJobId;
extern u8 g_bRenderJobFlag;
extern CConVarInt* g_pCvarFlushRender;
extern u8 g_bFlushRenderFlag;
extern int g_nFlushRenderCount;
extern CEntInfoTable g_ClientEntTable;
extern IRenderViewClient* g_pViewRenderClient;
extern int g_nModelSlotCount;
extern CModelSlotEntry** g_ppModelSlots;
extern CJobSlot g_JobSlots[];
extern int g_nClientMainJobHandle;
extern IMemAllocClient* g_pMemAllocClient;
extern int g_nActiveHudElemsCount;
extern void** g_ppActiveHudElems;
extern void* g_pScriptCb_v131;
extern void* g_pScriptCb_v132;
extern void* g_pScriptCb_v147_Client;
extern void* g_pScriptCb_v147_UI;
extern void* g_pScriptCb_v148_Client;
extern void* g_pScriptCb_v148_UI;
extern void* g_pScriptCb_v149_Client;
extern void* g_pScriptCb_v149_UI;
extern void* g_pScriptCb_v152;
extern void* g_pScriptCb_v153;
extern void* g_pScriptCb_v154;
extern void* g_pScriptCb_v157;
extern void* g_pScriptCb_v158;
extern void* g_pClientScriptVM;
extern void* g_pUIScriptVM;
extern CConVarInt* g_pCvarFrameJob;
extern u8 g_bFrameJobFlag;
extern int g_nFrameJobCounter;
extern CConVarInt* g_pCvarPostFrameA;
extern CConVarInt* g_pCvarPostFrameB;
extern IEngineClientEnt* g_pEngineClientEnt;
extern u8 g_bV158Latch;
extern CActiveHudNode* g_pActiveHudListHead;
extern const u8 g_DefaultBarColor[];
extern CConVarInt* g_pCvarReplayDebug;
extern CGlobalVarsClient* g_pGlobalVarsClient;
extern int g_nSignonPendingCount;
extern u8 g_bSignonFlag;
extern IClientModeVGui* g_pEngineVGuiClient;
extern IClientModeVGui* g_pVGuiIPanelClient;
extern IClientModeVGui* g_pVGuiSurfaceClient;
extern IClientModeVGui* g_pVGuiSystemClient;
struct CCommandLineObj
{
    void** vftable;
};

extern CCommandLineObj g_CommandLineEnt;
extern u8 g_bCommandLineInit;
extern ICameraSystem* g_pCameraSystem;
extern CConVarInt* g_pCvarGamepadEnable;
extern int g_nInGameVGuiContext;
extern CGlobalInputEnt g_GlobalInputEnt;
extern CConVarInt* g_pCvarPlayerAnimCheck;
extern CConVarInt* g_pCvarPlayerDrawCheck;
extern IInputSystemClient* g_pInputSystemClient;
extern IInputSystemClient* g_pInputSystemCursor;
extern IInputSystemClient* g_pInputDeviceQuery;
extern IInputDeviceMgr* g_pInputDeviceMgr;
extern u16 g_nDefaultPropItem;
extern IStringTableEnt* g_pPropItemStringTable;
extern CConVarInt* g_pCvarNonWorldTimePred;
extern int g_nPredictableCount;
extern IEntityPredictable** g_ppPredictableList;
extern u32 g_hLocalPlayerPredict;

// Extern functions
extern void JT_WaitForJobAndOnlyHelpWithJobTypes(int jobId, u64 typeMask, u64 flags);
extern int JT_AllocateJob();
extern void* Client_GetVoicePanel();
extern IMemAllocClient* CreateGlobalMemAlloc();
extern void Rui_Destroy(int hRui);
extern void Mem_DeleteSized(void* p, size_t sz);
extern void HudElem_DestroyFlag(void* pElem, bool bFlag);
extern void Client_DispatchScriptEvent2(void* unused, void* pCallback, void* pArg1, void* pArg2, void* pArg3, void* pArg4);
extern void Script_CallCallback(void* pVM, void* pFunc, CSQObjectArg* pArgs, int nArgs, void* pRet, void* pCtx);
extern void Client_PreFrameJob();
extern void Client_SubmitFrameJob(int* pOutJobId);
extern void Client_PostFrameStep1();
extern void Client_PostFrameStep2();
extern void Client_PostFrameStep3();
extern void Client_PostFrameStep4();
extern void Client_PostFrameNotify(int localPlayer);
extern bool Client_CheckV158Condition();
extern bool Client_DispatchChatMessage(const char* a, void* b, int c);
extern void Client_LogChatMessage(void* b, int zero, const char* a);
extern void ClientMode_OnReloadSchemeComplete();
extern void CBaseViewport_LoadHudLayout(void* pViewport);
extern void Client_HookUserMessage(void* self, const char* name, void* fn);
extern void ClientMode_MsgFunc_VGUIMenu();
extern void ClientMode_MsgFunc_Rumble();
extern IVGuiScreenMgr* Client_GetVGuiScreenMgr();
extern bool Player_IsThirdPerson(CPlayerEnt* pPlayer);
extern CHudElemList* Client_GetHudElemList();
extern void Panel_PostMessageName(void* pPanel, void* pParent, const char* msg);
extern void TitanSoul_UpdateState(void* pBase, int a, bool b);
extern void BaseEnt_OnDataChangedA(void* self);
extern void BaseEnt_OnDataChangedB(void* self);
extern void SentryTurret_Dtor(void* self);
extern void Entity_FreePool(void* p, size_t sz);
extern void C_Player_Dtor(void* self);
extern void BaseEnt_PreDataUpdate(void* self);
extern void Player_UpdateLocalA(void* pBase);
extern void Player_UpdateLocalB(void* pBase, bool bFlag);
extern void BaseEnt_PostDataUpdate(void* self);
extern void Player_CopyStateBuf(void* dst, void* src);
extern void BaseEnt_OnRestore(void* self);
extern bool BaseEnt_ShouldCollide(void* self);
extern void Player_UpdateAnim(void* self);
extern bool BaseCombatChar_Update(void* self);
extern void Script_RaiseError(const char* msg);
extern int Player_GetObserverMode(void* self, int zero);
extern void Player_ComputeEyeAngles(void* self, Vector* outAng);
extern float Player_CalcBaseFOV(void* self, float* pOut);
extern float Player_GetFOVScale(void* self);
extern CWeaponStringEnt* C_BaseCombatCharacter_GetActiveWeapon(void* self);
extern const Vector* Player_GetEyePosMin(void* self);
extern const Vector* Player_GetEyePosMax(void* self);
extern float Player_CalcEyeHeight(const Vector* pUp, const Vector* pMax, const Vector* pMin);
extern bool BaseEnt_IsVisibleProp(void* self);
extern void BaseEnt_SaveDataUpdate(void* self);
extern void BaseEnt_PostDataUpdateProp(void* self);
extern u16* PropItem_LookupByName(const char* name);
extern void BaseEnt_VehicleInterp(void* self);
extern void BaseEnt_VehicleTransform(void* self, Vector* pPos);
extern void Player_SetNetworkOrigin(void* pPlayer, const Vector* pOrigin);
extern void Player_SetAbsVelocity(void* pPlayer, const Vector* pVel);
extern void Player_PrepareViewOrigin(void* pPlayer);
extern void Player_ConvertWorldAngles(void* pPlayer, Vector* outLocal, const Vector* inWorld);

extern "C" {

// ===========================================================================
// CHLClient
// ===========================================================================

// @decomp va=0x1405c0b60 symbol=CHLClient_vfunc_63 status=cleaned name=CHLClient::vfunc_63 subsys=client_entities
void* CHLClient_vfunc_63(void* self, int index)
{
    int idx = index + 1;
    IClientUnknownEnt* pUnk;
    if (idx <= -2)
    {
        pUnk = (IClientUnknownEnt*)g_ClientEntTable.m_Slots[0x3ffe - idx].m_pEntity;
    }
    else
    {
        if (idx < 0)
            goto fail;
        pUnk = (IClientUnknownEnt*)g_ClientEntTable.m_Slots[index + 1].m_pEntity;
    }
    if (!pUnk)
        goto fail;
    CPlayerEnt* pEnt = pUnk->GetBaseEntity();
    if (!pEnt)
        goto fail;
    return pEnt->m_pPlayerData2220;
fail:
    return nullptr;
}

// @decomp va=0x1405c0c60 symbol=CHLClient_RenderView status=cleaned name=CHLClient::HLClient_RenderView subsys=client_entities
void CHLClient_RenderView(void* self, void* view, void* hudView, int clearFlags)
{
    g_pViewRenderClient->PreRenderView();
    g_pViewRenderClient->RenderView(view, hudView, clearFlags);
}

// @decomp va=0x1405c1820 symbol=CHLClient_vfunc_90 status=cleaned name=CHLClient::vfunc_90 subsys=client_entities
void CHLClient_vfunc_90(void* self, CRuiObjectSlot* pSlot)
{
    if (pSlot->m_hRui != -1)
    {
        Rui_Destroy(pSlot->m_hRui);
        pSlot->m_hRui = -1;
    }
    pSlot->m_nRef = 0;
    pSlot->m_pAsset = nullptr;
    pSlot->m_bFlag80 = 0;
    Mem_DeleteSized(pSlot, sizeof(CRuiObjectSlot));
}

// @decomp va=0x1405c19c0 symbol=CHLClient_vfunc_99 status=cleaned name=CHLClient::vfunc_99 subsys=client_entities
void CHLClient_vfunc_99(void* self)
{
    for (int i = g_nActiveHudElemsCount - 1; i >= 0; --i)
    {
        void* pElem = g_ppActiveHudElems[i];
        if (pElem)
            HudElem_DestroyFlag(pElem, true);
    }
}

// @decomp va=0x1405c2e30 symbol=CHLClient_vfunc_139 status=cleaned name=CHLClient::vfunc_139 subsys=client_entities
void CHLClient_vfunc_139(void* self)
{
    if (g_pCvarPostFrameA->m_nValue)
    {
        Client_PostFrameStep1();
        Client_PostFrameStep2();
        if (g_pCvarPostFrameB->m_nValue)
        {
            Client_PostFrameStep3();
            Client_PostFrameStep4();
        }
        int idx = g_pEngineClientEnt->GetLocalPlayerIndex();
        Client_PostFrameNotify(idx);
    }
}

// @decomp va=0x1405c3150 symbol=CHLClient_vfunc_140 status=cleaned name=CHLClient::vfunc_140 subsys=client_entities
void CHLClient_vfunc_140(void* self, int slot)
{
    for (CActiveHudNode* pNode = g_pActiveHudListHead; pNode != nullptr; pNode = pNode->m_pNext)
    {
        if (pNode->m_nSlot == slot)
        {
            pNode->m_pBar->SetBarColor(g_DefaultBarColor);
            pNode->m_pOwner->m_pSubBar->SetSubBarColor(g_DefaultBarColor);
        }
    }
}

// @decomp va=0x1405c3370 symbol=CHLClient_vfunc_147 status=cleaned name=CHLClient::vfunc_147 subsys=client_entities
void CHLClient_vfunc_147(void* self)
{
    if (g_pScriptCb_v147_Client)
        Script_CallCallback(g_pClientScriptVM, g_pScriptCb_v147_Client, nullptr, 0, nullptr, nullptr);
    if (g_pScriptCb_v147_UI)
        Script_CallCallback(g_pUIScriptVM, g_pScriptCb_v147_UI, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x1405c33d0 symbol=CHLClient_vfunc_148 status=cleaned name=CHLClient::vfunc_148 subsys=client_entities
void CHLClient_vfunc_148(void* self)
{
    if (g_pScriptCb_v148_Client)
        Script_CallCallback(g_pClientScriptVM, g_pScriptCb_v148_Client, nullptr, 0, nullptr, nullptr);
    if (g_pScriptCb_v148_UI)
        Script_CallCallback(g_pUIScriptVM, g_pScriptCb_v148_UI, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x1405c3430 symbol=CHLClient_vfunc_149 status=cleaned name=CHLClient::vfunc_149 subsys=client_entities
void CHLClient_vfunc_149(void* self)
{
    if (g_pScriptCb_v149_Client)
        Script_CallCallback(g_pClientScriptVM, g_pScriptCb_v149_Client, nullptr, 0, nullptr, nullptr);
    if (g_pScriptCb_v149_UI)
        Script_CallCallback(g_pUIScriptVM, g_pScriptCb_v149_UI, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x1405c36b0 symbol=CHLClient_vfunc_157 status=cleaned name=CHLClient::vfunc_157 subsys=client_entities
void CHLClient_vfunc_157(void* self)
{
    if (!g_pEngineClientEnt->IsInGame())
        return;
    if (!g_pGlobalVarsClient || g_pGlobalVarsClient->m_nSignonState != 3)
        return;
    if (g_nSignonPendingCount > 0)
        return;
    if (g_bSignonFlag)
        return;
    void* pCb = g_pScriptCb_v157;
    if (!pCb)
        return;
    Script_CallCallback(g_pClientScriptVM, pCb, nullptr, 0, nullptr, nullptr);
}

// ===========================================================================
// ClientModeShared
// ===========================================================================

// @decomp va=0x1405cccc0 symbol=ClientModeShared_ReloadSchemeWithRoot status=cleaned name=ClientModeShared::ReloadSchemeWithRoot subsys=client_entities
void ClientModeShared_ReloadSchemeWithRoot(CClientModeSharedObj* self, void* pRoot)
{
    if (pRoot)
    {
        int w, h;
        g_pVGuiIPanelClient->GetSize(pRoot, w, h);
        self->m_nRootWidth = w;
        self->m_nRootHeight = h;
    }
    self->m_pViewport->ReloadScheme("resource/ClientScheme.res");
    ClientMode_OnReloadSchemeComplete();
}

// ===========================================================================
// C_TitanSoul / C_NPC_SentryTurret
// ===========================================================================

// @decomp va=0x1405e0980 symbol=C_TitanSoul_vfunc_21 status=cleaned name=C_TitanSoul::vfunc_21 subsys=client_entities
void C_TitanSoul_vfunc_21(u8* self)
{
    TitanSoul_UpdateState(self - 0x18, 0, true);
    BaseEnt_OnDataChangedA(self);
}

// @decomp va=0x1405e09b0 symbol=C_TitanSoul_vfunc_22 status=cleaned name=C_TitanSoul::vfunc_22 subsys=client_entities
void C_TitanSoul_vfunc_22(u8* self)
{
    BaseEnt_OnDataChangedB(self);
    TitanSoul_UpdateState(self - 0x18, 0, false);
}

// ===========================================================================
// C_Player
// ===========================================================================

// @decomp va=0x140670610 symbol=C_Player_vfunc_11 status=cleaned name=C_Player::vfunc_11 subsys=client_entities
void C_Player_vfunc_11(u8* self)
{
    BaseEnt_PreDataUpdate(self);
    if (self[0x3a7a])
    {
        Player_UpdateLocalA(self - 0x18);
        Player_UpdateLocalB(self - 0x18, true);
    }
}

// @decomp va=0x140672100 symbol=C_Player_vfunc_209 status=cleaned name=C_Player::vfunc_209 subsys=client_entities
bool C_Player_vfunc_209(CPlayerEnt* self)
{
    if (self && self->IsPlayer() && self->m_bIsLocalPlayer)
        return true;
    return BaseEnt_ShouldCollide(self);
}

// @decomp va=0x140856db0 symbol=C_Player_vfunc_201 status=cleaned name=C_Player::vfunc_201 subsys=client_entities
Vector* C_Player_vfunc_201(CPlayerEnt* self, Vector* pOut)
{
    if (self && self->IsPlayer() && self->m_bIsLocalPlayer && self->IsPlayer() && self->m_bFlag3A93)
    {
        Player_ComputeEyeAngles(self, pOut);
        return pOut;
    }
    *pOut = self->m_vecEyeAngles;
    return pOut;
}

// ===========================================================================
// C_PropSurvival / C_PlayerVehicle
// ===========================================================================

// @decomp va=0x140693bc0 symbol=C_PropSurvival_vfunc_102 status=cleaned name=C_PropSurvival::vfunc_102 subsys=client_entities
bool C_PropSurvival_vfunc_102(CPlayerEnt* self)
{
    if (BaseEnt_IsVisibleProp(self))
        return true;
    return ((u8*)&self->m_nPropItem1300)[0] != 0;
}

// @decomp va=0x140693c40 symbol=C_PropSurvival_vfunc_8 status=cleaned name=C_PropSurvival::vfunc_8 subsys=client_entities
void C_PropSurvival_vfunc_8(CPlayerEnt* self)
{
    self->m_nSaved101C = self->m_nFieldAC;
    self->m_nSaved1040 = self->m_nFieldF14;
    self->m_nSaved103C = self->m_nFieldEF4;
    self->m_bSaved1028 = self->m_bOldA16;
    self->m_bSavedA15 = self->m_bOldA14;
    BaseEnt_SaveDataUpdate(self);
    self->m_nPropIndexPrev12FA = self->m_nPropIndex12F8;
}

// @decomp va=0x1406e0e50 symbol=C_PlayerVehicle_vfunc_8 status=cleaned name=C_PlayerVehicle::vfunc_8 subsys=client_entities
void C_PlayerVehicle_vfunc_8(CPlayerEnt* self)
{
    self->m_nSaved101C = self->m_nFieldAC;
    self->m_nSaved1040 = self->m_nFieldF14;
    self->m_nSaved103C = self->m_nFieldEF4;
    self->m_bSaved1028 = self->m_bOldA16;
    self->m_bSavedA15 = self->m_bOldA14;
    BaseEnt_SaveDataUpdate(self);
    self->m_nVehSaved[0] = self->m_nVehCur[0];
    self->m_nVehSaved[1] = self->m_nVehCur[1];
    self->m_nVehSaved[2] = self->m_nVehCur[2];
}

// ===========================================================================
// CInput / CPrediction
// ===========================================================================

// @decomp va=0x1406fd0b0 symbol=CInput_GetUIInputDeviceType status=cleaned name=CInput::GetUIInputDeviceType subsys=client_entities
int CInput_GetUIInputDeviceType(CInputState* self)
{
    if (g_pInputSystemClient->IsGamepadEnabled() && self->m_bGamepadActive)
        return (g_pInputDeviceQuery->GetInputDeviceMode() == 3) ? 2 : 1;
    return 0;
}

// @decomp va=0x140717020 symbol=CPrediction_FindNonWorldTimeEntities status=cleaned name=CPrediction::FindNonWorldTimeEntities subsys=client_entities
void CPrediction_FindNonWorldTimeEntities(void* self)
{
    if (!g_pCvarNonWorldTimePred->m_nValue)
        return;
    if (!g_pEngineClientEnt->IsConnected())
        return;
    if (g_pEngineClientEnt->IsPlayingDemo())
        return;
    int count = g_nPredictableCount;
    for (s64 i = 0; i < count; ++i)
    {
        CPlayerEnt* pEnt = (CPlayerEnt*)g_ppPredictableList[i];
        if (pEnt && pEnt->m_bPredictable)
            pEnt->AddToNonWorldTimeList();
    }
}

} // extern "C"
