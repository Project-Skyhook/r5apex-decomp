// Source Engine: Server, ClientState, EngineClient, NetMsg, RecvProxy, Avi/Bik, and QueuedCall Helpers

#include "tier0/platform.h"
#include <string.h>

// ============================================================================
// Interfaces & Structures
// ============================================================================

struct INetMsgHandlerSrv
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0;
    virtual bool ProcessClientSayText(void* msg) = 0;    // +0x90
    virtual bool ProcessPINTelemetry(void* msg) = 0;     // +0x98
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0;
    virtual void S20()=0; virtual void S21()=0; virtual void S22()=0; virtual void S23()=0;
    virtual bool ProcessPlaylistOverrides(void* msg) = 0; // +0x120
};

struct NetMessageObjSrv
{
    u8                 pad_00[0x18];
    INetMsgHandlerSrv* m_pHandler; // +0x18
};

struct RecvPropSrv
{
    u8 pad_00[0x40];
    void (*m_pArrayProxyFn)(void* pStruct, int elem, int objId); // +0x40
    void (*m_pProxyFn)(void* pData, void* pStruct, void* pOut);  // +0x48
};

struct Vec3ProxySrv
{
    float x, y, z;
};

struct RecvProxyDataSrv
{
    union {
        u32 m_nPrevious32;
        u64 m_nPrevious64;
        u64 m_PreviousPair[2];
        byte m_PreviousValue[0x20];
    };
    union {
        u32          m_nInt32;
        u64          m_nInt64;
        Vec3ProxySrv m_Vec3Raw;
        byte m_RawValue[0x18];
        struct { u64 m_lo; u64 m_hi; } m_QuatRaw;
    };                           // +0x20

    RecvPropSrv* m_pProp;        // +0x38
    u32          pad_40;
    int          m_nElem;        // +0x44
    u8           pad_48[0x08];
    void*        m_pStruct;      // +0x50
    void*        m_pOut;         // +0x58
    void*        m_pExtra60;     // +0x60
    void*        m_pExtra68;     // +0x68
};

struct IClientDLLSrv
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0;
    virtual void S20()=0; virtual void S21()=0; virtual void S22()=0; virtual void S23()=0;
    virtual void S24()=0; virtual void S25()=0; virtual void S26()=0; virtual void S27()=0;
    virtual void S28()=0; virtual void S29()=0; virtual void S2A()=0; virtual void S2B()=0;
    virtual void S2C()=0; virtual void S2D()=0; virtual void S2E()=0; virtual void S2F()=0;
    virtual void S30()=0; virtual void S31()=0; virtual void S32()=0; virtual void S33()=0;
    virtual void S34()=0; virtual void S35()=0; virtual void S36()=0; virtual void S37()=0;
    virtual void S38()=0; virtual void S39()=0; virtual void S3A()=0; virtual void S3B()=0;
    virtual void S3C()=0; virtual void S3D()=0; virtual void S3E()=0; virtual void S3F()=0;
    virtual void S40()=0; virtual void S41()=0; virtual void S42()=0; virtual void S43()=0;
    virtual void S44()=0; virtual void S45()=0; virtual void S46()=0; virtual void S47()=0;
    virtual void S48()=0; virtual void S49()=0; virtual void S4A()=0; virtual void S4B()=0;
    virtual void S4C()=0; virtual void S4D()=0; virtual void S4E()=0; virtual void S4F()=0;
    virtual void S50()=0; virtual void S51()=0; virtual void S52()=0;
    virtual void V298() = 0; // +0x298
    virtual void V2A0() = 0; // +0x2A0
};

struct IModelLoaderSrv
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual const char* GetModelName(const void* pModel) = 0; // +0x20
    virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void V40() = 0; // +0x40
    virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0; virtual void S0C()=0;
    virtual void V68(int flag) = 0; // +0x68
    virtual void S0E()=0;
    virtual void V78() = 0; // +0x78
};

struct ModelLoaderStorageSrv
{
    void* vtable;
    IModelLoaderSrv* AsIface() { return reinterpret_cast<IModelLoaderSrv*>(this); }
};

struct IClientStatesIfaceSrv
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0;
    virtual int  GetActiveSlot() = 0; // +0x28
    virtual void V30() = 0; // +0x30
    virtual void V38() = 0; // +0x38
    virtual void V40() = 0; // +0x40
    virtual void V48() = 0; // +0x48
    virtual void S0A()=0;
    virtual void V58() = 0; // +0x58
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0;
    virtual void V78() = 0; // +0x78
    virtual void V80() = 0; // +0x80
};

struct ClientStateSlotSrv
{
    u8  pad_00[0x178];
    int m_nField178;   // +0x178
    int m_nField17C;   // +0x17C
    u8  pad_180[0x18B24];
    int m_nField18CA4; // +0x18CA4
    u8  pad_18CA8[0x68];
    int m_nField18D10; // +0x18D10
    int m_nField18D14; // +0x18D14
    u8  pad_18D18[0x58];
    u8  m_bField18D70; // +0x18D70
    u8  pad_18D71[0x1BCB7];
};
static_assert(sizeof(ClientStateSlotSrv) == 0x34A28, "ClientStateSlotSrv size");

struct ClientStatesStorageSrv
{
    ClientStateSlotSrv m_Slots[1];
    IClientStatesIfaceSrv* AsIface() { return reinterpret_cast<IClientStatesIfaceSrv*>(this); }
};

struct ISoundEngineSrv
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0;
    virtual void V58(int a, int b) = 0; // +0x58
};

struct SoundEngineStorageSrv
{
    void* vtable;
    ISoundEngineSrv* AsIface() { return reinterpret_cast<ISoundEngineSrv*>(this); }
};

struct IStringTableSrv
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void* GetString(u32 id) = 0; // +0x20
    virtual void S05()=0; virtual void S06()=0; virtual void S07()=0; virtual void S08()=0;
    virtual int FindStringIndex(const char* name) = 0; // +0x48
};

struct StringTableStorageSrv
{
    void* vtable;
    IStringTableSrv* AsIface() { return reinterpret_cast<IStringTableSrv*>(this); }
};

struct ReplayInfoSrv
{
    u8  pad_00[0x2C];
    int m_nField2C; // +0x2C
    int m_nField30; // +0x30
};

struct DemoStateSrv
{
    u8  pad_00[0x10];
    u8  m_bActive;   // +0x10
    u8  pad_11[3];
    int m_nCurTick;  // +0x14
    int m_nMaxTick;  // +0x18
};

struct ClientGlobalObjSrv
{
    u8 pad_00[0x1A8C];
    u8 m_Data1A8C[1];
};

struct MatchStateObjSrv
{
    int m_nState;      // +0x00
    u8  pad_04[0x3C8];
    u8  m_bFlag3CC;    // +0x3CC
    u8  m_bFlag3CD;    // +0x3CD
    u8  m_bFlag3CE;    // +0x3CE
};

struct ConVarRefSrv
{
    u8  pad_00[0x6C];
    int m_nIntValue; // +0x6C
};

struct DemoPlayerObjSrv
{
    u8  pad_00[0x03];
    u8  m_bFlags03; // +0x03
    u8  pad_04[0x26];
    u16 m_wId2A;    // +0x2A
};

struct EntityHandleWrapSrv
{
    u8  pad_00[0x08];
    u32 m_nHandle; // +0x08
};

struct StatItemSrv
{
    u8  m_bActive; // +0x00
    u8  pad_01[3];
    int m_nValue;  // +0x04
};

struct ActiveSlotInfoSrv
{
    int m_nField00;
    u8  pad_04[0x20];
};
static_assert(sizeof(ActiveSlotInfoSrv) == 0x24, "ActiveSlotInfoSrv size");

struct MatchInfoEntrySrv
{
    u8 data[0xB4];
};
static_assert(sizeof(MatchInfoEntrySrv) == 0xB4, "MatchInfoEntrySrv size");

struct BikChannelSrv
{
    u8  pad_00[0x1C0];
    int m_nVolume1C0; // +0x1C0
    u8  pad_1C4[0x5EC];
};
static_assert(sizeof(BikChannelSrv) == 0x7B0, "BikChannelSrv size");

struct BikMaterialItemSrv
{
    u8  pad_00[0x3C];
    int m_nField3C; // +0x3C
    int m_nField40; // +0x40
    int m_nField44; // +0x44
    int m_nField48; // +0x48
    u8  pad_4C[0x90];
    int m_nFieldDC; // +0xDC
    int m_nFieldE0; // +0xE0
    u8  pad_E4[0x15];
    u8  m_bFieldF9; // +0xF9
};

struct BikMaterialSlotSrv
{
    BikMaterialItemSrv* m_pItem;
    u64                 m_nKey;
};
static_assert(sizeof(BikMaterialSlotSrv) == 0x10, "BikMaterialSlotSrv size");

struct CBikObjSrv
{
    void**              m_vtable;    // +0x00
    BikMaterialSlotSrv* m_pSlots;    // +0x08
};

struct CBikAudioObjSrv
{
    BikChannelSrv m_Channels[1];
};

struct AviMaterialItemSrv
{
    u8  pad_00[0x40];
    int m_nFrameRate;  // +0x40
    int m_nFrameCount; // +0x44
};

struct AviMaterialSlotSrv
{
    AviMaterialItemSrv* m_pItem;
    u64                 m_nKey;
};
static_assert(sizeof(AviMaterialSlotSrv) == 0x10, "AviMaterialSlotSrv size");

struct CAviObjSrv
{
    u8                  pad_00[0x40];
    AviMaterialSlotSrv* m_pSlots; // +0x40
};

struct QueuedCallBufSrv
{
    u8  pad_00[0x08];
    u8* m_pData;     // +0x08
    u32 m_nWritePos; // +0x10
    u32 m_nReadPos;  // +0x14
};

struct WorldLightsHostSrv
{
    u8  pad_00[0x140];
    u8* m_pLights;   // +0x140
    u32 pad_148;
    int m_nBaseIdx;  // +0x14C
};

struct ModelLightCacheKeySrv
{
    u8  pad_00[0x0C];
    int m_nGridIndex; // +0x0C
    u16 m_wCubemap;   // +0x10
};

struct KeyValuesNodeSrv
{
    u8  pad_00[0x18];
    int m_nValue; // +0x18
    u8  pad_1C[0x0C];
    u8  m_bType;  // +0x28
};

struct ICollideableHolderSrv
{
    virtual void S00()=0; virtual void S01()=0;
    virtual void* GetCollideable() = 0; // +0x10
};

struct IClientEntityListSrv
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0;
    virtual ICollideableHolderSrv* GetClientEntityFromHandle(const u32* pHandle) = 0; // +0x18
    virtual ICollideableHolderSrv* GetClientEntity(int entnum) = 0;                   // +0x20
};

struct IEngineTraceSelfSrv
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0;
    virtual void SetupLeafAndEntityListBox(const void* pBox) = 0; // +0x30
};

struct IModelInfoSelfSrv
{
    virtual void S00()=0;
    virtual void* GetModel(int modelIndex) = 0; // +0x08
};

struct NetSayTextMsgSrv
{
    u8   pad_00[0x20];
    char m_szText[1]; // +0x20
};

struct NetChanChainSrv
{
    u8               pad_00[0x500];
    u8               m_bFlags500; // +0x500
    u8               pad_501[7];
    NetChanChainSrv* m_pNext;     // +0x508
};

struct ITickClockSrv
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0;
    virtual void SetScale(float val) = 0; // +0x78
    u8    pad_08[0x60];
    float m_flBaseVal; // +0x68
};

struct MemEntryPairSrv
{
    s64 m_nTime; // +0x00
    u64 m_nAddr; // +0x08
};

struct NetStringDictInnerSrv
{
    u8  pad_00[0x10];
    u16 m_nMaxCount; // +0x10
    u8  pad_12[0x14];
    u16 m_nHighIdx;  // +0x26
};

struct CNetworkStringDictObjSrv
{
    u8                    pad_00[0x10];
    NetStringDictInnerSrv m_Tree; // +0x10
};

struct ClientModelSlotSrv
{
    int   m_nFlags; // +0x00
    u32   pad_04;
    void* m_pModel; // +0x08
};
static_assert(sizeof(ClientModelSlotSrv) == 0x10, "ClientModelSlotSrv size");

struct CEngineObjSrv
{
    void** m_vtable;  // +0x00
    int    m_nState8; // +0x08
    int    m_nStateC; // +0x0C
};

struct IGenericSubV818
{
    virtual void S00()=0;
    virtual void* V08() = 0; // +0x08
};

struct IGenericOwnerV818
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0;
    virtual void S20()=0; virtual void S21()=0; virtual void S22()=0; virtual void S23()=0;
    virtual void S24()=0; virtual void S25()=0; virtual void S26()=0; virtual void S27()=0;
    virtual void S28()=0; virtual void S29()=0; virtual void S2A()=0; virtual void S2B()=0;
    virtual void S2C()=0; virtual void S2D()=0; virtual void S2E()=0; virtual void S2F()=0;
    virtual void S30()=0; virtual void S31()=0; virtual void S32()=0; virtual void S33()=0;
    virtual void S34()=0; virtual void S35()=0; virtual void S36()=0; virtual void S37()=0;
    virtual void S38()=0; virtual void S39()=0; virtual void S3A()=0; virtual void S3B()=0;
    virtual void S3C()=0; virtual void S3D()=0; virtual void S3E()=0; virtual void S3F()=0;
    virtual void S40()=0; virtual void S41()=0; virtual void S42()=0; virtual void S43()=0;
    virtual void S44()=0; virtual void S45()=0; virtual void S46()=0; virtual void S47()=0;
    virtual void S48()=0; virtual void S49()=0; virtual void S4A()=0; virtual void S4B()=0;
    virtual void S4C()=0; virtual void S4D()=0; virtual void S4E()=0; virtual void S4F()=0;
    virtual void S50()=0; virtual void S51()=0; virtual void S52()=0; virtual void S53()=0;
    virtual void S54()=0; virtual void S55()=0; virtual void S56()=0; virtual void S57()=0;
    virtual void S58()=0; virtual void S59()=0; virtual void S5A()=0; virtual void S5B()=0;
    virtual void S5C()=0; virtual void S5D()=0; virtual void S5E()=0; virtual void S5F()=0;
    virtual void S60()=0; virtual void S61()=0; virtual void S62()=0; virtual void S63()=0;
    virtual void S64()=0; virtual void S65()=0; virtual void S66()=0; virtual void S67()=0;
    virtual void S68()=0; virtual void S69()=0; virtual void S6A()=0; virtual void S6B()=0;
    virtual void S6C()=0; virtual void S6D()=0; virtual void S6E()=0; virtual void S6F()=0;
    virtual void S70()=0; virtual void S71()=0; virtual void S72()=0; virtual void S73()=0;
    virtual void S74()=0; virtual void S75()=0; virtual void S76()=0; virtual void S77()=0;
    virtual void S78()=0; virtual void S79()=0; virtual void S7A()=0; virtual void S7B()=0;
    virtual void S7C()=0; virtual void S7D()=0; virtual void S7E()=0; virtual void S7F()=0;
    virtual void S80()=0; virtual void S81()=0; virtual void S82()=0; virtual void S83()=0;
    virtual void S84()=0; virtual void S85()=0; virtual void S86()=0; virtual void S87()=0;
    virtual void S88()=0; virtual void S89()=0; virtual void S8A()=0; virtual void S8B()=0;
    virtual void S8C()=0; virtual void S8D()=0; virtual void S8E()=0; virtual void S8F()=0;
    virtual void S90()=0; virtual void S91()=0; virtual void S92()=0; virtual void S93()=0;
    virtual void S94()=0; virtual void S95()=0; virtual void S96()=0; virtual void S97()=0;
    virtual void S98()=0; virtual void S99()=0; virtual void S9A()=0; virtual void S9B()=0;
    virtual void S9C()=0; virtual void S9D()=0; virtual void S9E()=0; virtual void S9F()=0;
    virtual void SA0()=0; virtual void SA1()=0; virtual void SA2()=0; virtual void SA3()=0;
    virtual void SA4()=0; virtual void SA5()=0; virtual void SA6()=0; virtual void SA7()=0;
    virtual void SA8()=0; virtual void SA9()=0; virtual void SAA()=0; virtual void SAB()=0;
    virtual void SAC()=0; virtual void SAD()=0; virtual void SAE()=0; virtual void SAF()=0;
    virtual void SB0()=0; virtual void SB1()=0; virtual void SB2()=0; virtual void SB3()=0;
    virtual void SB4()=0; virtual void SB5()=0; virtual void SB6()=0; virtual void SB7()=0;
    virtual void SB8()=0; virtual void SB9()=0; virtual void SBA()=0; virtual void SBB()=0;
    virtual void SBC()=0; virtual void SBD()=0; virtual void SBE()=0; virtual void SBF()=0;
    virtual void SC0()=0; virtual void SC1()=0; virtual void SC2()=0; virtual void SC3()=0;
    virtual void SC4()=0; virtual void SC5()=0; virtual void SC6()=0; virtual void SC7()=0;
    virtual void SC8()=0; virtual void SC9()=0; virtual void SCA()=0; virtual void SCB()=0;
    virtual void SCC()=0; virtual void SCD()=0; virtual void SCE()=0; virtual void SCF()=0;
    virtual void SD0()=0; virtual void SD1()=0; virtual void SD2()=0; virtual void SD3()=0;
    virtual void SD4()=0; virtual void SD5()=0; virtual void SD6()=0; virtual void SD7()=0;
    virtual void SD8()=0; virtual void SD9()=0; virtual void SDA()=0; virtual void SDB()=0;
    virtual void SDC()=0; virtual void SDD()=0; virtual void SDE()=0; virtual void SDF()=0;
    virtual void SE0()=0; virtual void SE1()=0; virtual void SE2()=0; virtual void SE3()=0;
    virtual void SE4()=0; virtual void SE5()=0; virtual void SE6()=0; virtual void SE7()=0;
    virtual void SE8()=0; virtual void SE9()=0; virtual void SEA()=0; virtual void SEB()=0;
    virtual void SEC()=0; virtual void SED()=0; virtual void SEE()=0; virtual void SEF()=0;
    virtual void SF0()=0; virtual void SF1()=0; virtual void SF2()=0; virtual void SF3()=0;
    virtual void SF4()=0; virtual void SF5()=0; virtual void SF6()=0; virtual void SF7()=0;
    virtual void SF8()=0; virtual void SF9()=0; virtual void SFA()=0; virtual void SFB()=0;
    virtual void SFC()=0; virtual void SFD()=0; virtual void SFE()=0; virtual void SFF()=0;
    virtual void S100()=0; virtual void S101()=0; virtual void S102()=0;
    virtual IGenericSubV818* GetSub818() = 0; // +0x818
};

struct MapCmdArgsSrv
{
    int  m_nArgc;      // +0x00 (at +0x08 from base)
    u8   pad_04[9];
    char m_szArg1[64]; // +0x0D (at +0x15 from base)
};

// ============================================================================
// External Globals & Callees
// ============================================================================

extern "C" {
extern ReplayInfoSrv*         g_pReplayInfoSrv;
extern IClientDLLSrv*         g_pClientDLLSrv;
extern ModelLoaderStorageSrv  g_ModelLoaderSrv;
extern ClientStatesStorageSrv g_ClientStatesSrv;
extern SoundEngineStorageSrv  g_SoundEngineSrv;
extern StringTableStorageSrv  g_StringTableSrv;
extern DemoPlayerObjSrv*      g_pDemoPlayerSrv;
extern ClientGlobalObjSrv*    g_pClientGlobalSrv;
extern MatchStateObjSrv*      g_pMatchStateSrv;
extern ConVarRefSrv*          g_pCvarCrossplaySrv;
extern ConVarRefSrv*          g_pCvarFlag158Srv;
extern ConVarRefSrv*          g_pCvarFlag159Srv;
extern ConVarRefSrv*          g_pCvarFlag161Srv;
extern bool                   g_bDefaultFlag166Srv;
extern bool                   g_bDefaultFlag158Srv;
extern int                    g_nCmdArgCountSrv;
extern u8                     g_CmdBufferSrv[];
extern u8                     g_OriginBrowserArgSrv[];
extern float                  g_flFogMaxDistSrv;
extern float                  g_flFogMinDistSrv;
extern int                    g_nPerfStatReadyA;
extern int                    g_PerfStatBufA[];
extern int                    g_nPerfStatReadyB;
extern int                    g_PerfStatBufB[];
extern u32                    g_EntityLookupTableSrv[];
extern int                    g_nSlotTableCountSrv;
extern ActiveSlotInfoSrv*     g_pSlotTableSrv;
extern u8                     g_bClientFlag215Srv;
extern int                    g_nClientState215Srv;
extern int                    g_nMatchInfoCountSrv;
extern MatchInfoEntrySrv      g_MatchInfoTableSrv[];
extern u8                     g_bIsDedicatedSrv;
extern int                    g_nClientSignonSrv;
extern char                   g_szLevelNameShortSrv[];
extern char                   g_szLevelNameFullSrv[];
extern u8                     g_bPendingInputBlockedSrv;
extern u8                     g_bPendingInputReadySrv;
extern int                    g_nPendingInputCodeSrv;
extern u64                    g_nStatItemCountSrv;
extern StatItemSrv*           g_pStatItemsSrv[];
extern WorldLightsHostSrv*    g_pWorldLightsHostSrv;
extern IClientEntityListSrv*  g_pClientEntityListSrv;
extern const char*            g_KeyBindingsTableSrv[][5];
extern ITickClockSrv*         g_pTickClockSrv;
extern int                    g_nTickScaleDivSrv;
extern float                  g_flTickScaleCachedSrv;
extern IStringTableSrv*       g_pClientModelTableSrv;
extern ClientModelSlotSrv     g_ClientModelsSrv[];
extern void*                  g_pAviAudioCtxSrv;
extern void (*g_pfnAviPlatformInitSrv)();
extern int                    g_nMapCmdArgcSrv;
extern char                   g_szMapCmdArg1Srv[];

bool        DemoPlayer_Func93(void* pDemo);
bool        DemoPlayer_Func99(void* pDemo);
bool        DemoPlayer_Func103(void* pDemo);
void        Cmd_ExecuteBufferSrv(void* pBuf);
void        OriginShowBrowserUI_Srv(int mode, void* pArg, int a3, int a4);
void        Host_SetTimeoutInternal(int a, int b, int c, float timeout);
void        V_wcscpy_internal(void* dst, void* src, size_t byteCount);
bool        BikMaterial_IsFinishedSrv(void* pMat);
KeyValuesNodeSrv* KeyValues_FindKeySrv(void* pKV, const char* name, bool bCreate);
int         V_stricmpSrv(const char* a, const char* b);
void        ModelRender_ComputeLightingSrv(int gridIdx, float scale, void* pOut);
void        EngineTrace_ComputeRayBoxSrv(const void* pRay, void* pBoxOut);
void        ClientState_HandleSayTextSrv(const char* szText);
void        RecvProxy_DecodeExtraSrv(void* pData, void* a2, void* a3, void* pVal);
int         CRT_strtolSrv(const char* str, char** endptr, int base);
void        Client_SendUIMessageSrv(void* pTarget, bool flag, const char* szEmpty, int val);
u16*        NetStringDict_GetEntrySrv(NetStringDictInnerSrv* pTree, u16 idx);
void        Avi_AllocScratchSrv(int a, int b);
void        NetMsg_RegisterTypeSrv(u32 fourcc, int size, int id, void* a4, void* a5, void* a6, void* a7);
void        Error_Srv(const char* fmt, ...);
const char* Engine_FormatCmdSrv(const char* fmt, const char* arg);
void        Cbuf_AddText_Srv(int slot, const char* text, int delay);
int         Sys_InitGame_Srv(void* engine, void* a2, bool flag);
void        UpdateMaterialSystemConfig_Srv();
}

// ============================================================================
// RecvProxy Dispatchers
// ============================================================================

// @decomp va=0x140217cd0 symbol=RecvProxy_DispatchArrayElem status=cleaned name=RecvProxy_DispatchArrayElem subsys=engine_core
extern "C" void RecvProxy_DispatchArrayElem(RecvProxyDataSrv* pData)
{
    RecvPropSrv* pProp = pData->m_pProp;
    if (pProp && pProp->m_pArrayProxyFn)
    {
        pProp->m_pArrayProxyFn(pData->m_pStruct, pData->m_nElem, static_cast<int>(pData->m_nInt32));
    }
}

// @decomp va=0x140217690 symbol=RecvProxy_DispatchQuat status=cleaned name=RecvProxy_DispatchQuat subsys=engine_core
extern "C" void RecvProxy_DispatchQuat(RecvProxyDataSrv* pData)
{
    RecvPropSrv* pProp = pData->m_pProp;
    if (pProp && pProp->m_pProxyFn)
    {
        pProp->m_pProxyFn(pData, pData->m_pStruct, pData->m_pOut);
        return;
    }
    *static_cast<decltype(pData->m_QuatRaw)*>(pData->m_pOut) = pData->m_QuatRaw;
}

// @decomp va=0x140216bd0 symbol=RecvProxy_DispatchInt32 status=cleaned name=RecvProxy_DispatchInt32 subsys=engine_core
extern "C" void RecvProxy_DispatchInt32(RecvProxyDataSrv* pData)
{
    RecvPropSrv* pProp = pData->m_pProp;
    if (pProp && pProp->m_pProxyFn)
    {
        pProp->m_pProxyFn(pData, pData->m_pStruct, pData->m_pOut);
        return;
    }
    *static_cast<u32*>(pData->m_pOut) = pData->m_nInt32;
}

// @decomp va=0x1402174d0 symbol=RecvProxy_DispatchInt64 status=cleaned name=RecvProxy_DispatchInt64 subsys=engine_core
extern "C" void RecvProxy_DispatchInt64(RecvProxyDataSrv* pData)
{
    RecvPropSrv* pProp = pData->m_pProp;
    if (pProp && pProp->m_pProxyFn)
    {
        pProp->m_pProxyFn(pData, pData->m_pStruct, pData->m_pOut);
        return;
    }
    *static_cast<u64*>(pData->m_pOut) = pData->m_nInt64;
}

// @decomp va=0x140217230 symbol=RecvProxy_DispatchVec3 status=cleaned name=RecvProxy_DispatchVec3 subsys=engine_core
extern "C" void RecvProxy_DispatchVec3(RecvProxyDataSrv* pData)
{
    RecvPropSrv* pProp = pData->m_pProp;
    if (pProp && pProp->m_pProxyFn)
    {
        pProp->m_pProxyFn(pData, pData->m_pStruct, pData->m_pOut);
        return;
    }
    *static_cast<Vec3ProxySrv*>(pData->m_pOut) = pData->m_Vec3Raw;
}

// ============================================================================
// NetMessage Dispatch Thunks
// ============================================================================

// @decomp va=0x1401fb400 symbol=CLC_ClientSayText_vfunc_3 status=cleaned name=CLC_ClientSayText::vfunc_3 subsys=engine_core
extern "C" bool CLC_ClientSayText_vfunc_3(NetMessageObjSrv* self)
{
    return self->m_pHandler->ProcessClientSayText(self);
}

// @decomp va=0x140270590 symbol=CLC_PINTelemetryData_vfunc_3 status=cleaned name=CLC_PINTelemetryData::vfunc_3 subsys=engine_core
extern "C" bool CLC_PINTelemetryData_vfunc_3(NetMessageObjSrv* self)
{
    return self->m_pHandler->ProcessPINTelemetry(self);
}

// @decomp va=0x140270640 symbol=SVC_PlaylistOverrides_vfunc_3 status=cleaned name=SVC_PlaylistOverrides::vfunc_3 subsys=engine_core
extern "C" bool SVC_PlaylistOverrides_vfunc_3(NetMessageObjSrv* self)
{
    return self->m_pHandler->ProcessPlaylistOverrides(self);
}

// ============================================================================
// CEngineClient & CGameUIFuncs Methods
// ============================================================================

// @decomp va=0x1401ff560 symbol=CEngineClient_vfunc_334 status=cleaned name=CEngineClient::vfunc_334 subsys=engine_core
extern "C" int CEngineClient_vfunc_334(void* /*self*/)
{
    if (!g_pReplayInfoSrv)
        return 0;
    return g_pReplayInfoSrv->m_nField2C;
}

// @decomp va=0x1401ff580 symbol=CEngineClient_vfunc_54 status=cleaned name=CEngineClient::vfunc_54 subsys=engine_core
extern "C" int CEngineClient_vfunc_54(void* /*self*/)
{
    if (!g_pReplayInfoSrv)
        return 0;
    return g_pReplayInfoSrv->m_nField30;
}

// @decomp va=0x140205750 symbol=CEngineClient_vfunc_303 status=cleaned name=CEngineClient::vfunc_303 subsys=engine_core
extern "C" void CEngineClient_vfunc_303(void* /*self*/)
{
    g_pClientDLLSrv->V298();
}

// @decomp va=0x140205780 symbol=CEngineClient_vfunc_305 status=cleaned name=CEngineClient::vfunc_305 subsys=engine_core
extern "C" void CEngineClient_vfunc_305(void* /*self*/)
{
    g_pClientDLLSrv->V2A0();
}

// @decomp va=0x140202900 symbol=CEngineClient_vfunc_44 status=cleaned name=CEngineClient::vfunc_44 subsys=engine_core
extern "C" void CEngineClient_vfunc_44(void* /*self*/)
{
    g_ModelLoaderSrv.AsIface()->V40();
}

// @decomp va=0x140202920 symbol=CEngineClient_vfunc_51 status=cleaned name=CEngineClient::vfunc_51 subsys=engine_core
extern "C" void CEngineClient_vfunc_51(void* /*self*/)
{
    g_ModelLoaderSrv.AsIface()->V78();
}

// @decomp va=0x140204b10 symbol=CEngineClient_vfunc_242 status=cleaned name=CEngineClient::vfunc_242 subsys=engine_core
extern "C" const char* CEngineClient_vfunc_242(void* /*self*/, const void* pModel)
{
    return g_ModelLoaderSrv.AsIface()->GetModelName(pModel);
}

// @decomp va=0x140205310 symbol=CEngineClient_vfunc_280 status=cleaned name=CEngineClient::vfunc_280 subsys=engine_core
extern "C" void CEngineClient_vfunc_280(void* /*self*/)
{
    g_ClientStatesSrv.AsIface()->V30();
}

// @decomp va=0x140205330 symbol=CEngineClient_vfunc_283 status=cleaned name=CEngineClient::vfunc_283 subsys=engine_core
extern "C" void CEngineClient_vfunc_283(void* /*self*/)
{
    g_ClientStatesSrv.AsIface()->V58();
}

// @decomp va=0x140205350 symbol=CEngineClient_vfunc_281 status=cleaned name=CEngineClient::vfunc_281 subsys=engine_core
extern "C" void CEngineClient_vfunc_281(void* /*self*/)
{
    g_ClientStatesSrv.AsIface()->V78();
}

// @decomp va=0x1402053f0 symbol=CEngineClient_vfunc_285 status=cleaned name=CEngineClient::vfunc_285 subsys=engine_core
extern "C" void CEngineClient_vfunc_285(void* /*self*/)
{
    g_ClientStatesSrv.AsIface()->V38();
}

// @decomp va=0x140205410 symbol=CEngineClient_vfunc_286 status=cleaned name=CEngineClient::vfunc_286 subsys=engine_core
extern "C" void CEngineClient_vfunc_286(void* /*self*/)
{
    g_ClientStatesSrv.AsIface()->V40();
}

// @decomp va=0x140205430 symbol=CEngineClient_vfunc_287 status=cleaned name=CEngineClient::vfunc_287 subsys=engine_core
extern "C" void CEngineClient_vfunc_287(void* /*self*/)
{
    g_ClientStatesSrv.AsIface()->V48();
}

// @decomp va=0x1401fe5e0 symbol=CEngineClient_vfunc_93 status=cleaned name=CEngineClient::vfunc_93 subsys=engine_core
extern "C" bool CEngineClient_vfunc_93(void* /*self*/)
{
    if (!g_pDemoPlayerSrv)
        return false;
    return DemoPlayer_Func93(g_pDemoPlayerSrv);
}

// @decomp va=0x1401fe740 symbol=CEngineClient_vfunc_99 status=cleaned name=CEngineClient::vfunc_99 subsys=engine_core
extern "C" bool CEngineClient_vfunc_99(void* /*self*/)
{
    if (!g_pDemoPlayerSrv)
        return false;
    return DemoPlayer_Func99(g_pDemoPlayerSrv);
}

// @decomp va=0x1401fe870 symbol=CEngineClient_vfunc_103 status=cleaned name=CEngineClient::vfunc_103 subsys=engine_core
extern "C" bool CEngineClient_vfunc_103(void* /*self*/)
{
    if (!g_pDemoPlayerSrv)
        return false;
    return DemoPlayer_Func103(g_pDemoPlayerSrv);
}

// @decomp va=0x140203a40 symbol=CEngineClient_vfunc_46 status=cleaned name=CEngineClient::vfunc_46 subsys=engine_core
extern "C" void CEngineClient_vfunc_46(void* /*self*/)
{
    g_ModelLoaderSrv.AsIface()->V68(0);
}

// @decomp va=0x140204b30 symbol=CEngineClient_vfunc_224 status=cleaned name=CEngineClient::vfunc_224 subsys=engine_core
extern "C" u8* CEngineClient_vfunc_224(void* /*self*/)
{
    if (g_pClientGlobalSrv)
        return g_pClientGlobalSrv->m_Data1A8C;
    return nullptr;
}

// @decomp va=0x140200840 symbol=CEngineClient_vfunc_403 status=cleaned name=CEngineClient::vfunc_403 subsys=engine_core
extern "C" int CEngineClient_vfunc_403(void* /*self*/)
{
    if (g_pMatchStateSrv)
        return g_pMatchStateSrv->m_nState;
    return -1;
}

// @decomp va=0x140200880 symbol=CEngineClient_vfunc_406 status=cleaned name=CEngineClient::vfunc_406 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_406(void* /*self*/)
{
    if (g_pMatchStateSrv)
        return g_pMatchStateSrv->m_bFlag3CD;
    return 0;
}

// @decomp va=0x1402008a0 symbol=CEngineClient_vfunc_407 status=cleaned name=CEngineClient::vfunc_407 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_407(void* /*self*/)
{
    if (g_pMatchStateSrv)
        return g_pMatchStateSrv->m_bFlag3CE;
    return 0;
}

// @decomp va=0x140205370 symbol=CEngineClient_vfunc_282 status=cleaned name=CEngineClient::vfunc_282 subsys=engine_core
extern "C" void CEngineClient_vfunc_282(void* /*self*/)
{
    g_ClientStatesSrv.AsIface()->V80();
}

// @decomp va=0x1401ff540 symbol=CEngineClient_vfunc_333 status=cleaned name=CEngineClient::vfunc_333 subsys=engine_core
extern "C" void CEngineClient_vfunc_333(void* /*self*/)
{
    if (g_nCmdArgCountSrv >= 1)
    {
        Cmd_ExecuteBufferSrv(g_CmdBufferSrv);
    }
}

// @decomp va=0x140200920 symbol=CEngineClient_vfunc_408 status=cleaned name=CEngineClient::vfunc_408 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_408(void* /*self*/)
{
    if (!g_pMatchStateSrv)
        return 1;
    return g_pMatchStateSrv->m_bFlag3CC;
}

// @decomp va=0x1401ff130 symbol=CEngineClient_vfunc_166 status=cleaned name=CEngineClient::vfunc_166 subsys=engine_core
extern "C" bool CEngineClient_vfunc_166(void* /*self*/)
{
    int val = g_pCvarCrossplaySrv->m_nIntValue;
    if (val >= 0)
        return val != 0;
    return g_bDefaultFlag166Srv;
}

// @decomp va=0x1401ff150 symbol=CEngineClient_vfunc_158 status=cleaned name=CEngineClient::vfunc_158 subsys=engine_core
extern "C" bool CEngineClient_vfunc_158(void* /*self*/)
{
    int val = g_pCvarFlag158Srv->m_nIntValue;
    if (val >= 0)
        return val != 0;
    return g_bDefaultFlag158Srv;
}

// @decomp va=0x1401ff170 symbol=CEngineClient_vfunc_159 status=cleaned name=CEngineClient::vfunc_159 subsys=engine_core
extern "C" bool CEngineClient_vfunc_159(void* /*self*/)
{
    int val = g_pCvarFlag159Srv->m_nIntValue;
    if (val >= 0)
        return val != 0;
    return g_bDefaultFlag158Srv;
}

// @decomp va=0x1401ff190 symbol=CEngineClient_vfunc_161 status=cleaned name=CEngineClient::vfunc_161 subsys=engine_core
extern "C" bool CEngineClient_vfunc_161(void* /*self*/)
{
    int val = g_pCvarFlag161Srv->m_nIntValue;
    if (val >= 0)
        return val != 0;
    return g_bDefaultFlag158Srv;
}

// @decomp va=0x1401fe260 symbol=CEngineClient_vfunc_64 status=cleaned name=CEngineClient::vfunc_64 subsys=engine_core
extern "C" u32 CEngineClient_vfunc_64(void* /*self*/, const EntityHandleWrapSrv* pWrap)
{
    u32 h = pWrap->m_nHandle;
    u32 idx = (h == 0xFFFFFFFFu) ? 0xFFFFu : (h & 0xFFFFu);
    return g_EntityLookupTableSrv[idx];
}

// @decomp va=0x1401fe480 symbol=CEngineClient_vfunc_84 status=cleaned name=CEngineClient::vfunc_84 subsys=engine_core
extern "C" void* CEngineClient_vfunc_84(void* /*self*/)
{
    DemoPlayerObjSrv* pDemo = g_pDemoPlayerSrv;
    if (!pDemo)
        return nullptr;
    u32 id = (static_cast<u32>(pDemo->m_wId2A) << 8) | pDemo->m_bFlags03;
    return g_StringTableSrv.AsIface()->GetString(id);
}

// @decomp va=0x140200030 symbol=CEngineClient_vfunc_371 status=cleaned name=CEngineClient::vfunc_371 subsys=engine_core
extern "C" int CEngineClient_vfunc_371(void* /*self*/)
{
    int slot = g_ClientStatesSrv.AsIface()->GetActiveSlot();
    return g_ClientStatesSrv.m_Slots[slot].m_nField18CA4;
}

// @decomp va=0x140204230 symbol=CEngineClient_vfunc_60 status=cleaned name=CEngineClient::vfunc_60 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_60(void* /*self*/)
{
    int slot = g_ClientStatesSrv.AsIface()->GetActiveSlot();
    return g_ClientStatesSrv.m_Slots[slot].m_bField18D70;
}

// @decomp va=0x140202830 symbol=CEngineClient_vfunc_37 status=cleaned name=CEngineClient::vfunc_37 subsys=engine_core
extern "C" int CEngineClient_vfunc_37(void* /*self*/)
{
    int slot = g_ClientStatesSrv.AsIface()->GetActiveSlot();
    return g_ClientStatesSrv.m_Slots[slot].m_nField17C + 1;
}

// ============================================================================
// Server, Host & Net Helpers
// ============================================================================

// @decomp va=0x14028f060 symbol=Host_DefaultTimeout status=cleaned name=Host_DefaultTimeout subsys=engine_core
extern "C" void Host_DefaultTimeout()
{
    Host_SetTimeoutInternal(1, 1, 1, 500.0f);
}

// @decomp va=0x1401fb530 symbol=CNetChan_SetTailFlag status=cleaned name=CNetChan_SetTailFlag subsys=engine_core
extern "C" void CNetChan_SetTailFlag(NetChanChainSrv* pChan, u8 bFlag)
{
    for (NetChanChainSrv* pNext = pChan->m_pNext; pNext; pNext = pNext->m_pNext)
    {
        pChan = pNext;
    }
    pChan->m_bFlags500 = (pChan->m_bFlags500 & 0xFDu) | static_cast<u8>(bFlag * 2);
}

template<typename T>
static FORCEINLINE void ApplyValue(RecvProxyDataSrv* data, const T& value)
{
    RecvPropSrv* prop = data->m_pProp;
    if (prop && prop->m_pProxyFn)
    {
        prop->m_pProxyFn(data, data->m_pStruct, data->m_pOut);
        return;
    }
    *static_cast<T*>(data->m_pOut) = value;
}

// @decomp va=0x140216c70 symbol=RecvProxy_ResetInt32 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void RecvProxy_ResetInt32(RecvProxyDataSrv* data)
{
    data->m_nPrevious32 = 0;
    data->m_nInt32 = 0;
    ApplyValue(data, data->m_nInt32);
}

// @decomp va=0x140218650 symbol=RecvProxy_ResetInt64 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void RecvProxy_ResetInt64(RecvProxyDataSrv* data)
{
    data->m_nPrevious64 = 0;
    data->m_nInt64 = 0;
    ApplyValue(data, data->m_nInt64);
}

// @decomp va=0x1402175a0 symbol=RecvProxy_ResetVectorXY status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void RecvProxy_ResetVectorXY(RecvProxyDataSrv* data)
{
    data->m_QuatRaw.m_lo = 0;
    data->m_QuatRaw.m_hi = 0;
    data->m_PreviousPair[0] = 0;
    data->m_PreviousPair[1] = 0;
    ApplyValue(data, data->m_QuatRaw.m_lo);
}

// @decomp va=0x140217780 symbol=RecvProxy_ResetQuaternion status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void RecvProxy_ResetQuaternion(RecvProxyDataSrv* data)
{
    data->m_QuatRaw.m_lo = 0;
    data->m_QuatRaw.m_hi = 0;
    data->m_PreviousPair[0] = 0;
    data->m_PreviousPair[1] = 0;
    ApplyValue(data, data->m_QuatRaw);
}

// @decomp va=0x140217360 symbol=RecvProxy_ResetVector status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void RecvProxy_ResetVector(RecvProxyDataSrv* data)
{
    data->m_Vec3Raw.x = 0;
    data->m_Vec3Raw.y = 0;
    data->m_Vec3Raw.z = 0;
    memcpy(data->m_PreviousValue, data->m_RawValue, sizeof(data->m_RawValue));
    ApplyValue(data, data->m_Vec3Raw);
}
