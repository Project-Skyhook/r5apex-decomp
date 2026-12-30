#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client entity, player, camera, view effects, and client mode
// ---------------------------------------------------------------------------

struct CEntInfoEntry
{
    void* m_pEntity;
    int m_SerialNumber;
    int m_Pad;
    void* m_pPrev;
    void* m_pNext;
};

struct CClientEntityListEntry
{
    void* m_pNetworkable;
    void* m_pRenderable;
};

struct CClientEntityList
{
    u8 pad0[0x38];
    CClientEntityListEntry m_Entries[1];
};

class IVGuiPanel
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
    virtual void vf120() = 0;
    virtual void Destroy(int flags) = 0; // +0x128
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void* GetAnimationControllerTarget() = 0; // +0x170
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0;
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0;
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0;
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0;
    virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual void vf2d8() = 0; virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0;
    virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0;
    virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0;
    virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0;
    virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0;
    virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0;
    virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0;
    virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0;
    virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0;
    virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0;
    virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0;
    virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0;
    virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0;
    virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0;
    virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0;
    virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0;
    virtual void vf5f8() = 0; virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0;
    virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0;
    virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0;
    virtual void vf658() = 0; virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0;
    virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0;
    virtual void vf698() = 0; virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0;
    virtual void vf6b8() = 0; virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0;
    virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0;
    virtual void vf6f8() = 0; virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0;
    virtual void vf718() = 0; virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0;
    virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0;
    virtual void vf758() = 0; virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void vf778() = 0; virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0;
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0;
    virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0;
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0;
    virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0;
    virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0;
    virtual IVGuiPanel* GetAnimationController() = 0; // +0x898
};

class IVGuiContextMgr
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual int CreateContext() = 0; // +0xd0
    virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void AssociatePanelWithContext(int ctx) = 0; // +0xe8
};

class IVGuiSurface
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
    virtual void vf1a0() = 0;
    virtual void GetScreenSize(int& wide, int& tall) = 0; // +0x1a8
};

class IEngineClient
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
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual bool IsPlayingDemo() = 0; // +0x2d8
};

class IInputLocalPlayer
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0;
    virtual bool CAM_IsThirdPerson(int nSlot) = 0; // +0x90
};

class ClientModeShared
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual int HudElementKeyInput(int down, int keynum, const char* pszCurrentBinding) = 0; // +0xe0

    u8 pad08[0x08];
    IVGuiPanel* m_pViewport;
    int m_nLevelInitFlag;
    u8 pad1c[0x0c];
    int m_nHudInputEnabledCount;
    bool m_bGamepadDisabled;
};

struct ConVarClient
{
    u8 pad0[0x6c];
    int m_nValue;
};

class C_BaseEntity;

struct WeaponInventory_t
{
    u8 pad0[0x44];
    u32 m_hWeapons[3];
};

class C_BaseEntity
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual const Vector* GetAbsOrigin() = 0; // +0x40
    virtual const QAngle* GetAbsAngles() = 0; // +0x48
    virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0;
    virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0;
    virtual void vf2b0() = 0; virtual void vf2b8() = 0; virtual void vf2c0() = 0;
    virtual void ChangeTeam(int nTeam) = 0; // +0x2c8
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0; virtual void vf2e8() = 0;
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0;
    virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0;
    virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual bool IsClientOnlyAllowSetTeam() = 0; // +0x3c0
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0;
    virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0;
    virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0;
    virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0;
    virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0;
    virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0;
    virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0;
    virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0;
    virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0;
    virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0;
    virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0;
    virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0; virtual void vf660() = 0;
    virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0;
    virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0;
    virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0;
    virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0;
    virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0;
    virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0;
    virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0;
    virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0;
    virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0; virtual void vf780() = 0;
    virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0; virtual void vf7a0() = 0;
    virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0;
    virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0;
    virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0; virtual void vf800() = 0;
    virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0;
    virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void vf848() = 0;
    virtual WeaponInventory_t* GetWeaponInventory() = 0; // +0x850

    u32 m_RefEHandle;
    u8 pad0c[0x2c];
    int m_nEntIndex;
    u8 pad3c[0x6c];
    s16 m_nModelIndex;
    u8 pad_aa[0x476];
    bool m_bIsClientOnly;
    u8 pad521[0x53f];
    float m_flFOV; // +0xa60 (C_PointCamera)
    u8 pad_a64[0x24];
    bool m_bFogEnable; // +0xa88
    bool m_bActive;    // +0xa89
    u8 pad_a8a[6];
    int m_nMonitorSnapshotSlot; // +0xa90
    u8 pad_a94[4];
    int m_nMonitorSnapshotState; // +0xa98
    u8 pad_a9c[0x254];
    u32 m_hWaypointTrackEnt; // +0xcf0 (C_PlayerWaypoint)
    int m_nWaypointTrackType; // +0xcf4
    int m_nWaypointTrackParam; // +0xcf8
    int m_nWaypointTrackModel; // +0xcfc
    u8 pad_d00[0xd74];
    u32 m_nWeaponDirtyFlags; // +0x1a74 (C_Player)
};

struct SniperCamParams_t
{
    u64 m_nData0;
    u32 m_nData1;
    u32 m_nData2;
};

struct C_RecipientFilter
{
    u8 pad0[0x10];
    int* m_pRecipients;
    u8 pad18[0x10];
    int m_nCount;
};

struct C_AutoGameSystem
{
    u8 pad0[0x10];
    const char* m_pszName;
};

struct MapSettingsData_t
{
    u8 pad0[0xa19];
    bool m_bEnabled;
    u8 pad_a1a[2];
    float m_flScale0;
    float m_flScale1;
    float m_flScale2;
    float m_flScale3;
};

class IScreenSpaceEffect
{
public:
    virtual void vf00() = 0;
    virtual void Shutdown() = 0; // +0x08
    virtual void SetParameters(void* pParams) = 0; // +0x10
    virtual void vf18() = 0;
    virtual void Enable(bool bEnable) = 0; // +0x20
};

struct CScreenSpaceEffectRegistration
{
    void* m_pszName;
    IScreenSpaceEffect* m_pEffect;
    CScreenSpaceEffectRegistration* m_pNext;
};

class CScreenSpaceEffectManager
{
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual IScreenSpaceEffect* GetScreenSpaceEffect(const char* pEffectName) = 0; // +0x10
    virtual void SetScreenSpaceEffectParams(IScreenSpaceEffect* pEffect, void* pParams) = 0; // +0x18
    virtual void vf20() = 0;
    virtual void EnableScreenSpaceEffect(IScreenSpaceEffect* pEffect) = 0; // +0x28
    virtual void vf30() = 0;
    virtual void DisableScreenSpaceEffect(IScreenSpaceEffect* pEffect) = 0; // +0x38
};

class IMaterialRef
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0;
    virtual void DecrementReferenceCount() = 0; // +0x68
};

struct CExampleEffect
{
    u8 pad0[0x10];
    IMaterialRef* m_pMaterial;
    bool m_bShutdownSkip;
};

struct ScreenFade_t
{
    u16 duration;
    u16 holdTime;
    s16 fadeFlags;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

class IMemAlloc
{
public:
    virtual void vf00() = 0;
    virtual void* Alloc(size_t nSize) = 0; // +0x08
    virtual void vf10() = 0;
    virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

struct CViewEffects
{
    u8 pad0[0x10];
    void* m_pFadeListMem;
    s64 m_nFadeListAllocCount;
    s64 m_nFadeListGrowSize;
    int m_nFadeListSize;
    u8 pad2c[0x3c4];
    void* m_pShakeListHead;
    Vector m_vecShakeAppliedOffset;
    float m_flShakeAppliedAnglePitch;
    float m_flShakeAppliedAngleRoll;
};

struct C_TraceFilterSimple
{
    u8 pad0[0x10];
    void* m_pPassEnt;
    void* m_pExtraShouldHitFunc;
    int m_nCollisionGroup;
};

extern "C" {
extern IVGuiContextMgr* g_pVGuiContextMgr;
extern IVGuiSurface* g_pVGuiSurface_14D40B3B0;
extern IEngineClient* g_pEngineClient;
extern IInputLocalPlayer* g_pInputLocalPlayer;
extern ConVarClient* g_pCvarGamepad;
extern int g_nHudVGuiContext;
extern int g_nScreenWide;
extern int g_nScreenTall;
extern int g_nBaseAnimatingShutdownFlag;
extern int g_nBaseAnimatingShutdownCount;
extern CEntInfoEntry g_ClientEntPtrArray[];
extern MapSettingsData_t* g_pMapSettings;
extern CScreenSpaceEffectRegistration* g_pScreenSpaceEffectsHead;
extern void* g_pMaterialSystem;
extern IMemAlloc* g_pMemAlloc;
extern u8 g_MonitorSnapshotSlots[];
extern const char g_szNullEntityError[];

void VGui_OnScreenSizeChangedImpl();
bool Player_GetNetWorth(int nPlayerIndex, int* pOutNetWorth);
void Player_EyePositionImpl(C_BaseEntity* self, Vector* pOutPos, bool bUseCamera);
bool Player_IsInThirdPersonOverride(C_BaseEntity* pPlayer);
void Player_ClearOffhandImpl(C_BaseEntity* self, int nSlot);
void AnimController_StartAnimationSequence(IVGuiPanel* pController, void* pTarget, const char* pszSeqName);
void CViewEffects_FadeImpl(CViewEffects* self, float flDuration, float flHoldTime, u8 r, u8 g, u8 b, u8 a, int flags);
IMemAlloc* CreateGlobalMemAlloc();
bool TraceFilter_StandardShouldHitEntity(void* pHandleEntity, void* pPassEnt, void* pExtraFunc, int nContentsMask, int nCollisionGroup);
void* CreateClientSideVGuiScreenImpl(const char* pName, void* pEnt, Vector vecOrigin, QAngle angAngles, float flWidth, float flHeight);
}

// @decomp va=0x1405c5eb0 symbol=ClientEntityList_GetClientNetworkable status=cleaned name=ClientEntityList_GetClientNetworkable subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientEntityList_GetClientNetworkable(CClientEntityList* self, int entnum)
{
    return self->m_Entries[entnum].m_pNetworkable;
}

// @decomp va=0x1405cd660 symbol=ClientModeShared_ForceHudInputEnabled status=cleaned name=ClientModeShared::ForceHudInputEnabled subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_ForceHudInputEnabled(ClientModeShared* self, bool bEnabled)
{
    self->m_nHudInputEnabledCount = bEnabled ? 1 : 0;
}

// @decomp va=0x1405cd640 symbol=ClientModeShared_SetHudInputEnabled status=cleaned name=ClientModeShared::SetHudInputEnabled subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_SetHudInputEnabled(ClientModeShared* self, bool bEnabled)
{
    int nCount = self->m_nHudInputEnabledCount + (bEnabled ? 1 : -1);
    self->m_nHudInputEnabledCount = (nCount >= 0) ? nCount : 0;
}

// @decomp va=0x1405cd1f0 symbol=ClientModeShared_KeyInput status=cleaned name=ClientModeShared::KeyInput subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientModeShared_KeyInput(ClientModeShared* self, int down, int keynum, const char* pszCurrentBinding)
{
    return self->HudElementKeyInput(down, keynum, pszCurrentBinding) != 0;
}

// @decomp va=0x1405cdf00 symbol=ClientModeShared_DeactivateInGameVGuiContext status=cleaned name=ClientModeShared::DeactivateInGameVGuiContext subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_DeactivateInGameVGuiContext(ClientModeShared* self)
{
    (void)self;
    g_pVGuiContextMgr->AssociatePanelWithContext(-1);
}

// @decomp va=0x1405ccdb0 symbol=ClientModeShared_VGui_Shutdown status=cleaned name=ClientModeShared::VGui_Shutdown subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModeShared_VGui_Shutdown(ClientModeShared* self)
{
    if (self->m_pViewport)
    {
        self->m_pViewport->Destroy(1);
    }
    self->m_pViewport = nullptr;
}

// @decomp va=0x1405c0ec0 symbol=VGui_OnScreenSizeChanged status=cleaned name=VGui_OnScreenSizeChanged subsys=client_entities
extern "C" DECOMP_NOINLINE void VGui_OnScreenSizeChanged()
{
    g_pVGuiSurface_14D40B3B0->GetScreenSize(g_nScreenWide, g_nScreenTall);
    VGui_OnScreenSizeChangedImpl();
}

// @decomp va=0x1405c2270 symbol=CHLClient_GetPlayerNetWorth status=cleaned name=CHLClient::GetPlayerNetWorth subsys=client_entities
extern "C" DECOMP_NOINLINE int CHLClient_GetPlayerNetWorth(void* self, int nPlayerIndex)
{
    (void)self;
    int nNetWorth;
    if (Player_GetNetWorth(nPlayerIndex, &nNetWorth))
    {
        return nNetWorth;
    }
    return 0;
}

// @decomp va=0x1405eb530 symbol=C_BaseAnimatingGameSystem_Name status=cleaned name=C_BaseAnimatingGameSystem::Name subsys=client_entities
extern "C" DECOMP_NOINLINE const char* C_BaseAnimatingGameSystem_Name()
{
    return "C_BaseAnimatingGameSystem";
}

// @decomp va=0x1405eb540 symbol=C_BaseAnimatingGameSystem_LevelShutdownPostEntity status=cleaned name=C_BaseAnimatingGameSystem::LevelShutdownPostEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void C_BaseAnimatingGameSystem_LevelShutdownPostEntity()
{
    g_nBaseAnimatingShutdownFlag = -1;
    g_nBaseAnimatingShutdownCount = 0;
}

// @decomp va=0x14061a690 symbol=C_BaseEntity_GetAttachment_IndexOrigin status=cleaned name=C_BaseEntity::GetAttachment_IndexOrigin subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_BaseEntity_GetAttachment_IndexOrigin(C_BaseEntity* self, int nIndex, Vector* pOutOrigin)
{
    (void)nIndex;
    const Vector* pOrigin = self->GetAbsOrigin();
    pOutOrigin->x = pOrigin->x;
    pOutOrigin->y = pOrigin->y;
    pOutOrigin->z = pOrigin->z;
    return true;
}

// @decomp va=0x14061d3d0 symbol=C_BaseEntity_GetAimEntOrigin status=cleaned name=C_BaseEntity::GetAimEntOrigin subsys=client_entities
extern "C" DECOMP_NOINLINE void C_BaseEntity_GetAimEntOrigin(void* self, C_BaseEntity* pAttachedTo, Vector* pAbsOrigin, QAngle* pAbsAngles)
{
    (void)self;
    const Vector* pOrigin = pAttachedTo->GetAbsOrigin();
    pAbsOrigin->x = pOrigin->x;
    pAbsOrigin->y = pOrigin->y;
    pAbsOrigin->z = pOrigin->z;
    const QAngle* pAngles = pAttachedTo->GetAbsAngles();
    pAbsAngles->x = pAngles->x;
    pAbsAngles->y = pAngles->y;
    pAbsAngles->z = pAngles->z;
}

// @decomp va=0x14061a5d0 symbol=C_BaseEntity_GetAttachment_IndexOriginAngles status=cleaned name=C_BaseEntity::GetAttachment_IndexOriginAngles subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_BaseEntity_GetAttachment_IndexOriginAngles(u8* selfRenderable, int nIndex, Vector* pOutOrigin, QAngle* pOutAngles)
{
    (void)nIndex;
    C_BaseEntity* self = reinterpret_cast<C_BaseEntity*>(selfRenderable - 0x10);
    const Vector* pOrigin = self->GetAbsOrigin();
    pOutOrigin->x = pOrigin->x;
    pOutOrigin->y = pOrigin->y;
    pOutOrigin->z = pOrigin->z;
    const QAngle* pAngles = self->GetAbsAngles();
    pOutAngles->x = pAngles->x;
    pOutAngles->y = pAngles->y;
    pOutAngles->z = pAngles->z;
    return true;
}

// @decomp va=0x14067adc0 symbol=C_Player_SniperCam_GetParams status=cleaned name=C_Player::SniperCam_GetParams subsys=client_entities
extern "C" DECOMP_NOINLINE SniperCamParams_t* C_Player_SniperCam_GetParams(C_BaseEntity* self, SniperCamParams_t* pOutParams)
{
    (void)self;
    DevWarning_8ddb70("No snipercam exists for this player.");
    pOutParams->m_nData2 = 0;
    pOutParams->m_nData0 = 0;
    return pOutParams;
}

// @decomp va=0x140858d50 symbol=C_Player_EyePosition status=cleaned name=C_Player::EyePosition subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* C_Player_EyePosition(C_BaseEntity* self, Vector* pOutPos)
{
    Player_EyePositionImpl(self, pOutPos, true);
    return pOutPos;
}

// @decomp va=0x140869d10 symbol=C_Player_Script_Weapon_ClearOffhand status=cleaned name=C_Player::Script_Weapon_ClearOffhand subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Player_Script_Weapon_ClearOffhand(C_BaseEntity* self, int nSlot)
{
    if ((u32)nSlot >= 3)
    {
        DevWarning_8ddb70("%s: Invalid weapon slot specified: %d", "C_Player::Script_Weapon_ClearOffhand", nSlot);
        return;
    }
    Player_ClearOffhandImpl(self, nSlot);
    self->m_nWeaponDirtyFlags |= 0x3f;
}

// @decomp va=0x14068f710 symbol=C_PointCamera_ScriptSetActive status=cleaned name=C_PointCamera::ScriptSetActive subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PointCamera_ScriptSetActive(C_BaseEntity* self, bool bActive)
{
    if (!self)
    {
        DevWarning_8ddb70(g_szNullEntityError);
    }
    else if (self->m_bIsClientOnly)
    {
        self->m_bActive = bActive;
        return;
    }
    DevWarning_8ddb70("You cannot call SetActive() on a server entity");
}

// @decomp va=0x14068f790 symbol=C_PointCamera_ScriptSetFogEnable status=cleaned name=C_PointCamera::ScriptSetFogEnable subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PointCamera_ScriptSetFogEnable(C_BaseEntity* self, bool bEnable)
{
    if (!self)
    {
        DevWarning_8ddb70(g_szNullEntityError);
    }
    else if (self->m_bIsClientOnly)
    {
        self->m_bFogEnable = bEnable;
        return;
    }
    DevWarning_8ddb70("You cannot call SetFogEnable() on a server entity");
}

// @decomp va=0x14068f750 symbol=C_PointCamera_ScriptSetFOV status=cleaned name=C_PointCamera::ScriptSetFOV subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PointCamera_ScriptSetFOV(C_BaseEntity* self, float flFOV)
{
    if (!self)
    {
        DevWarning_8ddb70(g_szNullEntityError);
    }
    else if (self->m_bIsClientOnly)
    {
        self->m_flFOV = flFOV;
        return;
    }
    DevWarning_8ddb70("You cannot call SetFOV() on a server entity");
}

// @decomp va=0x1406bdcc0 symbol=C_RecipientFilter_GetRecipientIndex status=cleaned name=C_RecipientFilter::GetRecipientIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int C_RecipientFilter_GetRecipientIndex(C_RecipientFilter* self, int nSlot)
{
    if (nSlot < 0 || nSlot >= self->m_nCount)
    {
        return -1;
    }
    return self->m_pRecipients[nSlot];
}

// @decomp va=0x1406bda20 symbol=C_AutoGameSystem_Name status=cleaned name=C_AutoGameSystem::Name subsys=client_entities
extern "C" DECOMP_NOINLINE const char* C_AutoGameSystem_Name(C_AutoGameSystem* self)
{
    return self->m_pszName ? self->m_pszName : "unnamed";
}

// @decomp va=0x1406e7150 symbol=MapSettingsReseter_LevelInitPreEntity status=cleaned name=MapSettingsReseter::LevelInitPreEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void MapSettingsReseter_LevelInitPreEntity()
{
    MapSettingsData_t* pSettings = g_pMapSettings;
    pSettings->m_bEnabled = true;
    pSettings->m_flScale0 = 1.0f;
    pSettings->m_flScale1 = 1.0f;
    pSettings->m_flScale2 = 0.0f;
    pSettings->m_flScale3 = 1.0f;
}

// @decomp va=0x140744a90 symbol=CScreenSpaceEffectManager_ShutdownScreenSpaceEffects status=cleaned name=CScreenSpaceEffectManager::ShutdownScreenSpaceEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void CScreenSpaceEffectManager_ShutdownScreenSpaceEffects()
{
    for (CScreenSpaceEffectRegistration* pReg = g_pScreenSpaceEffectsHead; pReg; pReg = pReg->m_pNext)
    {
        IScreenSpaceEffect* pEffect = pReg->m_pEffect;
        if (pEffect)
        {
            pEffect->Shutdown();
        }
    }
}

// @decomp va=0x140744cb0 symbol=CScreenSpaceEffectManager_DisableAllScreenSpaceEffects status=cleaned name=CScreenSpaceEffectManager::DisableAllScreenSpaceEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void CScreenSpaceEffectManager_DisableAllScreenSpaceEffects()
{
    for (CScreenSpaceEffectRegistration* pReg = g_pScreenSpaceEffectsHead; pReg; pReg = pReg->m_pNext)
    {
        IScreenSpaceEffect* pEffect = pReg->m_pEffect;
        if (pEffect)
        {
            pEffect->Enable(false);
        }
    }
}

// @decomp va=0x140744d80 symbol=CExampleEffect_Shutdown status=cleaned name=CExampleEffect::Shutdown subsys=client_entities
extern "C" DECOMP_NOINLINE void CExampleEffect_Shutdown(CExampleEffect* self)
{
    IMaterialRef* pMat = self->m_pMaterial;
    if (pMat && g_pMaterialSystem)
    {
        if (!self->m_bShutdownSkip)
        {
            pMat->DecrementReferenceCount();
        }
        self->m_pMaterial = nullptr;
    }
}

// @decomp va=0x140770340 symbol=CViewEffects_ClearAllShakes status=cleaned name=CViewEffects::ClearAllShakes subsys=client_entities
extern "C" DECOMP_NOINLINE void CViewEffects_ClearAllShakes(CViewEffects* self)
{
    self->m_pShakeListHead = nullptr;
}

// @decomp va=0x140770800 symbol=CViewEffects_Fade status=cleaned name=CViewEffects::Fade subsys=client_entities
extern "C" DECOMP_NOINLINE void CViewEffects_Fade(CViewEffects* self, const ScreenFade_t* pFade)
{
    float flDuration = (float)pFade->duration * 0.015625f;
    float flHoldTime = (float)pFade->holdTime * 0.015625f;
    CViewEffects_FadeImpl(self, flDuration, flHoldTime, pFade->r, pFade->g, pFade->b, pFade->a, pFade->fadeFlags);
}

// @decomp va=0x1407702d0 symbol=CViewEffects_ApplyShake status=cleaned name=CViewEffects::ApplyShake subsys=client_entities
extern "C" DECOMP_NOINLINE void CViewEffects_ApplyShake(CViewEffects* self, Vector* pOrigin, QAngle* pAngles, float flFactor, float flAngleFactor)
{
    pOrigin->x += self->m_vecShakeAppliedOffset.x * flFactor;
    pOrigin->y += self->m_vecShakeAppliedOffset.y * flFactor;
    pOrigin->z += self->m_vecShakeAppliedOffset.z * flFactor;
    pAngles->x += self->m_flShakeAppliedAnglePitch * flAngleFactor;
    pAngles->z += self->m_flShakeAppliedAngleRoll * flAngleFactor;
}

// @decomp va=0x1408ae090 symbol=C_TraceFilterSimple_ShouldHitEntity status=cleaned name=C_TraceFilterSimple::ShouldHitEntity subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_TraceFilterSimple_ShouldHitEntity(C_TraceFilterSimple* self, void* pHandleEntity, int nContentsMask)
{
    return TraceFilter_StandardShouldHitEntity(pHandleEntity, self->m_pPassEnt, self->m_pExtraShouldHitFunc, nContentsMask, self->m_nCollisionGroup);
}

// @decomp va=0x140771450 symbol=ScriptCreateClientSideVGuiScreen status=cleaned name=ScriptCreateClientSideVGuiScreen subsys=client_entities
extern "C" DECOMP_NOINLINE void* ScriptCreateClientSideVGuiScreen(const char* pName, void* pEnt, const Vector* pOrigin, const QAngle* pAngles, float flWidth, float flHeight)
{
    return CreateClientSideVGuiScreenImpl(pName, pEnt, *pOrigin, *pAngles, flWidth, flHeight);
}

namespace ClientEntityState
{
struct Position
{
    u32 x, y, z;
};

struct Rotation
{
    u32 pitch, yaw;
    float roll;
};

struct Pose
{
    Position position;
    Rotation angles;
};

struct Entity
{
    byte pad[0x98];
    u32 flags;
    byte reserved[0x2638 - 0x9c];
    Pose primary, alternate;
};

// @decomp va=0x140826f30 symbol=GetEntityPose_140826F30 status=cleaned name=GetEntityPose subsys=client_entities
extern "C" DECOMP_NOINLINE u32 GetEntityPose_140826F30(const Entity* state, Position* position, Rotation* angles)
{
    u32 yaw;
    float roll;
    if (static_cast<bool>((state->flags >> 1) & 1))
    {
        position->x = state->alternate.position.x;
        position->y = state->alternate.position.y;
        position->z = state->alternate.position.z;
        angles->pitch = state->alternate.angles.pitch;
        yaw = state->alternate.angles.yaw;
        angles->yaw = yaw;
        roll = state->alternate.angles.roll;
    }
    else
    {
        position->x = state->primary.position.x;
        position->y = state->primary.position.y;
        position->z = state->primary.position.z;
        angles->pitch = state->primary.angles.pitch;
        yaw = state->primary.angles.yaw;
        angles->yaw = yaw;
        roll = state->primary.angles.roll;
    }
    angles->roll = roll;
    return yaw;
}

extern "C" u8* GetMoveParent_1407D8850(void*);

// @decomp va=0x1408ceef0 symbol=IsAllowedToAttachZiplines_Impl_1408CEEF0 status=cleaned name=IsAllowedToAttachZiplines_Impl subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsAllowedToAttachZiplines_Impl_1408CEEF0(u8* entity)
{
    using PtrFn = void* (*)(u8*);
    if (!entity)
        return false;
    if ((*reinterpret_cast<PtrFn**>(entity))[0x590 / 8](entity))
        return false;
    if (!static_cast<bool>((*reinterpret_cast<u32*>(entity + 0x394) >> 20) & 1))
        return false;
    u8* root = GetMoveParent_1407D8850(entity);
    if (!(*reinterpret_cast<PtrFn**>(root))[0x558 / 8](root))
        return true;
    return static_cast<bool>((*reinterpret_cast<u32*>(root + 0x394) >> 20) & 1);
}
}
