#include "tier0/platform.h"
#include <string.h>
#include <stdarg.h>
#include <math.h>

#pragma function(memset)
#pragma intrinsic(strlen)

// ---------------------------------------------------------------------------
// Source Engine GameUI / HUD Elements, Panels, RUI & Sound Helpers
// ---------------------------------------------------------------------------

struct VGuiMsgMapEntryRui
{
    u8    m_pad00[0x28];
    void* m_pBaseMap;   // +0x28
    void* m_pGetBaseFn; // +0x30
};

struct VGuiDataMapEntryRui
{
    u8    m_pad00[0x20];
    void* m_pBaseMap;   // +0x20
    void* m_pGetBaseFn; // +0x28
};

struct VGuiKeyBindingMapRui
{
    u8    m_pad00[0x28];
    void* m_pBaseMap;   // +0x28
    u8    m_pad30[0x40];
    void* m_pGetBaseFn; // +0x70
};

struct ISymbolTableRui2
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual u32  AddString(const char* psz, bool bFlag); // +0x18
};

struct SymbolTableHolderRui2
{
    void** m_pVftable;
};

struct IVGuiPanelRui2
{
    virtual void* GetVPanel() = 0; // +0x00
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
    virtual void vf168() = 0;
    virtual u8*  GetParent() = 0; // +0x170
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
    virtual void vf5f8() = 0; virtual void vf600() = 0;
    virtual bool IsLabelPanel608() = 0; // +0x608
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
    virtual void vf770() = 0;
    virtual void SetText778(const char* psz, int a, int b, void* p) = 0; // +0x778
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0;
    virtual void OnEvent870(void* pArg) = 0; // +0x870
    virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0;
    virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0;
    virtual void vf8b8() = 0; virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0;
    virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0;
    virtual void vf8f8() = 0; virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0;
    virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0; virtual void vf930() = 0;
    virtual void vf938() = 0; virtual void vf940() = 0; virtual void vf948() = 0; virtual void vf950() = 0;
    virtual void vf958() = 0; virtual void vf960() = 0; virtual void vf968() = 0; virtual void vf970() = 0;
    virtual void vf978() = 0; virtual void vf980() = 0; virtual void vf988() = 0; virtual void vf990() = 0;
    virtual void vf998() = 0; virtual void vf9a0() = 0;
    virtual void SetFlag9A8(int idx, bool val) = 0; // +0x9a8
};

struct CNestedPanelRui2
{
    void** m_pVftable;    // +0x00
    u8     m_pad08[0x278];
    void*  m_pManager;    // +0x280
    u8     m_pad288[0x4c];
    u32    m_nSymbol;     // +0x2d4
    char   m_szPath[0x104]; // +0x2d8
};

struct HudAnimCtrlRui2
{
    u8  m_pad00[0x2e4];
    u16 m_symColor; // +0x2e4
    u16 m_pad2e6;
    u16 m_symX;     // +0x2e8
    u16 m_symY;     // +0x2ea
    u16 m_symW;     // +0x2ec
    u16 m_symH;     // +0x2ee
};

struct HudPanelRui2 : public IVGuiPanelRui2
{
    u8    m_pad08[0x12c];
    u8    m_nColorR;      // +0x134
    u8    m_nColorG;      // +0x135
    u8    m_nColorB;      // +0x136
    u8    m_nColorA;      // +0x137
    u32   m_pad138;
    int   m_nBaseX;       // +0x13c
    int   m_nBaseY;       // +0x140
    int   m_nBaseW;       // +0x144
    int   m_nBaseH;       // +0x148
    u8    m_pad14c[0x13c];
    void* m_pLabel288;    // +0x288
    u8    m_pad290[0x78];
    void* m_pCbFn308;     // +0x308
    void* m_pCbCtx310;    // +0x310
};

struct HudLabelPanelRui2 : public IVGuiPanelRui2
{
    u8    m_pad08[0x280];
    void* m_pLabel288; // +0x288
    u8    m_pad290[0x78];
    void* m_pCbFn308;  // +0x308
    void* m_pCbCtx310; // +0x310
};

struct HudScriptOwnerRui2
{
    u8    m_pad00[0xfa20];
    void* m_pVM;   // +0xfa20
    int   m_nSlot; // +0xfa28
};

struct CClientScriptHudElementRui2
{
    u8                  m_pad00[0x28];
    HudPanelRui2*       m_pPanel;        // +0x28
    void*               m_pScriptHandle; // +0x30
    HudScriptOwnerRui2* m_pOwner;        // +0x38
    u8                  m_pad40[0x68];
    u32                 m_nAnimFlagsA8;  // +0xa8
    u8                  m_padAC[0x44];
    float               m_flPulseMinF0;  // +0xf0
    float               m_flPulseRangeF4;// +0xf4
    float               m_flPulseFreqF8; // +0xf8
    float               m_flPulseStartFC;// +0xfc
    float               m_flDistScaleMin;// +0x100
    float               m_flDistScaleMax;// +0x104
    float               m_flDistMin;     // +0x108
    float               m_flDistMax;     // +0x10c
};

struct ScriptValOutRui2
{
    u64 m_q00;
    u32 m_dw08;
    u32 m_dw0c;
};

struct ScriptArgElemRui2
{
    union
    {
        int   m_nInt;
        u8    m_bBool;
        void* m_pPtr;
    };
    u32 m_pad08;
    u32 m_nType; // +0x0c
};

struct SoundVoiceStateRui2
{
    u8    m_pad00[0x10];
    float m_flPos[3]; // +0x10
    float m_flOrientation[6]; // +0x1c..+0x30
};

struct SoundVoiceEntryRui2
{
    u64 m_q00;
    u64 m_nHandle; // +0x08
    u8  m_pad10[0x0e];
    u8  m_nFlags;  // +0x1e
};

struct Vec3Rui2
{
    float x, y, z;
};

struct LoadingBannerRui2
{
    char m_szTitle[0x100];    // +0x000
    char m_szSubtitle[0x100]; // +0x100
    u8   m_pad200[0x200];
    int  m_nState;            // +0x400
    bool m_bVisible;          // +0x404
    bool m_bDirty;            // +0x405
};

struct TitanCockpitRui2
{
    u8    m_pad00[0x1490];
    float m_flAccum[5];      // +0x1490
    float m_flValuesA[5];    // +0x14a4
    bool  m_bSetA[5];        // +0x14b8
    u8    m_pad14bd[3];
    float m_flValuesB[5];    // +0x14c0
    bool  m_bSetB[5];        // +0x14d4
    u8    m_pad14d9[3];
    float m_flPairs[5][2];   // +0x14dc
};

struct CockpitLightsProxyRui2
{
    void** m_pVftable;      // +0x00
    s16    m_nBaseVar;      // +0x08
    s16    m_nLightVars[4]; // +0x0a
    u8     m_pad12[0x0e];
    void*  m_pMaterial;     // +0x20
};

struct HudRootSingletonRui2
{
    u8 m_pad00[0x50];
    u8 m_RootPanel[0x200]; // +0x50
};

struct HudScriptElemsV4Rui2
{
    u8              m_pad00[0x50];
    IVGuiPanelRui2* m_pPanelVft; // +0x50
    u8              m_pad58[0x2d0];
    u32             m_dw328;      // +0x328
    u8              m_b32c;       // +0x32c
};

struct HudRingItemRui2
{
    void* m_pKey;    // +0x00
    void* m_pData;   // +0x08
    u8    m_nType;   // +0x10
    u8    m_nSub;    // +0x11
    s8    m_nLen;    // +0x12
    u8    m_pad13[5];// sizeof == 0x18
};

struct HudRingBufRui2
{
    HudRingItemRui2 m_Items[0x100]; // +0x0000 .. +0x1800
    u8              m_Data[0x800];  // +0x1800 .. +0x2000
    int             m_nItemCount;   // +0x2000
    int             m_nDataUsed;    // +0x2004
};

struct SoundChanEntryRui2
{
    u8    m_pad00[0x44];
    float m_flVolA;
    float m_flVolB;
}; // sizeof = 0x4c

struct SoundChanBankRui2
{
    u8                 m_pad00[0x42eb4];
    SoundChanEntryRui2 m_Chans[64]; // +0x42eb4 (+0x44 = +0x42ef8)
};

struct StrPairEntryRui2
{
    u8 m_StrA[0x20]; // +0x00
    u8 m_StrB[0x28]; // +0x20 (sizeof = 0x48)
};

struct StrPairOwnerRui2
{
    u8               m_pad00[0x548];
    StrPairEntryRui2* m_pElems; // +0x548
};

struct SoundBankGroupRui2
{
    u8  m_Buf[0x50];
    u8  m_pad50[0x2ac];
    int m_nState2fc;
    u8  m_pad300[0x14];
    int m_nCount314;
    u64 m_q318;
};

struct PlacementHelperRui2
{
    u8   m_pad00[0x520];
    bool m_bBlocked; // +0x520
};

struct GlobalVarsRui2
{
    u8    m_pad00[0x10];
    float m_flCurTime; // +0x10
};

struct ColorPodRui2
{
    u8 r, g, b, a;
};

struct IVGuiPanelExRui2
{
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void Repaint28() = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0;
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual const char* GetNameC0() = 0; // +0xc0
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
    virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0;
    virtual bool IsColorPanel628() = 0; // +0x628
    virtual bool IsBarPanel630() = 0;   // +0x630
    virtual bool IsListPanel638() = 0;  // +0x638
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
    virtual void vf780() = 0; virtual void vf788() = 0;
    virtual void GetColor790(ColorPodRui2* outCol) = 0; // +0x790

    u8    m_pad08[0xd8];
    u32   m_nBgColorE0;   // +0xe0
    u8    m_padE4[0x1fc];
    float m_flBarCur2E0;  // +0x2e0
    float m_flBarRate2E4; // +0x2e4
    float m_flBarStart2E8;// +0x2e8
    float m_flBarEnd2EC;  // +0x2ec
};

struct IIPanelQueryRui2
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void GetPos18(void* vp, int& x, int& y) = 0;          // +0x18
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void GetSize60(void* vp, int& w, int& h) = 0;         // +0x60
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void GetAbsPos98(void* vp, int& x, int& y) = 0;       // +0x98
    virtual void GetClipRectA0(void* vp, int& x, int& y) = 0;     // +0xa0
};

struct IKeyBindInputRui2
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual bool IsKeyCapture98() = 0; // +0x98
};

struct KeyBindInputHolderRui2
{
    void** m_pVftable;
    u8     m_pad[0x38];
};

struct IKeyBindListRui2
{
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
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0;
    virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0; virtual void vf8b8() = 0;
    virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0; virtual void vf8d8() = 0;
    virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0; virtual void vf8f8() = 0;
    virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0;
    virtual bool IsEditing918() = 0; // +0x918
};

struct KeyBindPanelRui2
{
    u8               m_pad00[0x3f0];
    IKeyBindListRui2* m_pList3F0; // +0x3f0
};

struct HudElemFullRui2
{
    u8                  m_pad00[0x28];
    IVGuiPanelExRui2*   m_pPanel;        // +0x28
    void*               m_pScriptHandle; // +0x30
    HudScriptOwnerRui2* m_pOwner;        // +0x38
    u8                  m_pad40[0x128];
    void*               m_Callbacks[7][4]; // +0x168 (each event has 4 slots = 32B)
    u8                  m_pad248[0x20];
    u32*                m_pCmdHandler268; // +0x268
};

struct SqObjRui2
{
    u32 m_nType;
    u32 m_pad04;
    union
    {
        int   m_nInt;
        float m_flFloat;
        u64   m_qVal;
        void* m_pVal;
    };
};

struct SqVmSharedRui2
{
    u8    m_pad00[0x4050];
    u8    m_RefTable[0x3d8]; // +0x4050
    void* m_pErrMgr4428;     // +0x4428
    u8    m_pad4430[8];
    int   m_nErrFlag4438;    // +0x4438
};

struct SqVmCtxRui2
{
    u8              m_pad00[0x54];
    int             m_nStackBase54; // +0x54
    SqObjRui2*      m_pArgs58;      // +0x58
    SqVmSharedRui2* m_pShared60;    // +0x60
    u8              m_pad68[0x10];
    int             m_nTop78;       // +0x78
};

struct SqVmWrapRui2
{
    u8           m_pad00[8];
    SqVmCtxRui2* m_pVm; // +0x08
};

struct MilesVoice32Rui2
{
    u64 m_q00;
    u64 m_nHandle08;
    u8  m_pad10[0x0a];
    u16 m_wNext1a;
    u16 m_wPad1c;
    u8  m_nFlags1e;
    u8  m_nFlags1f;
}; // sizeof = 0x20

struct MilesBankRui2
{
    u8               m_pad00[0x2a380];
    MilesVoice32Rui2 m_Voices[1536];    // +0x2a380 (0xc000 bytes -> 0x36380)
    u8               m_pad36380[0x2c];
    u16              m_HashHeads[2048]; // +0x363ac
};

struct HudDamageElemRui2
{
    u32 m_dw00;
    u32 m_dw04;
    u8  m_Sub08[12];
}; // sizeof = 0x14

struct HudDamageVecRui2
{
    HudDamageElemRui2* m_pElems;
    u8                 m_pad08[0x10];
    int                m_nCount; // +0x18
};

struct CHudDamageIndRui2
{
    void**           m_pVftable;   // +0x00
    u8               m_pad08[0x2c8];
    u8               m_Vec2D0[0x18];
    int              m_nCount2E8;  // +0x2e8
    int              m_pad2Ec;
    HudDamageVecRui2 m_Vec2F0;     // +0x2f0
};

struct SoundVoiceClearRui2
{
    u8  m_pad00[0x224];
    u32 m_hEnt224; // +0x224
};

struct EntSlot32Rui2
{
    u8* m_pEnt;    // +0x00
    u32 m_nSerial; // +0x08
    u8  m_pad0c[0x14];
}; // sizeof = 0x20

struct CockpitMatRui2
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98();
    virtual u16  FindVar318(const char* pszName, int nType, int nFlags); // +0x318
};

struct VoiceChannelRui2
{
    u8  m_Bufs[4][0x3e80]; // +0x0000 .. +0xfa00
    u32 m_nSizes[4];       // +0xfa00 .. +0xfa10
    int m_nReadIdx;        // +0xfa10
    u8  m_padFa14[0x0c];   // +0xfa14 .. +0xfa20
}; // sizeof = 0xfa20

extern VoiceChannelRui2 g_VoiceChannelsRui2[];
extern __declspec(dllimport) int  __stdcall Miles_GetVoiceState2(void* pVoice);
extern __declspec(dllimport) void __stdcall Miles_SubmitVoiceBuf2(void* pVoice, void* pBuf, u32 nSize);
extern void Panel_SetPosRui(void* pPanel, int x, int y);

struct FourVecSlotRui2
{
    void** m_pVftable;    // +0x00
    u8     m_Mem08[0x18]; // +0x08
    int    m_nCount20;    // +0x20
    u32    m_pad24;       // sizeof = 0x28
};

struct FourVecContainerRui2
{
    FourVecSlotRui2 m_Slots[4];
};

struct ICmdLineRui2
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual int FindParm58(const char* psz); // +0x58
};

struct HudBasePanelRui2
{
    u8  m_pad00[0x13c];
    int m_nBaseX13c; // +0x13c
    int m_nBaseY140; // +0x140
    int m_nBaseW144; // +0x144
    int m_nBaseH148; // +0x148
};

struct HudElemBaseRui2
{
    u8                m_pad00[0x28];
    HudBasePanelRui2* m_pPanel; // +0x28
    void*             m_p30;
    HudScriptOwnerRui2* m_pOwner; // +0x38
};

extern u8 g_VoiceSlotBuf0_2[0x50];
extern u8 g_VoiceSlotBuf1_2[0x50];
extern u8 g_VoiceSlotBuf2_2[0x50];
extern u64 g_qVoiceSlot0_2; extern u32 g_dwVoiceSlot0a_2; extern u32 g_dwVoiceSlot0b_2;
extern u64 g_qVoiceSlot1_2; extern u32 g_dwVoiceSlot1a_2; extern u32 g_dwVoiceSlot1b_2;
extern u64 g_qVoiceSlot2_2; extern u32 g_dwVoiceSlot2a_2; extern u32 g_dwVoiceSlot2b_2;
extern u8  g_VoiceClearObj2[0x240];
extern u32 g_dwVoiceFinalFlag2;
extern void* g_FourVecVftRui2[];
extern u8 g_CmdLineObjRui2[];
extern bool g_bCmdLineInitRui2;
extern void Rui_Memset2(void* dst, int val, u64 n);
extern void Voice_ClearHandleRui2(void* pObj);
extern void FourVec_PurgeRui2(void* pMem);
extern void Hud_TransformPtRui2(int* px, int* py, int a3, int a4, int a5, int a6);
extern void HudElem_SetPosCallRui2(void* self, int x, int y);
extern void HudElem_SetSizeCallRui2(void* self, int w, int h);

struct WavHeaderRui2
{
    u32 m_nRiff00;        // +0x00
    u32 m_nFileSize04;    // +0x04
    u32 m_nWave08;        // +0x08
    u32 m_nFmt0c;         // +0x0c
    u32 m_nFmtSize10;     // +0x10
    u16 m_wAudioFmt14;    // +0x14
    u16 m_wChannels16;    // +0x16
    u32 m_nSampleRate18;  // +0x18
    u32 m_nByteRate1c;    // +0x1c
    u16 m_wBlockAlign20;  // +0x20
    u16 m_wBitsPerSamp22; // +0x22
    u32 m_nData24;        // +0x24
    u32 m_nDataSize28;    // +0x28
};

struct WavRateCvarRui2
{
    u8  m_pad00[0x6c];
    u32 m_nRate6c; // +0x6c
};

struct TitanCockpitVisRui2
{
    u8  m_pad00[0x440];
    u8  m_bDirty440; // +0x440
    u8  m_pad441[0x300];
    u8  m_bActive741; // +0x741
    u16 m_wSlot742;   // +0x742
    u8  m_pad744[0xc2c];
    u8  m_bFlag1370;  // +0x1370
};

struct PlacementHelperRui2B
{
    u8 m_pad00[0x520];
    u8 m_bVisible520; // +0x520
};

struct HudFlag108Rui2
{
    u8 m_pad00[0x108];
    u8 m_nFlags108; // +0x108
};

struct HudFlagRootRui2
{
    u8 m_pad00[0x50];
    HudFlag108Rui2 m_Inner50; // +0x50
};

struct IPassNavParentRui2
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45();
    virtual IPassNavParentRui2* GetParent170(); // +0x170 (slot 46)
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
    virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78();
    virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82();
    virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86();
    virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90();
    virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98();
    virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102();
    virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106();
    virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110();
    virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118();
    virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122();
    virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126();
    virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130();
    virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138();
    virtual void v139(); virtual void v140(); virtual void v141(); virtual void v142();
    virtual void v143(); virtual void v144(); virtual void v145(); virtual void v146();
    virtual void v147(); virtual void v148(); virtual void v149(); virtual void v150();
    virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154();
    virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158();
    virtual void v159(); virtual void v160(); virtual void v161(); virtual void v162();
    virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166();
    virtual void v167(); virtual void v168(); virtual void v169(); virtual void v170();
    virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174();
    virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178();
    virtual void v179(); virtual void v180(); virtual void v181(); virtual void v182();
    virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186();
    virtual void v187(); virtual void v188();
    virtual void OnNavEvent5E8(void* pArg); // +0x5e8 (slot 189)
};

struct CockpitDirtyEntry16Rui2
{
    u32 m_nFlags00;
    u32 m_pad04[3];
}; // sizeof = 0x10

struct HudLogEntryRui2
{
    u8 m_Data[0xb8];
};

extern u64 g_CockpitDirtyU64Rui2[];
extern WavRateCvarRui2*        g_pWavRateCvarRui2;
extern CockpitDirtyEntry16Rui2 g_CockpitDirtyTblRui2[];
extern int                     g_nHudLogHeadRui2;
extern int                     g_nHudLogTypesRui2[1024];
extern HudLogEntryRui2         g_HudLogEntriesRui2[1024];
extern HudFlagRootRui2*        g_pHudFlagRootRui2;
extern void*                   g_CopyableVecVftRui2[];
extern void Cockpit_NotifyDirtyRui2(void* self, u16 slot, bool bFlag);
extern void Cockpit_BaseV101Rui2(void* self);
extern u32* SqVm_CloneCallbackRui2(void* pVM, void* pArg);

extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

extern void*                  g_CNestedPanelVftable2[];
extern void*                  g_CockpitLightsBaseVft2[];
extern void*                  g_IScriptPanelVft2[];
extern void*                  g_Sub5D550Vft2[];
extern void*                  g_CockpitScreenRegenVft2[];
extern SymbolTableHolderRui2  g_SymbolTableRui2;
extern void*                  g_pMilesListenerObj2;
extern LoadingBannerRui2*     g_pLoadingBannerRui2;
extern HudRootSingletonRui2*  g_pHudRootSingletonRui2;
extern int                    g_nHudFlagCountRui2;
extern bool                   g_bHudFlagsRui2[64];
extern u8                     g_HudSystemObjRui2[64];
extern GlobalVarsRui2*        g_pGlobalsRui2;
extern double                 g_flPulseTwoPiRui2;
extern char                   g_szHudProgDesc2[0x400];
extern char                   g_szVideoOptDesc2[0x400];
extern void*                  g_pHudCacheA2;
extern void*                  g_pHudCacheB2;
extern int                    g_nHudUpdateDepth2;
extern bool                   g_bHudUpdating2;
extern u32                    g_nSoundChanCount2;
extern u32                    g_nSoundChanStampSrc2;
extern u32                    g_nSoundChanStampDst2;
extern SoundChanBankRui2      g_SoundChanBank2;
extern IIPanelQueryRui2*      g_pIPanelRui2;
extern KeyBindInputHolderRui2 g_KeyBindInputHolder2;
extern MilesBankRui2          g_MilesBankRui2;
extern void*                  g_pMilesDriverObj2;
extern u64                    g_hMusicVoiceRui2;
extern int                    g_nHudStatePhase2;
extern int                    g_nHudStateSeedSrc2;
extern int                    g_nHudStateSeedDst2;
extern int                    g_nHudStateMaskA2;
extern int                    g_nHudStateMaskB2;
extern int                    g_nHudStateHashOut2;
extern u64                    g_qHudStatePtr2;
extern void*                  g_HudDamageVft2[];
extern CHudDamageIndRui2*     g_pHudDamageSingleton2;
extern EntSlot32Rui2          g_EntSlotsRui2[];
extern void*                  g_pVoiceStopCbRui2;
extern void*                  g_pVoiceScriptVmRui2;

extern __declspec(dllimport) void __stdcall Miles_VoiceStop2(void* pDrv, u64 h);
extern __declspec(dllimport) void __stdcall Miles_VoiceFade2(void* pDrv, u64 h);
extern __declspec(dllimport) void __stdcall Miles_QueueEvent2(void* pDrv, const char* psz);

extern "C" __declspec(dllimport) void __stdcall MilesQueueUpdateEvent3DPosition(void* pObj, u64 h, float x, float y, float z);
extern "C" __declspec(dllimport) void __stdcall MilesQueueUpdateEvent3DOrientation(void* pObj, u64 h, float a, float b, float c, float d, float e, float f);

extern void*                 VGui_GetMsgMapMgrRui();
extern VGuiMsgMapEntryRui*   VGui_FindOrCreateMsgMapRui(void* pMgr, const char* pszName);
extern void*                 VGui_GetDataMapMgrRui();
extern VGuiDataMapEntryRui*  VGui_FindOrCreateDataMapRui(void* pMgr, const char* pszName);
extern void*                 VGui_GetKeyBindMgrRui();
extern VGuiKeyBindingMapRui* VGui_FindOrCreateKeyBindMapRui(void* pMgr, const char* pszName);
extern void                  VGui_CtorBaseEditablePanel(void* self);
extern void                  VGui_RegisterPanel280(void* pMgr, void* self);
extern void                  VGui_GetBaseMapCb();
extern void                  Hud_QueryBoundsRui(HudScriptOwnerRui2* self, void* pArg, int* pOutA, int* pOutB, bool* pOutFlag);
extern void                  Script_CreateArrayRui(void* pVM, ScriptValOutRui2* pOut, bool bFlag);
extern void                  Script_PushPairIntRui(void* pVM, ScriptValOutRui2* pOut, int a, int b);
extern void                  Script_PushArrayElemRui(void* pVM, u64 arrVal, ScriptArgElemRui2* pElem);
extern HudAnimCtrlRui2*      Hud_GetAnimCtrlRui();
extern void                  HudAnim_CancelRui(HudAnimCtrlRui2* pAnim, void* pPanel, u16 sym, u16 tag);
extern void                  HudAnim_RunFloatRui(HudAnimCtrlRui2* pAnim, void* pPanel, const char* pszProp, float flVal, float flDelay, float flDur, int nInterp, float flExtra);
extern void                  Hud_ScriptErrRui(const char* pszFmt, ...);
extern void                  Rui_OpDelete(void* pMem, u64 nSize);
extern void                  V_strncpyRui(char* pDst, const char* pSrc, int nMax);
extern void                  HudLabel_BindCbRui(void* pPanel, void* pLabel, void* pElem);
extern void                  HudLabel_OnTextChangedCb();
extern void                  Panel_SetWideRui(void* pPanel, int w);
extern void                  Panel_SetTallRui(void* pPanel, int h);
extern void*                 HudSystem_FindElemRui(void* pSys, const char* pszName);
extern void                  HudElem_DispatchA(void* pElem, void* pArg);
extern void                  HudElem_DispatchB(void* pElem, void* pArg);
extern void                  HudElem_DispatchC(void* pElem, void* pArg);
extern void                  HudElem_SetScale2(void* self, float sx, float sy);
extern void                  HudElem_RegisterAnimRui(void* pOwner, void* self);
extern float                 floorf_rui2(float x);
extern float                 sqrtf_rui2(float x);
extern void*                 Rui_Memcpy2(void* dst, const void* src, u64 n);
extern int                   StrPairVec_AddSlotRui(void* pVec);
extern void                  UtlStr_AssignRui(void* pStr, const char* psz, u64 nLen);
extern int                   V_snprintfRui2(char* pDst, int nMax, const char* pszFmt, ...);
extern void                  PlayerList_BaseOnEventRui(void* self, void* pArg);
extern bool                  HudCache_IsReadyRui(void* pCache);
extern void                  HudCache_InitRui(void* pCache);
extern void                  HudPanel_UpdateFlagsRui(void* self);
extern void                  Hud_UpdateInnerRui();
extern void                  HudElem_SetTextVarRui(void* self, void* pArg, const char* k1, const char* k2, int a5, float a6);
extern void                  HudElem_AnimatePosRui(void* self, int x, int y, float dur, int interp);
extern void                  HudAnim_RunColorRui(HudAnimCtrlRui2* pAnim, void* pPanel, const char* pszProp, ColorPodRui2 col, float flDelay, float flDur, int nInterp, float flExtra);
extern void                  KeyBind_RunActionRui(void* self, const char* pszCmd);
extern void                  KeyBind_BaseOnKeyRui(void* self, int nKey);
extern void                  SqRefTable_ReleaseRui(void* pTbl, void* pObj);
extern void                  HudEvent_PreFireRui();
extern void                  Script_InvokeCbRui2(void* pVM, void* pCb, ScriptArgElemRui2* pArgs, int nArgs, void* pRet, void* pCtx);
extern void                  SqVm_ThrowErrorRui2(void* pErrMgr, SqVmCtxRui2* pVm);
extern void                  SqVm_PushBoolRui2(SqVmCtxRui2* pVm, u32 bVal);
extern bool                  HudSq_ParseSoundHandleRui(const char* pszFn, SqVmCtxRui2* pVm, u64* pOutHandle);
extern void                  HudDamage_SubDtorRui(void* pSub);
extern void                  HudDamage_PurgeVecRui(void* pVec);
extern void                  Panel_BaseDtorRui2(void* self);
extern void*                 Ent_GetScriptHandleRui2(void* pEnt);

#define INIT_RUI_VGUI_MAPS(cls, base) \
    do { \
        static bool s_msgInit_##cls = false; \
        if (!s_msgInit_##cls) { \
            s_msgInit_##cls = true; \
            VGuiMsgMapEntryRui* pMap = VGui_FindOrCreateMsgMapRui(VGui_GetMsgMapMgrRui(), #cls); \
            pMap->m_pGetBaseFn = (void*)&VGui_GetBaseMapCb; \
            pMap->m_pBaseMap = VGui_FindOrCreateMsgMapRui(VGui_GetMsgMapMgrRui(), #base); \
        } \
        static bool s_dataInit_##cls = false; \
        if (!s_dataInit_##cls) { \
            s_dataInit_##cls = true; \
            VGuiDataMapEntryRui* pMap = VGui_FindOrCreateDataMapRui(VGui_GetDataMapMgrRui(), #cls); \
            pMap->m_pGetBaseFn = (void*)&VGui_GetBaseMapCb; \
            pMap->m_pBaseMap = VGui_FindOrCreateDataMapRui(VGui_GetDataMapMgrRui(), #base); \
        } \
        static bool s_kbInit_##cls = false; \
        if (!s_kbInit_##cls) { \
            s_kbInit_##cls = true; \
            VGuiKeyBindingMapRui* pMap = VGui_FindOrCreateKeyBindMapRui(VGui_GetKeyBindMgrRui(), #cls); \
            pMap->m_pGetBaseFn = (void*)&VGui_GetBaseMapCb; \
            pMap->m_pBaseMap = VGui_FindOrCreateKeyBindMapRui(VGui_GetKeyBindMgrRui(), #base); \
        } \
    } while (0)

extern "C" {

// ---------------------------------------------------------------------------
// VGUI GetDataMap Thunks (9 x 28B = 252B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Verified Panel Constructor & Core HUD / RUI / Sound Helpers
// ---------------------------------------------------------------------------

// @decomp va=0x1409795d0 symbol=CNestedPanel_Ctor status=cleaned name=CNestedPanel_Ctor subsys=hud_and_rui
CNestedPanelRui2* CNestedPanel_Ctor(CNestedPanelRui2* self)
{
    VGui_CtorBaseEditablePanel(self);
    self->m_pVftable = g_CNestedPanelVftable2;
    INIT_RUI_VGUI_MAPS(CNestedPanel, EditablePanel);
    self->m_nSymbol = ((ISymbolTableRui2*)&g_SymbolTableRui2)->AddString("TextboxConsoleKeyboard", true);
    memset(self->m_szPath, 0, sizeof(self->m_szPath));
    VGui_RegisterPanel280(self->m_pManager, self);
    return self;
}

// @decomp va=0x140954310 symbol=Sound_UpdateVoicePosVel status=cleaned name=Sound_UpdateVoicePosVel subsys=hud_and_rui
void Sound_UpdateVoicePosVel(const SoundVoiceStateRui2* pState, const SoundVoiceEntryRui2* pEntry, u32 nMask)
{
    u64 h = pEntry->m_nHandle;
    if (nMask & 1)
        MilesQueueUpdateEvent3DPosition(g_pMilesListenerObj2, h, pState->m_flPos[0], pState->m_flPos[1], pState->m_flPos[2]);
    if ((nMask & 2) && (pEntry->m_nFlags & 1))
        MilesQueueUpdateEvent3DOrientation(g_pMilesListenerObj2, h, pState->m_flOrientation[0], pState->m_flOrientation[1], pState->m_flOrientation[2], pState->m_flOrientation[3], pState->m_flOrientation[4], pState->m_flOrientation[5]);
}

// @decomp va=0x14097ade0 symbol=Hud_BuildBoundsTable status=cleaned name=Hud_BuildBoundsTable subsys=hud_and_rui
ScriptValOutRui2* Hud_BuildBoundsTable(HudScriptOwnerRui2* self, ScriptValOutRui2* pOut, void* pArg)
{
    int a = 0;
    int b = 0;
    u8 flag = 0;
    Hud_QueryBoundsRui(self, pArg, &a, &b, (bool*)&flag);
    pOut->m_dw0c = 0;
    pOut->m_q00 = 0;
    Script_CreateArrayRui(self->m_pVM, pOut, true);
    Script_PushPairIntRui(self->m_pVM, pOut, a, b);
    ScriptArgElemRui2 elem;
    elem.m_bBool = flag;
    elem.m_nType = 0x60000;
    Script_PushArrayElemRui(self->m_pVM, pOut->m_q00, &elem);
    return pOut;
}

// @decomp va=0x14097a4f0 symbol=Script_PushRgbaArray status=cleaned name=Script_PushRgbaArray subsys=hud_and_rui
void Script_PushRgbaArray(void* pVM, ScriptValOutRui2* pOut, const u8* pRgba)
{
    ScriptArgElemRui2 e0, e1, e2, e3;
    e0.m_nInt = pRgba[0];
    e1.m_nInt = pRgba[1];
    e2.m_nInt = pRgba[2];
    e3.m_nInt = pRgba[3];
    e0.m_nType = 0x50000;
    e1.m_nType = 0x50000;
    e2.m_nType = 0x50000;
    e3.m_nType = 0x50000;
    Script_PushArrayElemRui(pVM, pOut->m_q00, &e0);
    Script_PushArrayElemRui(pVM, pOut->m_q00, &e1);
    Script_PushArrayElemRui(pVM, pOut->m_q00, &e2);
    Script_PushArrayElemRui(pVM, pOut->m_q00, &e3);
}

// @decomp va=0x1409694b0 symbol=CCockpitLightsMaterialProxy_ScalarDeletingDtor status=cleaned name=CCockpitLightsMaterialProxy::vfunc_5 subsys=hud_and_rui
CockpitLightsProxyRui2* CCockpitLightsMaterialProxy_ScalarDeletingDtor(CockpitLightsProxyRui2* self, u32 nFlags)
{
    self->m_nBaseVar = -1;
    self->m_nLightVars[0] = -1;
    self->m_nLightVars[1] = -1;
    self->m_nLightVars[2] = -1;
    self->m_nLightVars[3] = -1;
    self->m_pVftable = g_CockpitLightsBaseVft2;
    self->m_pMaterial = nullptr;
    if (nFlags & 1)
        Rui_OpDelete(self, sizeof(CockpitLightsProxyRui2));
    return self;
}

// ---------------------------------------------------------------------------
// New Clean HUD / RUI / Sound Functions
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// HUD Element Positioning, Material Proxy & Voice Ring Buffer
// ---------------------------------------------------------------------------

// @decomp va=0x14099f9c0 symbol=KeyboardBindingsPanel_OnKeyCodeTyped status=cleaned name=KeyboardBindingsPanel::vfunc_129 subsys=hud_and_rui
void KeyboardBindingsPanel_OnKeyCodeTyped(KeyBindPanelRui2* self, int nKey)
{
    if (((IKeyBindInputRui2*)&g_KeyBindInputHolder2)->IsKeyCapture98())
        return;
    if (self->m_pList3F0->IsEditing918())
        return;
    if (nKey == 0x40)
    {
        KeyBind_RunActionRui(self, "ChangeKey");
        return;
    }
    if (nKey == 0x6d)
    {
        KeyBind_RunActionRui(self, "ClearKey");
        return;
    }
    KeyBind_BaseOnKeyRui(self, nKey);
}

// @decomp va=0x1409be8e0 symbol=HudSq_GetGlobalFlag status=cleaned name=HudSq_GetGlobalFlag subsys=hud_and_rui
int HudSq_GetGlobalFlag(SqVmCtxRui2* v)
{
    SqObjRui2* a = &v->m_pArgs58[1];
    int idx = (a->m_nType == 0x5000002u) ? a->m_nInt : (int)a->m_flFloat;
    bool val;
    if (idx >= 0 && idx < g_nHudFlagCountRui2)
    {
        val = g_bHudFlagsRui2[idx];
    }
    else
    {
        Hud_ScriptErrRui("Invalid visGroupID %d", idx);
        val = false;
    }
    SqVm_PushBoolRui2(v, val);
    if (v->m_pShared60->m_nErrFlag4438 == 0)
        return 1;
    SqVm_ThrowErrorRui2(v->m_pShared60->m_pErrMgr4428, v);
    return -1;
}

// @decomp va=0x1409be860 symbol=HudSq_SetGlobalFlag status=cleaned name=HudSq_SetGlobalFlag subsys=hud_and_rui
int HudSq_SetGlobalFlag(SqVmCtxRui2* v)
{
    SqObjRui2* args = v->m_pArgs58;
    int rawVal = args[2].m_nInt;
    int idx = (args[1].m_nType == 0x5000002u) ? args[1].m_nInt : (int)args[1].m_flFloat;
    if (idx >= 0 && idx < g_nHudFlagCountRui2)
    {
        g_bHudFlagsRui2[idx] = (rawVal != 0);
    }
    else
    {
        Hud_ScriptErrRui("Invalid visGroupID %d", idx);
    }
    if (v->m_pShared60->m_nErrFlag4438 == 0)
        return 0;
    SqVm_ThrowErrorRui2(v->m_pShared60->m_pErrMgr4428, v);
    return -1;
}

} // extern "C"
