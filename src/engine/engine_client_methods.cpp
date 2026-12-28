// Source Engine: CEngineClient, CClientState, CEngine, and CEngineVGui methods

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <cstring>
#include <cstdlib>

// ============================================================================
// Engine Interfaces & Data Layouts
// ============================================================================

struct IClientStateSlotHost
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual int  GetActiveSlot() = 0;      // +0x28
    virtual void Slot06() = 0;
    virtual bool IsSlotActive(int i) = 0;  // +0x38
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual int  GetSlotCount() = 0;       // +0x50
};

struct CBaseClientStateArray
{
    void** m_vtable;
    u8   pad_0008[0x169];
    u8   m_bFlag171;
    u8   m_bFlag172;
    u8   pad_0173;
    int  m_nField174;
    int  m_nField178;
    int  m_nField17C;
    u8   pad_0180[0x18BAC];
    int  m_nField18D2C;   // +0x18D2C
    float m_flField18D30; // +0x18D30
    float m_flField18D34; // +0x18D34
    float m_flField18D38; // +0x18D38
    int  m_nField18D3C;   // +0x18D3C
    int  m_nField18D40;   // +0x18D40
    int  m_nField18D44;   // +0x18D44
    u8   pad_18D48[0x1BCDC];

    FORCEINLINE IClientStateSlotHost* AsIface()
    {
        return reinterpret_cast<IClientStateSlotHost*>(this);
    }
};
static_assert(sizeof(CBaseClientStateArray) == 0x34A28, "CBaseClientStateArray size mismatch");

struct ConVarRefData
{
    u8          pad_00[0x58];
    const char* m_pszString; // +0x58
    u8          pad_60[0x08];
    float       m_flValue;   // +0x68
    int         m_nIntValue; // +0x6C
};

struct ConVarSetter
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0A() = 0; virtual void Slot0B() = 0;
    virtual void Slot0C() = 0; virtual void Slot0D() = 0;
    virtual void SetString(const char* val) = 0; // +0x70
    virtual void Slot0F() = 0;
    virtual void SetInt(int val) = 0;            // +0x80
};

struct CommunityInfo
{
    int   m_nId;           // +0x000
    u8    pad_004;
    char  m_szName[0x153]; // +0x005
    u8    m_bFlag158;      // +0x158
    u8    pad_159[0x26B];
    float m_flField3C4;    // +0x3C4
    float m_flField3C8;    // +0x3C8
    u8    pad_3CC[2];
    u8    m_bFlag3CE;      // +0x3CE
    u8    pad_3CF[9];
    int   m_nField3D8;     // +0x3D8
    u8    pad_3DC[0xC0];
    char  m_szTag[0x1C];   // +0x49C
};
static_assert(sizeof(CommunityInfo) == 0x4B8, "CommunityInfo stride mismatch");

struct EngineSlotEntry58 { u8 pad[0x58]; };

struct EngineSlotEntry78
{
    u8 m_bActive;
    u8 pad[0x77];
};

struct EngineHostObj
{
    u8    pad_00[0x140];
    void* m_pSubObj; // +0x140
};

struct EngineKeyValEntry10
{
    int m_nKey;
    int m_nPad4;
    int m_nPad8;
    int m_nVal;
};

struct EngineNetStatusObj
{
    u8  pad_00[0x1A4];
    int m_nField1A4; // +0x1A4
    int m_nField1A8; // +0x1A8
    u8  m_bField1AC; // +0x1AC
};

struct EngineEventItem
{
    u8  m_bActive; // +0x00
    u8  m_bDone;   // +0x01
    u8  pad_02[2];
    int m_nId;     // +0x04
};

struct EngineItemRef
{
    u8  pad_00[3];
    u8  m_bLow;  // +0x03
    u8  pad_04[0x26];
    u16 m_wHigh; // +0x2A
};

struct EngineDescriptorInfo
{
    u8  pad_00[8];
    int m_nField08; // +0x08
};

struct EngineDescriptorSlot
{
    EngineDescriptorInfo* m_pInfo;   // +0x00
    ptrdiff_t             m_nOffset; // +0x08
    u8                    pad_10[0x10];
};
static_assert(sizeof(EngineDescriptorSlot) == 0x20, "EngineDescriptorSlot stride mismatch");

struct EngineMapEntry
{
    u8     pad_00[0x10];
    void** m_pItems; // +0x10
    union
    {
        u64 m_qword18;
        int m_nCount18;
    };
};

struct EngineUidRecord60
{
    u64 m_nUid;
    u8  pad[0x58];
};

struct EnginePendingState
{
    u8  m_bActive;  // +0x00
    u8  m_bPending; // +0x01
    u8  pad_02[2];
    int m_nValue;   // +0x04
};

struct EngineQueryBuffer
{
    u8  pad_00[0x91];
    u8  m_bFlag91; // +0x91
    u8  m_bFlag92; // +0x92
    u8  pad_93[0x0D];
    u64 m_nUidA0;  // +0xA0 -> rsp+0x20+0xA0 = rsp+0xC0
    u8  pad_A8[0x38];
};

struct CEngineVGuiIface
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0A() = 0;
    virtual void Slot0B(int a, int b) = 0; // +0x58
    virtual void Slot0C() = 0; virtual void Slot0D() = 0; virtual void Slot0E() = 0; virtual void Slot0F() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot1A() = 0; virtual void Slot1B() = 0;
    virtual void Slot1C() = 0; virtual void Slot1D() = 0; virtual void Slot1E() = 0; virtual void Slot1F() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0;
    virtual void Slot23() = 0; // +0x118
    virtual void Slot24() = 0; // +0x120
    virtual bool Slot25() = 0; // +0x128
    virtual void Slot26() = 0; virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0;
    virtual void Slot2A() = 0; virtual void Slot2B() = 0; virtual void Slot2C() = 0; virtual void Slot2D() = 0;
    virtual void Slot2E() = 0; virtual void Slot2F() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void* Slot34() = 0; // +0x1A0
};

struct IEngineMgr
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void* LookupByPackedId(u32 packedId) = 0; // +0x20
};

struct ICommandLineEngine
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual const char* ParmValue(const char* pParam, const char* pDefault) = 0; // +0x20
};

struct IMaterialSystemExt
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0A() = 0; virtual void Slot0B() = 0;
    virtual void Slot0C() = 0; virtual void Slot0D() = 0; virtual void Slot0E() = 0; virtual void Slot0F() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot1A() = 0; virtual void Slot1B() = 0;
    virtual void Slot1C() = 0; virtual void Slot1D() = 0; virtual void Slot1E() = 0;
    virtual void VFunc1F() = 0; // +0xF8
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot2A() = 0; virtual void Slot2B() = 0;
    virtual void Slot2C() = 0; virtual void Slot2D() = 0; virtual void Slot2E() = 0; virtual void Slot2F() = 0;
    virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0;
    virtual void Slot38() = 0; virtual void Slot39() = 0; virtual void Slot3A() = 0;
    virtual const float* GetDisplayConfig() = 0; // +0x1D8
};

struct IInputSystemKeyName
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0A() = 0; virtual void Slot0B() = 0;
    virtual void Slot0C() = 0; virtual void Slot0D() = 0; virtual void Slot0E() = 0; virtual void Slot0F() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual const char* ButtonCodeToString(int code) = 0; // +0xC8
};

struct IVGuiPanelExt
{
    virtual void* GetVPanel() = 0; // +0x00
    virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0; virtual void Slot04() = 0;
    virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0; virtual void Slot08() = 0;
    virtual void Slot09() = 0; virtual void Slot0A() = 0; virtual void Slot0B() = 0; virtual void Slot0C() = 0;
    virtual void Slot0D() = 0; virtual void Slot0E() = 0; virtual void Slot0F() = 0; virtual void Slot10() = 0;
    virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0;
    virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0;
    virtual void Slot19() = 0; virtual void Slot1A() = 0; virtual void Slot1B() = 0; virtual void Slot1C() = 0;
    virtual void Slot1D() = 0; virtual void Slot1E() = 0; virtual void Slot1F() = 0; virtual void Slot20() = 0;
    virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void SetVisible(bool bVisible) = 0; // +0x130
    virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot2A() = 0;
    virtual void Slot2B() = 0; virtual void Slot2C() = 0; virtual void Slot2D() = 0; virtual void Slot2E() = 0;
    virtual void Slot2F() = 0;
    virtual void SetParent(void* parent) = 0;   // +0x180
    virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0;
    virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0;
    virtual void Slot39() = 0; virtual void Slot3A() = 0; virtual void Slot3B() = 0; virtual void Slot3C() = 0;
    virtual void Slot3D() = 0; virtual void Slot3E() = 0; virtual void Slot3F() = 0; virtual void Slot40() = 0;
    virtual void MoveToFront() = 0;             // +0x208
    virtual void Slot42() = 0; virtual void Slot43() = 0; virtual void Slot44() = 0; virtual void Slot45() = 0;
    virtual void Slot46() = 0; virtual void Slot47() = 0; virtual void Slot48() = 0; virtual void Slot49() = 0;
    virtual void Slot4A() = 0; virtual void Slot4B() = 0; virtual void Slot4C() = 0;
    virtual void SetMouseInput(bool b) = 0;     // +0x268
    virtual void Slot4E() = 0; virtual void Slot4F() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot5A() = 0; virtual void Slot5B() = 0; virtual void Slot5C() = 0; virtual void Slot5D() = 0;
    virtual void Slot5E() = 0; virtual void Slot5F() = 0; virtual void Slot60() = 0; virtual void Slot61() = 0;
    virtual void Slot62() = 0; virtual void Slot63() = 0; virtual void Slot64() = 0; virtual void Slot65() = 0;
    virtual void Slot66() = 0; virtual void Slot67() = 0; virtual void Slot68() = 0; virtual void Slot69() = 0;
    virtual void Slot6A() = 0; virtual void Slot6B() = 0; virtual void Slot6C() = 0; virtual void Slot6D() = 0;
    virtual void Slot6E() = 0; virtual void Slot6F() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot7A() = 0; virtual void Slot7B() = 0; virtual void Slot7C() = 0; virtual void Slot7D() = 0;
    virtual void Slot7E() = 0; virtual void Slot7F() = 0; virtual void Slot80() = 0; virtual void Slot81() = 0;
    virtual void Slot82() = 0; virtual void Slot83() = 0; virtual void Slot84() = 0; virtual void Slot85() = 0;
    virtual void Slot86() = 0; virtual void Slot87() = 0; virtual void Slot88() = 0; virtual void Slot89() = 0;
    virtual void Slot8A() = 0; virtual void Slot8B() = 0; virtual void Slot8C() = 0; virtual void Slot8D() = 0;
    virtual void SetKeyBoardInputEnabled(bool b) = 0; // +0x470
    virtual void SetMouseInputEnabled(bool b) = 0;    // +0x478
};

struct CEngineVGuiObj
{
    u8             pad_00[0x48];
    IVGuiPanelExt* m_pPanel48; // +0x48
    IVGuiPanelExt* m_pPanel50; // +0x50
    u8             pad_58[0x08];
    IVGuiPanelExt* m_pPanel60; // +0x60
    IVGuiPanelExt* m_pPanel68; // +0x68
    IVGuiPanelExt* m_pPanel70; // +0x70
    IVGuiPanelExt* m_pPanel78; // +0x78
    u8             pad_80[0x68];
    u8             m_nFlagsE8; // +0xE8
};

struct IClientDLLClose
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0A() = 0; virtual void Slot0B() = 0;
    virtual void Slot0C() = 0; virtual void Slot0D() = 0; virtual void Slot0E() = 0; virtual void Slot0F() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot1A() = 0; virtual void Slot1B() = 0;
    virtual void Slot1C() = 0; virtual void Slot1D() = 0; virtual void Slot1E() = 0; virtual void Slot1F() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot2A() = 0; virtual void Slot2B() = 0;
    virtual void Slot2C() = 0; virtual void Slot2D() = 0; virtual void Slot2E() = 0; virtual void Slot2F() = 0;
    virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0;
    virtual void Slot38() = 0; virtual void Slot39() = 0; virtual void Slot3A() = 0; virtual void Slot3B() = 0;
    virtual void Slot3C() = 0; virtual void Slot3D() = 0; virtual void Slot3E() = 0; virtual void Slot3F() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void OnGameUIActivated() = 0; // +0x248
};

struct IGameUIVGui
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void OnActivateGameUI() = 0; // +0x40
    virtual void Slot09() = 0; virtual void Slot0A() = 0; virtual void Slot0B() = 0; virtual void Slot0C() = 0;
    virtual void Slot0D() = 0; virtual void Slot0E() = 0; virtual void Slot0F() = 0; virtual void Slot10() = 0;
    virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0;
    virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0;
    virtual void Slot19() = 0; virtual void Slot1A() = 0;
    virtual bool IsProgressVisible(bool b) = 0; // +0xD8
};

struct ILocalizeExt
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0A() = 0; virtual void Slot0B() = 0;
    virtual void Slot0C() = 0; virtual void Slot0D() = 0;
    virtual void ConvertAnsiToUnicode(const char* pAnsi, wchar_t* pUnicode, int bufSize) = 0; // +0x70
};

struct IEngineClientSelf
{
    void** m_vtable;
    FORCEINLINE const char* GetLevelName()
    {
        typedef const char* (*Fn)(void*);
        return ((Fn)m_vtable[0x690 / 8])(this);
    }
    FORCEINLINE bool IsDrawingLoadingImage()
    {
        typedef bool (*Fn)(void*);
        return ((Fn)m_vtable[0x818 / 8])(this);
    }
};

struct CEngineObj
{
    void** m_vtable;
    int    m_nState;
    int    m_nNextState;
    u8     pad[0x30];
};

struct CClientStateExt
{
    u8 pad_00[0x31C];
    u8 m_bFlag31C; // +0x31C
};

struct ClientMsgFile
{
    u8   pad_00[0x20];
    u8   m_bFlag20;  // +0x20
    u8   pad_21[7];
    char m_szName[1];// +0x28
};

struct ServerSessionState
{
    int m_nActive;
    u8  pad[0x174];
};

struct CEngineVGuiConcrete
{
    void** m_vtable;
    FORCEINLINE CEngineVGuiIface* AsIface() { return reinterpret_cast<CEngineVGuiIface*>(this); }
};

struct IEngineMgrConcrete
{
    void** m_vtable;
    FORCEINLINE IEngineMgr* AsIface() { return reinterpret_cast<IEngineMgr*>(this); }
};

struct ICommandLineConcrete
{
    void** m_vtable;
    FORCEINLINE ICommandLineEngine* AsIface() { return reinterpret_cast<ICommandLineEngine*>(this); }
};

struct CritSecObj
{
    u8 opaque[40];
};

struct EntityRecord578
{
    u8  pad[0x574];
    u32 m_nHandle;
};

struct EntityHandleSlot10
{
    void* m_pA;
    int*  m_pState; // +0x08
};

struct CCommandLocal
{
    int   m_nArgc;       // +0x00
    int   m_nArgv0Size;  // +0x04
    u64   m_qword08;     // +0x08
    u8    m_bFlag10;     // +0x10
    u8    pad[0x5FF];
};

// ============================================================================
// External Globals & Engine Functions
// ============================================================================

extern "C" {

extern u64                   g_nStrValidCount;
extern const char*           g_pszStrValue;
extern CBaseClientStateArray g_ClientStates[];
extern int                   g_nStateA;
extern int                   g_nStateB;
extern u8                    g_bClientFlagA;
extern int                   g_nClientSignonState;
extern u8                    g_bOverlayFlagA;
extern u8                    g_bOverlayFlagB;
extern double                g_flLastEventTime;
extern CommunityInfo*        g_pCurrentCommunity;
extern float                 g_flHostTimescale;
extern CEngineVGuiConcrete   g_EngineVGui;
extern EngineSlotEntry58     g_SlotEntries58[16];
extern u8                    g_bFeatureReady;
extern ConVarRefData*        g_pFeatureConVar;
extern ServerSessionState    g_SessionB;
extern int                   g_nSessionBEnabled;
extern EnginePendingState    g_PendingState;
extern EngineSlotEntry78     g_Slots78[3];
extern int                   g_nGlobalModeFlag;
extern void*                 g_pEngineVGuiDefaultPanel;
extern void*                 g_CEngineVTable[];
extern EngineItemRef*        g_pActiveItemRef;
extern IEngineMgrConcrete    g_EngineMgr;
extern int                   g_nCommunityCount;
extern CommunityInfo         g_Communities[];
extern EngineHostObj*        g_pEngineHostObj;
extern IMaterialSystemExt*   g_pMaterialSystemExt;
extern EngineDescriptorSlot  g_DescriptorTable[];
extern u64                   g_EventListACount;
extern EngineEventItem*      g_EventListA[];
extern u64                   g_EventListBCount;
extern EngineEventItem*      g_EventListB[];
extern u8                    g_bFlag246A;
extern u8                    g_bFlag246B;
extern ConVarRefData*        g_pNetConVar;
extern u8                    g_bSessionBFlag1;
extern u8                    g_bSessionBFlag2;
extern bool                  g_bSessionBResult;
extern int                   g_nKeyValCount;
extern EngineKeyValEntry10*  g_pKeyValEntries;
extern EngineNetStatusObj*   g_pEngineNetStatus;
extern u8                    g_bOriginInitDone;
extern u8                    g_bCmdLineInitialized;
extern ICommandLineConcrete  g_CommandLine;
extern bool                  g_bOriginEnabled;
extern bool                  g_bOriginEnabledAlt;
extern bool                  g_bOriginFlag97;
extern u8                    g_bOriginFlag99;
extern u8                    g_bOriginFlag9A;
extern int                   g_nOriginDisabled;
extern int                   g_nOriginAltVal;
extern u8                    g_bOriginReady;
extern void*                 g_pOriginClient;
extern u8                    g_bOriginOnline;
extern int                   g_nOriginMode;
extern u8                    g_bOriginFriendReady;
extern u8                    g_bOriginOverlayReady;
extern u64                   g_UidRecordCount;
extern EngineUidRecord60*    g_pUidRecords;
extern int                   g_nExtraUidCount;
extern u64                   g_ExtraUids[];
extern u64                   g_nAltUidCount;
extern u64                   g_AltUids[];
extern u8                    g_GlobalMapStorage[];
extern void*                 g_pKeyValuesRoot;
extern IInputSystemKeyName*  g_pInputSystemKeyName;
extern ConVarSetter*         g_pCommunityConVar;
extern ConVarSetter*         g_pPartyConVarA;
extern ConVarSetter*         g_pPartyConVarB;
extern int                   g_nCommunityDirty;
extern int                   g_nCommunitySelectedId;
extern IClientDLLClose*      g_pClientDLLClose;
extern u8                    g_bGameUIFlagA;
extern u8                    g_bGameUIFlagB;
extern u8                    g_bGameUIResetByte;
extern ConVarRefData*        g_pAspectConVar;
extern int                   g_nStatFieldA;
extern int                   g_nStatFieldB;
extern int                   g_nStatFieldC;
extern u32                   g_hTrackedEntity;
extern u32                   g_EntityHandles578[];
extern EntityHandleSlot10    g_EntitySlots10[];
extern const char**          g_ppOriginProducts;
extern ConVarRefData*        g_pOriginLogConVarA;
extern ConVarRefData*        g_pOriginLogConVarB;
extern int                   g_nSessionBExtraFlag;
extern u8                    g_PartySearchStruct[0x1C4];
extern float                 g_DefaultViewPos[3];
extern CritSecObj            g_CbufCritSec;
extern u8                    g_CbufStorage[];
extern int                   g_nClientStateMode;
extern ILocalizeExt*         g_pLocalizeExt;
extern IGameUIVGui*          g_pGameUIVGui;
extern ConVarRefData*        g_pVGuiSkipConVar;
extern float                 g_flLastVGuiDrawTime;
extern u8                    g_bCmdCharTableInit;
extern u8                    g_CmdBreakChars[0x100];
extern IEngineClientSelf     g_EngineClientSelf;

extern void            EngineSizedDelete(void* ptr, size_t size);
extern bool            Key_CodeForBinding(const char* pBinding, void* a2, void* a3, int a4, int a5, int a6);
extern void            EngineSubCleanup(void* pSub);
extern bool            Engine_QuerySlotInfo(int idx, EngineQueryBuffer* out);
extern EngineMapEntry* Engine_MapFind(const char* key, void* map);
extern u8              Engine_MapGetValue(void* map, EngineMapEntry* entry, void* key2, void* out);
extern EngineItemRef*  Engine_GetItemRefA(EngineItemRef* cur);
extern EngineItemRef*  Engine_GetItemRefA2(void* kv, bool bFlag);
extern EngineItemRef*  Engine_GetItemRefB(EngineItemRef* cur);
extern EngineItemRef*  Engine_GetItemRefB2(void* kv, bool bA, bool bB);
extern void            OriginShowFriendsProfileUISync(void* pClient, void* pUser);
extern bool            Origin_IsReady();
extern void            Origin_InitStep1();
extern void            EbisuSDK_Tier0_Init();
extern void*           KeyValues_FindKey(void* kv, const char* name, bool bCreate);
extern int             OriginShowCheckoutUI(void* pClient, const char** ppProducts, int count, int flags, void* pCb);
extern void            Origin_LogError(const char* fmt, const char* fnName, int errCode);
extern void            Party_CancelSearch();
extern void            Party_UpdatePartySearchStatus(void* pStruct);
extern void*           Client_OpenFileObj(const char* path);
extern bool            Client_ProcessFileObj(void* pObj, bool bFlag);
extern void            Client_CloseFileObj(void* pObj);
extern void            Client_ExplainError(int code, const char* msg);
extern void            Cbuf_AppendText(void* buf, const char* text, int a, int b);
extern void            Cbuf_Execute();
extern double          Plat_FloatTime();
extern void            EngineVGui_UpdateProgress();
extern int             V_snprintf_Engine(char* dst, int maxLen, const char* fmt, ...);
extern void            CCommand_Tokenize(CCommandLocal* cmd, const char* text);
extern void            Cmd_ForwardToServer(CCommandLocal* cmd);

__declspec(dllimport) void __stdcall EnterCriticalSection(CritSecObj* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CritSecObj* lpCriticalSection);

} // extern "C"

// ============================================================================
// Verified Exact-Match CEngineClient, CClientState, CEngine & CEngineVGui Methods
// ============================================================================

// @decomp va=0x1401fe160 symbol=CEngineClient_vfunc_267 status=cleaned name=CEngineClient::vfunc_267 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CEngineClient_vfunc_267(void* /*self*/)
{
    return g_nStrValidCount ? g_pszStrValue : "";
}

// @decomp va=0x1401ff750 symbol=CEngineClient_vfunc_343 status=cleaned name=CEngineClient::vfunc_343 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_343(void* /*self*/, int slot)
{
    if (slot == -1)
        g_ClientStates[0].AsIface()->GetActiveSlot();
}

// @decomp va=0x1402043f0 symbol=CEngineClient_vfunc_196 status=cleaned name=CEngineClient::vfunc_196 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_196(void* /*self*/)
{
    return g_nStateA == 5 || g_nStateB == 5;
}

// @decomp va=0x140204780 symbol=CEngineClient_vfunc_216 status=cleaned name=CEngineClient::vfunc_216 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_216(void* /*self*/)
{
    return g_bClientFlagA || g_nClientSignonState == 1;
}

// @decomp va=0x140204f30 symbol=CEngineClient_vfunc_257 status=cleaned name=CEngineClient::vfunc_257 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_257(void* /*self*/)
{
    return !g_bOverlayFlagA && g_bOverlayFlagB;
}

// @decomp va=0x1401fe180 symbol=CEngineClient_vfunc_318 status=cleaned name=CEngineClient::vfunc_318 subsys=engine_core
#pragma float_control(precise, on, push)
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_318(void* /*self*/)
{
    return g_flLastEventTime != 0.0;
}
#pragma float_control(pop)

// @decomp va=0x140200860 symbol=CEngineClient_vfunc_404 status=cleaned name=CEngineClient::vfunc_404 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_vfunc_404(void* /*self*/)
{
    if (g_pCurrentCommunity)
        return g_pCurrentCommunity->m_nField3D8;
    return -1;
}

// @decomp va=0x1402008c0 symbol=CEngineClient_vfunc_405 status=cleaned name=CEngineClient::vfunc_405 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CEngineClient_vfunc_405(void* /*self*/)
{
    if (!g_pCurrentCommunity)
        return "";
    return g_pCurrentCommunity->m_szName;
}

// @decomp va=0x1402008e0 symbol=CEngineClient_vfunc_409 status=cleaned name=CEngineClient::vfunc_409 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_vfunc_409(void* /*self*/)
{
    if (!g_pCurrentCommunity)
        return 0.0f;
    return g_pCurrentCommunity->m_flField3C4;
}

// @decomp va=0x140200900 symbol=CEngineClient_vfunc_410 status=cleaned name=CEngineClient::vfunc_410 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_vfunc_410(void* /*self*/)
{
    if (!g_pCurrentCommunity)
        return 0.0f;
    return g_pCurrentCommunity->m_flField3C8;
}

// @decomp va=0x140201510 symbol=CEngineClient_vfunc_2 status=cleaned name=CEngineClient::vfunc_2 subsys=engine_core
#pragma float_control(precise, on, push)
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_2(void* /*self*/)
{
    return g_flHostTimescale == 1.0f;
}
#pragma float_control(pop)

// @decomp va=0x140202510 symbol=CEngineClient_vfunc_27 status=cleaned name=CEngineClient::vfunc_27 subsys=engine_core
extern "C" DECOMP_NOINLINE EngineSlotEntry58* CEngineClient_vfunc_27(void* /*self*/, int idx)
{
    if ((u32)idx <= 15)
        return &g_SlotEntries58[idx];
    return nullptr;
}

// @decomp va=0x1401feba0 symbol=CEngineClient_vfunc_105 status=cleaned name=CEngineClient::vfunc_105 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_105(void* /*self*/)
{
    if (!g_bFeatureReady)
        return false;
    return g_pFeatureConVar->m_nIntValue == 1;
}

// @decomp va=0x140200970 symbol=CEngineClient_vfunc_413 status=cleaned name=CEngineClient::vfunc_413 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_413(void* /*self*/)
{
    return g_pCurrentCommunity && g_pCurrentCommunity->m_bFlag158 == 1;
}

// @decomp va=0x140204380 symbol=CEngineClient_vfunc_193 status=cleaned name=CEngineClient::vfunc_193 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_193(void* /*self*/)
{
    if (!g_PendingState.m_bActive)
    {
        g_PendingState.m_bActive = 1;
        g_PendingState.m_bPending = 0;
        g_PendingState.m_nValue = -1;
    }
}

// @decomp va=0x140200940 symbol=CEngineClient_vfunc_411 status=cleaned name=CEngineClient::vfunc_411 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CEngineClient_vfunc_411(void* /*self*/)
{
    if (g_pCurrentCommunity && g_pCurrentCommunity->m_nId)
        return g_pCurrentCommunity->m_szTag;
    return "";
}

// @decomp va=0x140200d00 symbol=CEngineClient_vfunc_432 status=cleaned name=CEngineClient::vfunc_432 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_432(void* /*self*/)
{
    for (u32 i = 0; i < 3; ++i)
    {
        if (g_Slots78[i].m_bActive)
            return true;
    }
    return false;
}

// @decomp va=0x140202120 symbol=CEngineClient_vfunc_268 status=cleaned name=CEngineClient::vfunc_268 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_268(void* /*self*/, int mode)
{
    if (mode != 0 || g_nGlobalModeFlag != 0)
        return true;
    if (g_pCurrentCommunity && g_pCurrentCommunity->m_bFlag3CE)
        return true;
    return false;
}

// @decomp va=0x140205940 symbol=CEngineClient_vfunc_311 status=cleaned name=CEngineClient::vfunc_311 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_vfunc_311(void* /*self*/, int idx)
{
    switch (idx)
    {
    case 0:
        return g_pEngineVGuiDefaultPanel;
    case 1:
        return g_EngineVGui.AsIface()->Slot34();
    default:
        return nullptr;
    }
}

// @decomp va=0x140296bb0 symbol=CEngine_vfunc_0 status=cleaned name=CEngine::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE CEngineObj* CEngine_vfunc_0(CEngineObj* self, u32 flags)
{
    self->m_vtable = g_CEngineVTable;
    if (flags & 1)
        EngineSizedDelete(self, 0x40);
    return self;
}

// @decomp va=0x140200a40 symbol=CEngineClient_vfunc_421 status=cleaned name=CEngineClient::vfunc_421 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_421(void* /*self*/, int id)
{
    for (int i = 0; i < g_nCommunityCount; ++i)
    {
        if (g_Communities[i].m_nId == id)
            return true;
    }
    return false;
}

// @decomp va=0x1401ff5e0 symbol=CEngineClient_vfunc_338 status=cleaned name=CEngineClient::vfunc_338 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_338(void* /*self*/, const char* key, u64* outVal)
{
    EngineMapEntry* p = Engine_MapFind(key, g_GlobalMapStorage);
    if (!p)
        return false;
    *outVal = p->m_qword18;
    return true;
}

// @decomp va=0x1402054f0 symbol=CEngineClient_vfunc_295 status=cleaned name=CEngineClient::vfunc_295 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_295(void* /*self*/, const char* pBinding, void* a2, void* a3, int a4, int a5, int a6)
{
    return Key_CodeForBinding(pBinding, a2, a3, a4, a5, a6);
}

// @decomp va=0x1401ff330 symbol=CEngineClient_vfunc_327 status=cleaned name=CEngineClient::vfunc_327 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_327(void* /*self*/)
{
    if (g_pEngineHostObj && g_pEngineHostObj->m_pSubObj)
        EngineSubCleanup(g_pEngineHostObj->m_pSubObj);
    g_pMaterialSystemExt->VFunc1F();
}

// @decomp va=0x1401ff800 symbol=CEngineClient_vfunc_347 status=cleaned name=CEngineClient::vfunc_347 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_vfunc_347(void* /*self*/, int slot, size_t idx)
{
    if (slot == -1)
        g_ClientStates[0].AsIface()->GetActiveSlot();
    return g_DescriptorTable[idx].m_pInfo->m_nField08;
}

// @decomp va=0x140204e40 symbol=CEngineClient_vfunc_246 status=cleaned name=CEngineClient::vfunc_246 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_246(void* /*self*/)
{
    return g_bFlag246A || !g_bFlag246B || g_EngineVGui.AsIface()->Slot25();
}

// @decomp va=0x1402002a0 symbol=CEngineClient_vfunc_379 status=cleaned name=CEngineClient::vfunc_379 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_379(void* /*self*/, int idx)
{
    EngineQueryBuffer buf;
    int val = Engine_QuerySlotInfo(idx, &buf) ? buf.m_bFlag91 : 0;
    return val != 0;
}

// @decomp va=0x140200350 symbol=CEngineClient_vfunc_381 status=cleaned name=CEngineClient::vfunc_381 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_381(void* /*self*/, int idx)
{
    EngineQueryBuffer buf;
    int val = Engine_QuerySlotInfo(idx, &buf) ? buf.m_bFlag92 : 0;
    return val != 0;
}

// @decomp va=0x1401fe9b0 symbol=CEngineClient_vfunc_112 status=cleaned name=CEngineClient::vfunc_112 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_112(void* /*self*/)
{
    if (g_pNetConVar->m_nIntValue)
        return true;
    if (g_nSessionBEnabled && g_SessionB.m_nActive == 1 && g_bSessionBFlag1 && !g_bSessionBFlag2)
        return g_bSessionBResult;
    return false;
}

// @decomp va=0x140204550 symbol=CEngineClient_vfunc_205 status=cleaned name=CEngineClient::vfunc_205 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_vfunc_205(void* /*self*/, int key)
{
    for (int i = g_nKeyValCount - 1; i >= 0; --i)
    {
        if (g_pKeyValEntries[i].m_nKey == key)
            return g_pKeyValEntries[i].m_nVal;
    }
    return 0;
}

// @decomp va=0x140204cc0 symbol=CEngineClient_vfunc_233 status=cleaned name=CEngineClient::vfunc_233 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_233(void* /*self*/, int* outA, int* outB, u8* outC)
{
    EngineNetStatusObj* p = g_pEngineNetStatus;
    if (p)
    {
        if (outA)
            *outA = p->m_nField1A4;
        if (outB)
            *outB = p->m_nField1A8;
        if (outC)
            *outC = p->m_bField1AC;
    }
    else
    {
        *outA = 0;
        *outB = 0;
        *outC = 0;
    }
}

// @decomp va=0x1401fe640 symbol=CEngineClient_vfunc_95 status=cleaned name=CEngineClient::vfunc_95 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CEngineClient_vfunc_95(void* /*self*/)
{
    EngineItemRef* p = Engine_GetItemRefA(g_pActiveItemRef);
    if (p)
        return (const char*)g_EngineMgr.AsIface()->LookupByPackedId(((u32)p->m_wHigh << 8) | p->m_bLow);
    return "";
}

// @decomp va=0x1401fe7a0 symbol=CEngineClient_vfunc_101 status=cleaned name=CEngineClient::vfunc_101 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_vfunc_101(void* /*self*/)
{
    if (!g_pActiveItemRef)
        return nullptr;
    EngineItemRef* p = Engine_GetItemRefB(g_pActiveItemRef);
    if (!p)
        return nullptr;
    return g_EngineMgr.AsIface()->LookupByPackedId(((u32)p->m_wHigh << 8) | p->m_bLow);
}

// @decomp va=0x1401ff0e0 symbol=CEngineClient_vfunc_125 status=cleaned name=CEngineClient::vfunc_125 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_125(void* /*self*/)
{
    if (!g_bOriginInitDone)
    {
        g_bOriginInitDone = 1;
        ICommandLineEngine* pCmd = g_bCmdLineInitialized ? g_CommandLine.AsIface() : nullptr;
        g_bOriginEnabled = (pCmd->ParmValue("-noorigin", nullptr) == nullptr);
    }
}

// @decomp va=0x140200e40 symbol=CEngineClient_vfunc_439 status=cleaned name=CEngineClient::vfunc_439 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_vfunc_439(void* /*self*/, int targetId)
{
    for (u64 i = 0; i < g_EventListACount; ++i)
    {
        EngineEventItem* item = g_EventListA[i];
        if (item && item->m_bActive && item->m_nId > targetId)
            return item->m_nId;
    }
    return -1;
}

// @decomp va=0x140201130 symbol=CEngineClient_vfunc_448 status=cleaned name=CEngineClient::vfunc_448 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_vfunc_448(void* /*self*/, int targetId)
{
    for (u64 i = 0; i < g_EventListBCount; ++i)
    {
        EngineEventItem* item = g_EventListB[i];
        if (item && item->m_bActive && item->m_nId > targetId)
            return item->m_nId;
    }
    return -1;
}

// @decomp va=0x1401ff270 symbol=CEngineClient_vfunc_189 status=cleaned name=CEngineClient::vfunc_189 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_189(void* /*self*/, void* pUser)
{
    if (!pUser)
        return;
    if (g_nOriginDisabled)
        return;
    if (!g_bOriginReady)
        return;
    if (!g_pOriginClient)
        return;
    if (!g_bOriginOnline)
        return;
    if (g_nOriginMode == 1 && (!g_bOriginFriendReady || !g_bOriginOverlayReady))
        return;
    OriginShowFriendsProfileUISync(g_pOriginClient, pUser);
}

// @decomp va=0x1401ff620 symbol=CEngineClient_vfunc_339 status=cleaned name=CEngineClient::vfunc_339 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_339(void* /*self*/, const char* key, void* subKey, void* outVal)
{
    EngineMapEntry* p = Engine_MapFind(key, g_GlobalMapStorage);
    if (!p)
        return false;
    return Engine_MapGetValue(g_GlobalMapStorage, p, subKey, outVal) != 0;
}

// @decomp va=0x1402004c0 symbol=CEngineClient_vfunc_394 status=cleaned name=CEngineClient::vfunc_394 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_394(void* /*self*/, u64 uid)
{
    for (u64 i = 0; i < g_UidRecordCount; ++i)
    {
        if (uid == g_pUidRecords[i].m_nUid)
            return true;
    }
    for (int i = 0; i < g_nExtraUidCount; ++i)
    {
        if (g_ExtraUids[i] == uid)
            return true;
    }
    return false;
}

// ============================================================================
// Batch 2: Larger CEngineClient, CClientState, and CEngineVGui Methods (90B-220B)
// ============================================================================

FORCEINLINE bool EnsureOriginInitialized()
{
    if (!g_bOriginInitDone)
    {
        g_bOriginInitDone = 1;
        ICommandLineEngine* pCmd = g_bCmdLineInitialized ? g_CommandLine.AsIface() : nullptr;
        g_bOriginEnabled = (pCmd->ParmValue("-noorigin", nullptr) == nullptr);
    }
    return g_bOriginEnabled;
}

// @decomp va=0x1401fec00 symbol=CEngineClient_vfunc_116 status=cleaned name=CEngineClient::vfunc_116 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_116(void* /*self*/)
{
    return EnsureOriginInitialized() != 0;
}

// @decomp va=0x140205390 symbol=CEngineClient_vfunc_284 status=cleaned name=CEngineClient::vfunc_284 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_284(void* /*self*/)
{
    for (int i = 1; i < g_ClientStates[0].AsIface()->GetSlotCount(); ++i)
    {
        if (g_ClientStates[0].AsIface()->IsSlotActive(i))
            return true;
    }
    return false;
}

// @decomp va=0x1401fecd0 symbol=CEngineClient_vfunc_118 status=cleaned name=CEngineClient::vfunc_118 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_118(void* /*self*/)
{
    if (EnsureOriginInitialized())
        return Origin_IsReady();
    return false;
}

// @decomp va=0x1401fec60 symbol=CEngineClient_vfunc_117 status=cleaned name=CEngineClient::vfunc_117 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_117(void* /*self*/)
{
    return EnsureOriginInitialized() ? g_bOriginFlag97 : true;
}

// @decomp va=0x1401fef60 symbol=CEngineClient_vfunc_123 status=cleaned name=CEngineClient::vfunc_123 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_123(void* /*self*/)
{
    if (EnsureOriginInitialized())
    {
        Origin_InitStep1();
        EbisuSDK_Tier0_Init();
    }
}

// @decomp va=0x1401fe690 symbol=CEngineClient_vfunc_96 status=cleaned name=CEngineClient::vfunc_96 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_vfunc_96(void* /*self*/, const char* keyName, bool bFlag)
{
    if (!keyName || !keyName[0])
        return nullptr;
    void* kv = KeyValues_FindKey(g_pKeyValuesRoot, keyName, false);
    if (!kv)
        return nullptr;
    EngineItemRef* p = Engine_GetItemRefA2(kv, bFlag);
    if (!p)
        return nullptr;
    return g_EngineMgr.AsIface()->LookupByPackedId(((u32)p->m_wHigh << 8) | p->m_bLow);
}

// @decomp va=0x140204460 symbol=CEngineClient_vfunc_200 status=cleaned name=CEngineClient::vfunc_200 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_200(void* /*self*/)
{
    if (g_pClientDLLClose)
        g_pClientDLLClose->OnGameUIActivated();
    if (g_bGameUIFlagA)
    {
        g_bGameUIResetByte = 0;
        g_EngineVGui.AsIface()->Slot24();
    }
    else if (g_bGameUIFlagB)
    {
        g_EngineVGui.AsIface()->Slot23();
    }
}

// @decomp va=0x140205290 symbol=CEngineClient_vfunc_264 status=cleaned name=CEngineClient::vfunc_264 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_vfunc_264(void* /*self*/, int width, int height)
{
    float flVal = g_pAspectConVar->m_flValue;
    if (flVal > 0.0f)
        return flVal;
    const float* cfg = g_pMaterialSystemExt->GetDisplayConfig();
    if (height != 0)
        return ((float)width / (float)height) * cfg[3];
    return 1.0f;
}

// @decomp va=0x1401fee80 symbol=CEngineClient_vfunc_121 status=cleaned name=CEngineClient::vfunc_121 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_121(void* /*self*/)
{
    if (!EnsureOriginInitialized())
        return false;
    return g_bOriginFlag99 && g_bOriginFlag9A;
}

// @decomp va=0x1401fe930 symbol=CEngineClient_vfunc_111 status=cleaned name=CEngineClient::vfunc_111 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_111(void* /*self*/)
{
    if (g_nSessionBEnabled && g_SessionB.m_nActive == 1 && g_bSessionBFlag1 && g_bSessionBFlag2 && g_nSessionBExtraFlag)
        Party_CancelSearch();
    g_pPartyConVarA->SetInt(0);
    g_pPartyConVarB->SetInt(0);
    memset(g_PartySearchStruct, 0, sizeof(g_PartySearchStruct));
    Party_UpdatePartySearchStatus(g_PartySearchStruct);
}

// @decomp va=0x140202090 symbol=CEngineClient_vfunc_271 status=cleaned name=CEngineClient::vfunc_271 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_271(void* /*self*/, const char* cmd, int flags)
{
    EnterCriticalSection(&g_CbufCritSec);
    Cbuf_AppendText(g_CbufStorage, cmd, 0, flags);
    LeaveCriticalSection(&g_CbufCritSec);
    EnterCriticalSection(&g_CbufCritSec);
    Cbuf_AppendText(g_CbufStorage, "\n", 0, -1);
    LeaveCriticalSection(&g_CbufCritSec);
    Cbuf_Execute();
}

// @decomp va=0x1401fed30 symbol=CEngineClient_vfunc_119 status=cleaned name=CEngineClient::vfunc_119 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc_119(void* /*self*/)
{
    if (!EnsureOriginInitialized())
        return false;
    if (g_nOriginDisabled)
        return false;
    if (!g_bOriginReady)
        return false;
    if (!g_pOriginClient)
        return false;
    if (!g_bOriginOnline)
        return false;
    if (g_nOriginMode == 1)
        return g_bOriginFriendReady && g_bOriginOverlayReady;
    return true;
}

// @decomp va=0x140283490 symbol=CEngineVGui_vfunc_32 status=cleaned name=CEngineVGui::vfunc_32 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_vfunc_32(void* /*self*/, void* /*a2*/, const char* pText)
{
    wchar_t wbuf[512];
    g_pLocalizeExt->ConvertAnsiToUnicode(pText, wbuf, 0x400);
    if (!g_pGameUIVGui || g_pVGuiSkipConVar->m_nIntValue)
        return;
    float elapsed = (float)Plat_FloatTime() - g_flLastVGuiDrawTime;
    float threshold = 0.1f;
    if (g_pGameUIVGui->IsProgressVisible(true))
        threshold = 0.01f;
    if (elapsed >= threshold)
    {
        float now = (float)Plat_FloatTime();
        EngineVGui_UpdateProgress();
        g_flLastVGuiDrawTime = now;
    }
}
