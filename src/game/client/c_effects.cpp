#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <string.h>
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client rendering, shadows, viewmodels, ropes, HUD messages,
// screen-space effects, debug overlay, view effects, beams, and particles
// ---------------------------------------------------------------------------

struct CConVarIntFx
{
    u8 pad0[0x6c];
    int m_nValue; // +0x6c
};

struct CConVarFloatFx
{
    u8 pad0[0x68];
    float m_flValue; // +0x68
};

struct CGlobalVarsFx
{
    u8 pad0[0x08];
    int m_nFrameCount; // +0x08
};

struct CEntSlotFx
{
    void* m_pEntity;
    int m_nSerial;
    int m_pad0c;
    void* m_pPrev;
    void* m_pNext;
};

struct CMat4x4
{
    float m[4][4];
};

struct CMat3x4
{
    float m[3][4];
};

class IMemAllocFx
{
public:
    virtual void vf00() = 0;
    virtual void* Alloc(size_t sz) = 0; // +0x08
    virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void Free(void* p) = 0; // +0x28
};

struct CShadowEntry
{
    u8 pad0[0x2c];
    Vector m_vecMins;   // +0x2c
    Vector m_vecMaxs;   // +0x38
    u8 pad44[0x2c];
    CMat4x4 m_WorldToTex; // +0x70
    CMat4x4 m_ViewProj;   // +0xb0
    CMat4x4 m_WorldMat;   // +0xf0
    u8 pad130[0x10];      // total 0x140 (320 bytes = 5 * 64)
};

struct CShadowPoolBlock
{
    void* m_pTexture;
    u8 pad08[0x8020]; // total 0x8028
};

struct CClientShadowMgrObj
{
    void** vftable;
    int m_nFrameIdx; // +0x08
    u8 pad0c[0x1c4];
    CShadowEntry* m_pShadows; // +0x1d0
    void* m_pPoolField1D8;    // +0x1d8
    s64 m_nAllocFlags;        // +0x1e0
    u8 pad1e8[0x98];          // +0x1e8..+0x280
    int m_nLastFrame;         // +0x280
    u16 m_nAtlasWidth;        // +0x284
    u16 m_nAtlasHeight;       // +0x286
    u8 pad288[0x08];
    u8 m_bShadowsEnabled;     // +0x290
};

struct CGpuConfigInfo
{
    u8 pad0[0x14];
    u32 m_nFlags; // +0x14 (bit 25 = shadows enabled)
};

class IMatSystemFx
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual void* QueryHardwareConfig(const char* name, void* reserved) = 0; // +0xd0
    virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual CGpuConfigInfo* GetCurrentConfig() = 0; // +0xe8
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
    virtual void vf270() = 0;
    virtual void AddReleaseFunc(void* fn) = 0; // +0x278
    virtual void RemoveReleaseFunc(void* fn) = 0; // +0x280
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
    virtual void vf3e8() = 0;
    virtual class IMatRenderCtxFx* GetRenderContext() = 0; // +0x3f0
};

class IMatRenderCtxFx
{
public:
    virtual void vf00() = 0;
    virtual void Release() = 0; // +0x08
    virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0;
    virtual void DecrementReferenceCount() = 0; // +0x68
    virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual void ClearBuffers(bool bColor, bool bDepth, bool bStencil) = 0; // +0xd0
    virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0;
    virtual void SetDepthRange(float z) = 0; // +0xf0
    virtual void vff8() = 0; virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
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
    virtual void vf358() = 0; virtual void vf360() = 0;
    virtual void ClearColor4f(float r, float g, float b, float a) = 0; // +0x368
};

struct CViewRenderObj
{
    u8 pad0[0x1a94a0];
    IMatRenderCtxFx* m_pTexture; // +0x1a94a0
    u8 m_bBorrowed;              // +0x1a94a8
};

struct CVtableObj
{
    void** vftable;
};

class IBaseEntFx
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual const Vector* GetRenderOrigin() = 0; // +0x40
    virtual void vf48() = 0; virtual void vf50() = 0;
    virtual void* GetModel() = 0; // +0x58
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
    virtual void vf320() = 0;
    virtual void UpdateVisibility() = 0; // +0x328
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0;
    virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0;
    virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0;
    virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0;
    virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0;
    virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0;
    virtual bool IsPlayer() = 0; // +0x4b8
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0;
    virtual void* GetBaseCombatCharacter() = 0; // +0x550
};

struct CViewModelEnt : public IBaseEntFx
{
    u8 pad08[0x08];
    IBaseEntFx* m_pRenderable; // +0x10 (subobject vptr)
    u8 pad18[0x78];
    s16 m_nModelIndex90;       // +0x90
    u8 pad92[0x1a];
    int m_nFieldAC;            // +0xac
    u8 padB0[0x33c];
    u32 m_nEffects3EC;         // +0x3ec
    u8 pad3F0[0x33a];
    u16 m_nRenderHandle72A;    // +0x72a
    u8 pad72C[0x18];
    int m_nField744;           // +0x744
    u8 pad748[0x20];
    u8 m_bFlag768;             // +0x768
    u8 pad769[0x2ab];
    u8 m_bOldA14;              // +0xa14
    u8 m_bSavedA15;            // +0xa15
    u8 m_bOldA16;              // +0xa16
    u8 padA17[0x129];
    u32 m_nRopeFlagsB40;       // +0xb40
    u8 padB44[0x348];
    int m_nRopeFieldE8C;       // +0xe8c
    u8 padE90[0x58];
    u8 m_bBoneSetupEE8;        // +0xee8
    u8 padEE9[0x0b];
    int m_nFieldEF4;           // +0xef4
    u8 padEF8[0x1c];
    int m_nFieldF14;           // +0xf14
    u8 padF18[0x104];
    int m_nSaved101C;          // +0x101c
    u8 pad1020[0x08];
    u8 m_bSaved1028;           // +0x1028
    u8 pad1029[0x13];
    int m_nSaved103C;          // +0x103c
    int m_nSaved1040;          // +0x1040
    u8 pad1044[0x9c];
    void* m_pStudioHdr10E0;    // +0x10e0
    u8 pad10E8[0x218];
    u32 m_hCloneOwner1300;     // +0x1300
    u8 pad1304[0x24];
    CViewModelEnt* m_pCloneSrc1328; // +0x1328
    u8 pad1330[0x08];
    CViewModelEnt* m_pCloneSrc1338; // +0x1338
    u8 pad1340[0x398];
    u32 m_hOwner16D8;          // +0x16d8
    u8 pad16DC[0x408];
    int m_nSavedModel1AE4;     // +0x1ae4
    u8 pad1AE8[0x1faa];
    u8 m_bIsLocalPlayer3A92;   // +0x3a92
    u8 pad3A93[0x11a1];
    u32 m_hWeapon4C34;         // +0x4c34
};

struct CRenderListSlot
{
    u32 m_nFlags;
    u32 pad04;
    u64 pad08;
};

struct CHudCloseCaptionObj
{
    u8 pad0[0x2e0];
    u8 m_SubObj2E0[0x38]; // +0x2e0
    u8 m_SubObj318[0x20]; // +0x318
    int m_hFontNormal;    // +0x338
    int m_hFontItalic;    // +0x33c
    int m_hFontBold;      // +0x340
    int m_hFontBoldItalic;// +0x344
    u8 pad348[0x30];
    u8 m_bIsTimeshift;    // +0x378
    u8 m_bLevelActive;    // +0x379
    u8 pad37A[0x76];
    u8 m_bDirty3F0;       // +0x3f0
    u8 pad3F1[0x3f];
    u8 m_bResetting430;   // +0x430
};

struct CHudMessageObj
{
    u8 pad0[0x210];
    int m_nCurFont;       // +0x210
    int m_nDefaultFont;   // +0x214
    u8 pad218[0xc0];
    u8 m_MsgSlots[0x180]; // +0x2d8
    u8 pad458[0x58];
    int m_nField4B0;      // +0x4b0
    u32 pad4B4;
    u64 m_nField4B8;      // +0x4b8
    u8 m_bActive4C0;      // +0x4c0
    u8 pad4C1[0x17];
    int m_nFont4D8;       // +0x4d8
    u8 pad4DC[0x1c];
    int m_nTextCount4F8;  // +0x4f8
};

struct CHudDrawCmd
{
    int m_nFont;  // +0x00
    s16 m_nX;     // +0x04
    s16 m_nY;     // +0x06
    u16 m_nCh;    // +0x08
    u8 m_nType;   // +0x0a
    u8 m_nR;      // +0x0b
    u8 m_nG;      // +0x0c
    u8 m_nB;      // +0x0d
    u8 m_nA;      // +0x0e
};

class IVGuiPanelFx
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0;
    virtual void SetPos(void* vp, int x, int y) = 0; // +0x10
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0;
    virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0;
    virtual void SetSize(void* vp, int w, int h) = 0; // +0x58
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0;
    virtual void PaintTraverse(void* vp) = 0; // +0xf8
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void SetVisible(bool bVis) = 0; // +0x130
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void GetScreenSize(int& w, int& h) = 0; // +0x1a8
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void SetPaintBackgroundEnabled(bool b) = 0; // +0x268
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0;
    virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual int GetFontTall(int font) = 0; // +0x2c0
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
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0;
    virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0;
    virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual u16 CreateDefaultTexture() = 0; // +0x520
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0;
    virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0;
    virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0;
    virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0;
    virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0;
    virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0;
    virtual void vf628() = 0; virtual void vf630() = 0;
    virtual int GetTextWidth(int font, const char* str) = 0; // +0x638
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
    virtual bool ShouldDrawOverlay() = 0; // +0x778
};

class ISchemeMgrFx
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual int GetFont(const char* name, bool proportional) = 0; // +0x18
    virtual void vf20() = 0;
    virtual int GetScheme(const char* tag) = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual ISchemeMgrFx* GetIScheme(int hScheme) = 0; // +0x48
};

class IScreenSpaceEffect
{
public:
    virtual void Init() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void Enable(bool bEnable) = 0; // +0x20
    virtual bool IsEnabled() = 0; // +0x28
};

struct CScreenSpaceEffectReg
{
    const char* m_pszName;
    IScreenSpaceEffect* m_pEffect; // +0x08
    CScreenSpaceEffectReg* m_pNext; // +0x10
};

class IScreenSpaceEffectMgr
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0;
    virtual IScreenSpaceEffect* GetScreenSpaceEffect(const char* name) = 0; // +0x10
    virtual void SetEffectParams(IScreenSpaceEffect* pEffect, void* pParams) = 0; // +0x18
    virtual void vf20() = 0;
    virtual void EnableEffect(IScreenSpaceEffect* pEffect) = 0; // +0x28
    virtual void vf30() = 0;
    virtual void DisableEffect(IScreenSpaceEffect* pEffect) = 0; // +0x38
};

class IEngineClientFx
{
public:
    virtual Vector* GetLightForPoint(Vector* outColor, const Vector* pos, bool bClamp, float flScale, void* pZero) = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0;
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0;
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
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
    virtual void vf608() = 0; virtual void vf610() = 0;
    virtual bool IsInGame() = 0; // +0x618
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0;
    virtual const char* GetLevelName() = 0; // +0x690
};

class IDebugOverlayFx
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0;
    virtual bool HasOverlays() = 0; // +0xb8
    virtual void AddEntityTextOverlay(const Vector* pos, int line, float duration, int r, int g, int b, int a, const char* fmt, const char* text) = 0; // +0xc0
};

class IViewRenderFx
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void GetViewSize(int* w, int* h) = 0; // +0x78
    virtual CMat4x4* GetEyeViewProj(bool eye) = 0; // +0x80
    virtual bool IsEyeActive(bool eye) = 0; // +0x88
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0;
    virtual void vff0() = 0;
    virtual void SetViewModelVisible(bool bVis) = 0; // +0xf8
};

struct CViewRenderBeamsObj
{
    void** vftable;
    u8 pad08[0x18];
    void* m_pFreeBeams;   // +0x20
    void* m_pActiveBeams; // +0x28
    void* m_pBeamHead;    // +0x30
    int m_nMaxBeams;      // +0x38
};

struct CBeamInfo
{
    int m_nType;         // +0x00
    u8 pad04[0x58];
    float m_flLife;      // +0x5c
    u8 pad60[0x18];
    int m_nSegments;     // +0x78
    int m_nModelIndex;   // +0x7c
    Vector m_vecColor;   // +0x80..0x88
    u8 pad8C[0x08];
    u32 m_nFlags;        // +0x94
};

struct CBeamObj
{
    u8 pad0[0x50];
    int m_nType;         // +0x50
    u32 m_nFlags;        // +0x54
    u8 pad58[0xa8];
    Vector m_vecColor;   // +0x100..0x108
    u8 pad10C[0x08];
    int m_nModelIndex;   // +0x114
    float m_flSegments;  // +0x118
};

struct CViewEffectsObj
{
    void** vftable;
    u8 m_bFlag08;     // +0x08
    u8 pad09[0x07];
    void* m_pFades;   // +0x10
    s64 m_nFadeAlloc; // +0x18
    s64 m_nFadeGrow;  // +0x20
    int m_nFadeCount; // +0x28
};

struct CParticleQueryObj
{
    u8 pad0[0x10];
    CMat4x4 m_EyeMatrices[2]; // +0x10..+0x90
    int m_nViewW;             // +0x90
    int m_nViewH;             // +0x94
};

struct CParticleTraceReq
{
    u8 pad0[0x50];
    u64 m_pFilter; // +0x50 (rsp+0x80 when req at rsp+0x30)
};

struct CParticleTraceRes
{
    u8 pad0[0x39];
    u8 m_bHit; // +0x39 (rsp+0xd9 when res at rsp+0xa0)
    u8 pad3A[0x146];
};

class IEngineTraceFx
{
public:
    virtual void vf00() = 0;
    virtual void TraceRay(const void* ray, u32 mask, void* traceOut) = 0; // +0x08
};

struct CParticleLightingParams
{
    Vector m_vecPos;  // +0x00
    float m_flRadius; // +0x0c
    float m_flScale;  // +0x10
    float m_flBias;   // +0x14
    u8 m_bFlag18;     // +0x18
    u8 m_bAttenuate;  // +0x19
    u8 m_bFlag1A;     // +0x1a
    u8 m_bFlag1B;     // +0x1b
};

struct CDebugOverlayPanel : public IVGuiPanelFx
{
    u8 pad08[0x270];
    int m_hFont;      // +0x278
    u16 m_nTextureId; // +0x27c
};

// Globals
extern IMatSystemFx* g_pMatSystemConfig;
extern IMatSystemFx* g_pMatSystem;
extern CGlobalVarsFx* g_pGlobalVarsFx;
extern CConVarIntFx* g_pCvarShadowHigh;
extern CConVarIntFx* g_pCvarShadowSizeHigh;
extern CConVarIntFx* g_pCvarShadowShiftHigh;
extern CConVarIntFx* g_pCvarShadowSizeLow;
extern CConVarIntFx* g_pCvarShadowShiftLow;
extern CShadowPoolBlock g_ShadowPoolBlocks[];
extern IMemAllocFx* g_pMemAllocFx;
extern CVtableObj g_GlobalTempEnts;
extern CVtableObj g_GlobalBeams;
extern int g_nViewRenderJobHandle;
extern u8 g_ViewRenderJobArray[];
extern CConVarIntFx* g_pCvarViewModelAnim;
extern CEntSlotFx g_EntSlotTableFx[];
extern u32 g_hLocalPlayerFx;
extern CRenderListSlot g_RenderListSlots[];
extern IViewRenderFx* g_pViewRenderFx;
extern CConVarIntFx* g_pCvarWeaponCloneUpdate;
extern u32 (*g_pfnGetCurrentThreadId)();
extern u32 g_nMainThreadIdFx;
extern CVtableObj g_RopeRenderSystem;
extern CConVarIntFx* g_pCvarRopeDraw;
extern IVGuiPanelFx* g_pVGuiIPanelFx;
extern IVGuiPanelFx* g_pVGuiSurfaceFx;
extern IVGuiPanelFx* g_pVGuiFontSurfaceFx;
extern ISchemeMgrFx* g_pVGuiSchemeMgrFx;
extern IEngineClientFx* g_pEngineClientFx;
extern CVtableObj g_CommandLineFx;
extern u8 g_bCommandLineInitFx;
extern CScreenSpaceEffectReg* g_pScreenSpaceEffectsHead;
extern IDebugOverlayFx* g_pDebugOverlayFx;
extern CConVarFloatFx* g_pCvarClearAlphaFx;
extern u8 g_ParticleQueryLock[];
extern void (*g_pfnEnterCritSec)(void*);
extern void (*g_pfnLeaveCritSec)(void*);
extern int g_nParticleLockFieldA;
extern int g_nParticleLockFieldB;
extern int g_nParticleLockFieldC;
extern IEngineTraceFx* g_pEngineTraceFx;
extern CVtableObj g_ParticleSoundSystem;

// Extern functions
extern void ShadowMgr_InitTextures(CClientShadowMgrObj* self, int zero, void* pHwCfg);
extern void ShadowMgr_OnRelease();
extern void ShadowMgr_ShutdownTextures(CClientShadowMgrObj* self);
extern void ShadowMgr_PurgeList(void* pList);
extern void MatrixMultiply(const CMat4x4* a, const CMat4x4* b, CMat4x4* out);
extern void ShadowMgr_RebuildAtlas(CClientShadowMgrObj* self);
extern IMemAllocFx* CreateGlobalMemAlloc();
extern void JT_WaitForJobFx(int handle, void* slot);
extern void ViewRender_PostJobWait();
extern void BaseEnt_InitStudioHdr(void* self);
extern void ViewModel_UpdateAnim(void* self);
extern void BaseEnt_UpdateVisFx(void* self);
extern bool BaseEnt_ShouldDrawFx(void* self);
extern void BaseEnt_SaveDataUpdateFx(void* self);
extern void ViewModel_PostSave(void* pBase);
extern void ViewModel_PreUpdate(void* pBase);
extern int BaseEnt_GetModelType(void* pBase);
extern void BaseEnt_PostDataUpdateFx(void* self, int updateType);
extern bool BaseEnt_IsTransparentFx(void* self);
extern void BaseEnt_SetupBonesFx(void* pRend, void* a, int b, u32 mask, float t);
extern bool WeaponClone_IsVisible(void* pSrc);
extern bool WeaponClone_IsAltMode(void* pSrc);
extern void WeaponClone_SetFade(void* self, float fl, int zero);
extern void WeaponClone_UpdateNormal(void* self);
extern void WeaponClone_SetupBonesMain(void* self, void* a, int b, float t);
extern void WeaponClone_SetupBonesWorker(void* self, int b, float t);
extern bool Rope_ShouldDraw(void* pBase);
extern void Rope_UpdateMesh(void* pBase);
extern bool Player_IsInScopeFx(void* pPlayer);
extern void CloseCaption_ClearItems(void* pSub);
extern void CloseCaption_ResetQueue(void* pSub);
extern const char* V_stristr_Fx(const char* a, const char* b);
extern void Panel_ApplySchemeSettingsFx(void* self, void* pScheme);
extern void HudMessage_ResetLayout(void* pBase);
extern void Client_HookUserMessageFx(void* self, const char* name, void* fn);
extern void HudMessage_MsgFunc_HudText();
extern void HudMessage_MsgFunc_HudMsg();
extern bool CHudElement_ShouldDraw(void* self);
extern CHudDrawCmd* HudMessage_AllocDrawCmd(void* pBase);
extern void ViewRender_SetupDepthPass(IMatRenderCtxFx* pCtx, void* pView, int zero, void* pTarget);
extern void ViewRender_DrawDepthPass(IMatRenderCtxFx* pCtx, void* self, void* pView, int zero);
extern CBeamObj* Beams_AllocBeam(void* self, CBeamInfo* pInfo);
extern void ViewEffects_MsgFunc_Shake();
extern void ViewEffects_MsgFunc_Fade();
extern int Particle_EmitSound(int flags, void* a, void* b, void* c, int d, int e, int z1, int z2);
extern void Ray_InitPoints(void* pRay, const Vector* pStart, const Vector* pEnd, const Vector* pStart2);
extern float Particle_SampleLighting(void* pQuery, CParticleLightingParams* pParams);

extern "C" {

// ===========================================================================
// CClientShadowMgr / CViewRender
// ===========================================================================

// @decomp va=0x1405cf610 symbol=CClientShadowMgr_vfunc_20 status=cleaned name=CClientShadowMgr::vfunc_20 subsys=client_entities
void CClientShadowMgr_vfunc_20(CClientShadowMgrObj* self)
{
    void* pHwCfg = g_pMatSystemConfig->QueryHardwareConfig("MaterialSystemHardwareConfig015", nullptr);
    if (self->m_bShadowsEnabled)
        ShadowMgr_InitTextures(self, 0, pHwCfg);
    g_pMatSystem->AddReleaseFunc((void*)ShadowMgr_OnRelease);
}

// @decomp va=0x1405d6560 symbol=CViewRender_vfunc_10 status=cleaned name=CViewRender::vfunc_10 subsys=client_entities
void CViewRender_vfunc_10(void* self)
{
    int h = g_nViewRenderJobHandle;
    JT_WaitForJobFx(h, g_ViewRenderJobArray + ((u64)(h & 0xfff) << 6));
    ViewRender_PostJobWait();
}

// ===========================================================================
// C_BaseViewModel / C_CombatWeaponClone / C_RopeKeyframe
// ===========================================================================

// @decomp va=0x140628c30 symbol=C_BaseViewModel_vfunc_8 status=cleaned name=C_BaseViewModel::vfunc_8 subsys=client_entities
void C_BaseViewModel_vfunc_8(CViewModelEnt* self)
{
    self->m_nSaved101C = self->m_nFieldAC;
    self->m_nSaved1040 = self->m_nFieldF14;
    self->m_nSaved103C = self->m_nFieldEF4;
    self->m_bSaved1028 = self->m_bOldA16;
    self->m_bSavedA15 = self->m_bOldA14;
    BaseEnt_SaveDataUpdateFx(self);
    ViewModel_PostSave((u8*)self - 0x18);
    self->m_nSavedModel1AE4 = self->m_nModelIndex90;
}

// @decomp va=0x14062e5b0 symbol=C_CombatWeaponClone_vfunc_243 status=cleaned name=C_CombatWeaponClone::vfunc_243 subsys=client_entities
void C_CombatWeaponClone_vfunc_243(void* self, void* a, int b, float t)
{
    if (g_pfnGetCurrentThreadId() == g_nMainThreadIdFx)
        WeaponClone_SetupBonesMain(self, a, b, t);
    else
        WeaponClone_SetupBonesWorker(self, b, t);
}

// ===========================================================================
// CHudCloseCaption / CHudMessage / CScreenSpaceEffectManager / CHudTrain
// ===========================================================================

// @decomp va=0x1406f4ec0 symbol=CHudCloseCaption_vfunc_5 status=cleaned name=CHudCloseCaption::vfunc_5 subsys=client_entities
void CHudCloseCaption_vfunc_5(CHudCloseCaptionObj* self)
{
    self->m_bResetting430 = 1;
    CloseCaption_ClearItems(self->m_SubObj318);
    self->m_bDirty3F0 = 0;
    self->m_bResetting430 = 0;
}

// @decomp va=0x1406f79c0 symbol=CHudCloseCaption_vfunc_6 status=cleaned name=CHudCloseCaption::vfunc_6 subsys=client_entities
void CHudCloseCaption_vfunc_6(CHudCloseCaptionObj* self)
{
    if (self->m_bResetting430)
    {
        CloseCaption_ClearItems(self->m_SubObj318);
        self->m_bDirty3F0 = 0;
    }
}

// @decomp va=0x140725c90 symbol=CHudMessage_vfunc_94 status=cleaned name=CHudMessage::vfunc_94 subsys=client_entities
void CHudMessage_vfunc_94(IVGuiPanelFx* self, void* pScheme)
{
    Panel_ApplySchemeSettingsFx(self, pScheme);
    self->SetPaintBackgroundEnabled(false);
    HudMessage_ResetLayout((u8*)self - 0x50);
}

// @decomp va=0x140725eb0 symbol=CHudMessage_vfunc_6 status=cleaned name=CHudMessage::vfunc_6 subsys=client_entities
void CHudMessage_vfunc_6(CHudMessageObj* self)
{
    memset(self->m_MsgSlots, 0, sizeof(self->m_MsgSlots));
    self->m_nField4B0 = 0;
    self->m_nField4B8 = 0;
    self->m_bActive4C0 = 0;
}

// @decomp va=0x140728430 symbol=CHudMessage_vfunc_0 status=cleaned name=CHudMessage::vfunc_0 subsys=client_entities
void CHudMessage_vfunc_0(u8* self, int x, int y)
{
    CHudDrawCmd* pCmd = HudMessage_AllocDrawCmd(self - 0x2c8);
    if (pCmd)
    {
        pCmd->m_nType = 1;
        pCmd->m_nX = (s16)x;
        pCmd->m_nY = (s16)y;
    }
}

// @decomp va=0x140728470 symbol=CHudMessage_vfunc_1 status=cleaned name=CHudMessage::vfunc_1 subsys=client_entities
void CHudMessage_vfunc_1(u8* self, int r, int g, int b, int a, int ch)
{
    CHudDrawCmd* pCmd = HudMessage_AllocDrawCmd(self - 0x2c8);
    if (pCmd)
    {
        pCmd->m_nA = (u8)a;
        pCmd->m_nCh = (u16)ch;
        pCmd->m_nType = 2;
        pCmd->m_nR = (u8)r;
        pCmd->m_nG = (u8)g;
        pCmd->m_nB = (u8)b;
    }
}

// @decomp va=0x140728590 symbol=CHudMessage_vfunc_4 status=cleaned name=CHudMessage::vfunc_4 subsys=client_entities
void CHudMessage_vfunc_4(CHudMessageObj* self, int font)
{
    self->m_nCurFont = font;
    CHudDrawCmd* pCmd = HudMessage_AllocDrawCmd((u8*)self - 0x2c8);
    if (pCmd)
    {
        pCmd->m_nType = 3;
        pCmd->m_nFont = self->m_nCurFont;
    }
}

// @decomp va=0x1407285d0 symbol=CHudMessage_vfunc_5 status=cleaned name=CHudMessage::vfunc_5 subsys=client_entities
void CHudMessage_vfunc_5(CHudMessageObj* self)
{
    self->m_nCurFont = self->m_nDefaultFont;
    CHudDrawCmd* pCmd = HudMessage_AllocDrawCmd((u8*)self - 0x2c8);
    if (pCmd)
    {
        pCmd->m_nType = 3;
        pCmd->m_nFont = self->m_nCurFont;
    }
}

// @decomp va=0x140747f90 symbol=CHudTrain_vfunc_94 status=cleaned name=CHudTrain::vfunc_94 subsys=client_entities
void CHudTrain_vfunc_94(IVGuiPanelFx* self, void* pScheme)
{
    Panel_ApplySchemeSettingsFx(self, pScheme);
    self->SetPaintBackgroundEnabled(false);
}

// ===========================================================================
// CDebugOverlay / CViewRenderBeams / CViewEffects / C_ParticleSystemQuery
// ===========================================================================

// @decomp va=0x1407496e0 symbol=CDebugOverlay_vfunc_33 status=cleaned name=CDebugOverlay::vfunc_33 subsys=client_entities
void CDebugOverlay_vfunc_33(IVGuiPanelFx* self)
{
    self->SetVisible(self->ShouldDrawOverlay());
}

// @decomp va=0x140749710 symbol=CDebugOverlay_vfunc_239 status=cleaned name=CDebugOverlay::vfunc_239 subsys=client_entities
bool CDebugOverlay_vfunc_239(void* self)
{
    return g_pDebugOverlayFx->HasOverlays() != 0;
}

// @decomp va=0x14083d360 symbol=C_ParticleSystemQuery_vfunc_52 status=cleaned name=C_ParticleSystemQuery::vfunc_52 subsys=client_entities
void C_ParticleSystemQuery_vfunc_52(void* self)
{
    g_pfnEnterCritSec(g_ParticleQueryLock);
    g_nParticleLockFieldA = 0;
    g_nParticleLockFieldB = 0;
    g_nParticleLockFieldC = 0;
    g_pfnLeaveCritSec(g_ParticleQueryLock);
}

// @decomp va=0x14083d3b0 symbol=C_ParticleSystemQuery_vfunc_9 status=cleaned name=C_ParticleSystemQuery::vfunc_9 subsys=client_entities
void C_ParticleSystemQuery_vfunc_9(void* self, const Vector* pPos, Vector* pOutColor, float flScale)
{
    if (g_pEngineClientFx->IsInGame())
    {
        Vector tmp;
        Vector* pCol = g_pEngineClientFx->GetLightForPoint(&tmp, pPos, false, flScale, nullptr);
        pOutColor->x = pCol->x;
        pOutColor->y = pCol->y;
        pOutColor->z = pCol->z;
    }
    else
    {
        pOutColor->x = 1.0f;
        pOutColor->y = 1.0f;
        pOutColor->z = 1.0f;
    }
}

// @decomp va=0x14083d580 symbol=C_ParticleSystemQuery_vfunc_12 status=cleaned name=C_ParticleSystemQuery::vfunc_12 subsys=client_entities
void C_ParticleSystemQuery_vfunc_12(void* self, int* pOut, size_t count)
{
    if (count)
        __stosd((unsigned long*)pOut, 0xffffffffu, count);
}

// @decomp va=0x14083d6d0 symbol=C_ParticleSystemQuery_vfunc_14 status=cleaned name=C_ParticleSystemQuery::vfunc_14 subsys=client_entities
void C_ParticleSystemQuery_vfunc_14(void* self, void* a, void* b, int d, void* c, int e, int* pOutHandle)
{
    if (g_pEngineClientFx->IsInGame())
        *pOutHandle = Particle_EmitSound(0x10, a, b, c, d, e, 0, 0);
}

} // extern "C"
