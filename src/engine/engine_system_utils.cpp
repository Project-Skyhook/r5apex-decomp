// Source Engine: EngineVGui, MDLCache, ModelInfo, EngineClient, Avi/Bik, MemAlloc, and System Utilities

#include "tier0/platform.h"
#include <string.h>
#include <math.h>
#include <intrin.h>
#include <emmintrin.h>

// ============================================================================
// OS Primitives & Win32 Imports
// ============================================================================

struct RTL_CS_SYS
{
    u8 data[40];
};

struct RTL_SRW_SYS
{
    void* Ptr;
};

extern "C" {
__declspec(dllimport) void  __stdcall EnterCriticalSection(RTL_CS_SYS* cs);
__declspec(dllimport) void  __stdcall LeaveCriticalSection(RTL_CS_SYS* cs);
__declspec(dllimport) void  __stdcall AcquireSRWLockExclusive(RTL_SRW_SYS* srw);
__declspec(dllimport) void  __stdcall ReleaseSRWLockExclusive(RTL_SRW_SYS* srw);
__declspec(dllimport) void* __stdcall GetCurrentThread();
__declspec(dllimport) int   __stdcall SetThreadPriority(void* hThread, int nPriority);
__declspec(dllimport) void* __stdcall GetForegroundWindow();
__declspec(dllimport) u32   __stdcall timeBeginPeriod(u32 uPeriod);
__declspec(dllimport) void  __stdcall Sleep(u32 dwMilliseconds);
}

// ============================================================================
// Interfaces & Structures (Verified Exact Matches)
// ============================================================================

struct IEngineClientSys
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
    virtual void SD0()=0; virtual void SD1()=0;
    virtual const char* GetLevelName690() = 0; // +0x690
    virtual void SD3()=0; virtual void SD4()=0; virtual void SD5()=0; virtual void SD6()=0;
    virtual void SD7()=0; virtual void SD8()=0; virtual void SD9()=0; virtual void SDA()=0;
    virtual void SDB()=0; virtual void SDC()=0; virtual void SDD()=0; virtual void SDE()=0;
    virtual void SDF()=0; virtual void SE0()=0; virtual void SE1()=0; virtual void SE2()=0;
    virtual void SE3()=0; virtual void SE4()=0; virtual void SE5()=0; virtual void SE6()=0;
    virtual void SE7()=0; virtual void SE8()=0; virtual void SE9()=0; virtual void SEA()=0;
    virtual void SEB()=0; virtual void SEC()=0; virtual void SED()=0; virtual void SEE()=0;
    virtual void SEF()=0; virtual void SF0()=0; virtual void SF1()=0; virtual void SF2()=0;
    virtual void SF3()=0; virtual void SF4()=0; virtual void SF5()=0; virtual void SF6()=0;
    virtual void SF7()=0; virtual void SF8()=0; virtual void SF9()=0; virtual void SFA()=0;
    virtual void SFB()=0; virtual void SFC()=0; virtual void SFD()=0; virtual void SFE()=0;
    virtual void SFF()=0; virtual void S100()=0; virtual void S101()=0; virtual void S102()=0;
    virtual bool IsPlayingDemo818() = 0; // +0x818
};

struct EngineClientStorageSys
{
    void* vtable;
    IEngineClientSys* AsIface() { return reinterpret_cast<IEngineClientSys*>(this); }
};

struct IGameUISys
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void HideGameUI() = 0; // +0x40
};

struct IVGuiPanelSys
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
    virtual void S24()=0; virtual void S25()=0;
    virtual void SetVisible(bool bVis) = 0; // +0x130
    virtual void S27()=0; virtual void S28()=0; virtual void S29()=0; virtual void S2A()=0;
    virtual void S2B()=0; virtual void S2C()=0; virtual void S2D()=0; virtual void S2E()=0;
    virtual void S2F()=0; virtual void S30()=0; virtual void S31()=0; virtual void S32()=0;
    virtual void S33()=0; virtual void S34()=0; virtual void S35()=0; virtual void S36()=0;
    virtual void S37()=0; virtual void S38()=0; virtual void S39()=0; virtual void S3A()=0;
    virtual void S3B()=0; virtual void S3C()=0; virtual void S3D()=0; virtual void S3E()=0;
    virtual void S3F()=0; virtual void S40()=0;
    virtual void MoveToFront() = 0; // +0x208
    virtual void S42()=0; virtual void S43()=0; virtual void S44()=0; virtual void S45()=0;
    virtual void S46()=0; virtual void S47()=0; virtual void S48()=0; virtual void S49()=0;
    virtual void S4A()=0; virtual void S4B()=0; virtual void S4C()=0;
    virtual void SetKeyBoardInputEnabled(bool bEn) = 0; // +0x268
    virtual void S4E()=0; virtual void S4F()=0; virtual void S50()=0; virtual void S51()=0;
    virtual void S52()=0; virtual void S53()=0; virtual void S54()=0; virtual void S55()=0;
    virtual void S56()=0; virtual void S57()=0; virtual void S58()=0; virtual void S59()=0;
    virtual void S5A()=0; virtual void S5B()=0; virtual void S5C()=0; virtual void S5D()=0;
    virtual void S5E()=0; virtual void S5F()=0; virtual void S60()=0; virtual void S61()=0;
    virtual void S62()=0; virtual void S63()=0; virtual void S64()=0; virtual void S65()=0;
    virtual void S66()=0; virtual void S67()=0; virtual void S68()=0; virtual void S69()=0;
    virtual void S6A()=0; virtual void S6B()=0; virtual void S6C()=0; virtual void S6D()=0;
    virtual void S6E()=0; virtual void S6F()=0; virtual void S70()=0; virtual void S71()=0;
    virtual void S72()=0; virtual void S73()=0; virtual void S74()=0; virtual void S75()=0;
    virtual void S76()=0; virtual void S77()=0; virtual void S78()=0; virtual void S79()=0;
    virtual void S7A()=0; virtual void S7B()=0; virtual void S7C()=0; virtual void S7D()=0;
    virtual void S7E()=0; virtual void S7F()=0; virtual void S80()=0; virtual void S81()=0;
    virtual void S82()=0; virtual void S83()=0; virtual void S84()=0; virtual void S85()=0;
    virtual void S86()=0; virtual void S87()=0; virtual void S88()=0; virtual void S89()=0;
    virtual void S8A()=0; virtual void S8B()=0; virtual void S8C()=0; virtual void S8D()=0;
    virtual void V470(bool bVal) = 0; // +0x470
};

struct CEngineVGuiObjSys
{
    u8             pad_00[0x48];
    void*          m_pField48;  // +0x48
    IVGuiPanelSys* m_pPanel50;  // +0x50
    u8             pad_58[0x08];
    IVGuiPanelSys* m_pPanel60;  // +0x60
    IVGuiPanelSys* m_pPanel68;  // +0x68
    u8             pad_70[0x30];
    u8             m_bFlagA0;   // +0xA0
    u8             pad_A1[0x47];
    u8             m_bFlagsE8;  // +0xE8
};

struct IFileSystemFindSys
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0;
    virtual const char* FindFirst(const char* pattern, s64* pHandle) = 0; // +0x100
    virtual void S21()=0; virtual void S22()=0;
    virtual void FindClose(s64 handle) = 0; // +0x118
};

struct VideoCfgSys
{
    u8 pad_00[0x16];
    u8 m_bFlag16;    // +0x16
    u8 m_bMode17;    // +0x17
    u8 pad_18[0x24];
};
static_assert(sizeof(VideoCfgSys) == 0x3C, "VideoCfgSys size");

struct IMatSysVideoSys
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
    virtual const VideoCfgSys* GetConfig180() = 0;                        // +0x180
    virtual void               SetConfig188(const VideoCfgSys* pCfg) = 0; // +0x188
};

struct IVGuiPropASys
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0;
    virtual void V100(void* a, void* b) = 0; // +0x100
};

struct IVGuiPropBSys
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
    virtual void S8C()=0;
    virtual void V468(void* a, bool bFlag) = 0; // +0x468
};

struct VGuiPropReqSys
{
    u8    pad_00[0x08];
    void* m_pKey; // +0x08
    void* m_pVal; // +0x10
};

struct CCommandSimpleSys
{
    int         m_nArgv0;      // +0x00
    int         m_nArgc;       // +0x04
    u8          pad_08[0x410];
    const char* m_pszArg1;     // +0x418
};

struct ISoundEngineSys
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
    virtual void S24()=0; virtual void S25()=0; virtual void S26()=0;
    virtual void V138(const char* a, const char* b) = 0; // +0x138
    virtual void V140() = 0;                             // +0x140
};

struct SoundEngineStorageSys
{
    void* vtable;
    ISoundEngineSys* AsIface() { return reinterpret_cast<ISoundEngineSys*>(this); }
};

struct StudioHdrBodySys
{
    u8  pad_00[0xC0];
    u32 m_nSeqCount;     // +0xC0
    int m_nSeqOffset;    // +0xC4
    u8  pad_C8[0x90];
    int m_nNumIncls;     // +0x158
    u32 pad_15C;
    u16 m_wVirtHandle;   // +0x160
};

struct ConVarIntSys
{
    u8  pad_00[0x6C];
    int m_nIntValue; // +0x6C
};

struct BikSoundObjSys
{
    int   m_nActive;  // +0x00
    u8    pad_04[0x0C];
    void* m_pVal10;   // +0x10
    void* m_pVal18;   // +0x18
    void* m_pVal20;   // +0x20
    u8    pad_28[0x08];
    void* m_pHandle;  // +0x30
};

struct StaticClusterObjSys
{
    u8    pad_00[0x18004];
    u8    m_bStatic18004; // +0x18004
    u8    pad_18005[3];
    void* m_pBuf18008;    // +0x18008
    void* m_pBuf18010;    // +0x18010
};

struct StaticAllocObjSys
{
    void* m_pReserved;
    void (*m_pfnFree)(void* pAlloc, void* ptr);
};

struct IStudioBoneCacheSys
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
    virtual void S24()=0; virtual void S25()=0;
    virtual void* GetVirtualModel130(void* pStudio, u16 h) = 0; // +0x130
};

struct StudioVirtualEntrySys
{
    u8    pad_00[0x08];
    void* m_pSeq; // +0x08
    u8    pad_10[0x08];
};
static_assert(sizeof(StudioVirtualEntrySys) == 0x18, "StudioVirtualEntrySys size");

struct StudioVirtualModelSys
{
    u8                     pad_00[0x08];
    StudioVirtualEntrySys* m_pSeqs; // +0x08
};

struct CStudioHdrWrapSys
{
    u8                     pad_00[0x08];
    StudioHdrBodySys*      m_pHdr08;    // +0x08
    StudioVirtualModelSys* m_pVModel10; // +0x10
};

struct IFlagQuerySys
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0;
    virtual u64 GetRawFlagsF0() = 0; // +0xF0
};

#pragma pack(push, 1)
struct NetEntryClearSys
{
    u32 m_d00;     // +0x00
    u64 m_q04;     // +0x04
    u64 m_q0C;     // +0x0C
    u16 m_w14;     // +0x14
    u8  pad_16;    // +0x16
    u8  m_b17;     // +0x17
};
#pragma pack(pop)

struct UtlStrViewSys
{
    const char* m_psz;   // +0x00
    u8          pad_08[0x10];
    u64         m_nLen;  // +0x18
};

struct CmdLogListenerSys
{
    void* vtable;
    void* m_pFile; // +0x08
};

struct LogContextSys
{
    u32 m_d00;
    u8  m_bFlags04; // +0x04
};

struct ILogFileSys
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void Flush40(void* pFile) = 0; // +0x40
};

struct IDebugOverlayClientSys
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
    virtual void S24()=0; virtual void S25()=0; virtual void S26()=0;
    virtual bool IsActive138() = 0; // +0x138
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
    virtual void S100()=0; virtual void S101()=0; virtual void S102()=0; virtual void S103()=0;
    virtual void S104()=0; virtual void S105()=0; virtual void S106()=0; virtual void S107()=0;
    virtual void S108()=0; virtual void S109()=0; virtual void S10A()=0; virtual void S10B()=0;
    virtual void OnActive860() = 0; // +0x860
};

struct IHostReg78Sys
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0;
    virtual void Unregister78(void* pObj, int flags, void* pField) = 0; // +0x78
};

struct HostRegOuterSys
{
    void* pad_00;
    IHostReg78Sys* AsSub08() { return reinterpret_cast<IHostReg78Sys*>(reinterpret_cast<u8*>(this) + 8); }
};

struct HostUnregObjSys
{
    u8 pad_00[0x108];
    u8 m_Field108[8]; // +0x108
};

struct BoneCacheTableSys
{
    u8         pad_00[0x80];
    RTL_CS_SYS m_CS80; // +0x80
};

struct ICount08Sys
{
    virtual void S00()=0;
    virtual int GetCount08() = 0; // +0x08
};

struct NetStrErrObjSys
{
    u8          pad_00[0x10];
    const char* m_pszName10; // +0x10
};

struct CbufSlotObjSys
{
    u8 data[0x2698];
};

// ============================================================================
// Leaf Helper Structures & Interfaces
// ============================================================================

struct CDataCacheObjSys
{
    void* vtable;   // +0x00
    u64   m_Sub08;  // +0x08
    u64   m_nMax10; // +0x10
};

struct WorldModelSys
{
    u8    pad_00[0x178];
    void* m_pField178; // +0x178
};

struct StdMemAlloc21B0Sys
{
    u8    pad_00[0x21B0];
    void* m_pField21B0; // +0x21B0
    void* m_pField21B8; // +0x21B8
};

struct INetMsgHandlerSys
{
    virtual void S00()=0; virtual void S01()=0;
    virtual bool V10(void* msg) = 0; // +0x10
    virtual void S03()=0;
    virtual bool V20(void* msg) = 0; // +0x20
    virtual void S05()=0; virtual void S06()=0;
    virtual bool V38(void* msg) = 0; // +0x38
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual bool V60(void* msg) = 0; // +0x60
    virtual void S0D()=0; virtual void S0E()=0;
    virtual bool V78(void* msg) = 0; // +0x78
};

struct NetMsgBaseSys
{
    u8                 pad_00[0x18];
    INetMsgHandlerSys* m_pHandler18; // +0x18
};

struct IGenericVTableSys
{
    virtual void S00()=0;
    virtual void* V08() = 0; // +0x08
    virtual void* V10() = 0; // +0x10
    virtual void S03()=0; virtual void S04()=0; virtual void S05()=0; virtual void S06()=0;
    virtual void S07()=0; virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0;
    virtual void* V58() = 0; // +0x58
    virtual void S0C()=0; virtual void S0D()=0;
    virtual void* V70() = 0; // +0x70
    virtual void* V78() = 0; // +0x78
    virtual void* V80() = 0; // +0x80
};

struct ModelFlags114Sys
{
    u8    pad_00[0x04];
    u8    m_Field04[0x0E]; // +0x04
    u8    m_b12;           // +0x12
    u8    pad_13[0xF5];
    u32   m_nFlags108;     // +0x108
    u8    pad_10C[0x08];
    u32   m_nFlags114;     // +0x114
    u8    pad_118[0x40];
    void* m_pField158;     // +0x158
};

struct ConVarParentDataSys
{
    u8    pad_00[0x10];
    u8    m_b10;    // +0x10
    u8    pad_11[7];
    void* m_p18;    // +0x18
    void* m_p20;    // +0x20
    u8    pad_28[0x10];
    u32   m_nFlags38; // +0x38
};

struct ConVarParent08Sys
{
    void*                vtable;
    IGenericVTableSys*   m_pParent08; // +0x08
    u8                   pad_10[0x38];
    ConVarParentDataSys* m_pData48;   // +0x48
};

struct Vec2F32Sys
{
    float x, y;
};

struct ClientMsg20Sys
{
    u8  pad_00[0x20];
    union
    {
        u8  m_b20; // +0x20
        u32 m_n20; // +0x20
    };
};

struct ClientStateObjSys
{
    u8  pad_00[0x150];
    u8  m_b150; // +0x150
    u8  pad_151[0x193];
    u32 m_n2E4; // +0x2E4
};

struct StudioRenderCtxSys
{
    u8    pad_00[0x4C];
    float m_fl4C;  // +0x4C
    u8    pad_50[0xFC];
    int   m_n14C;  // +0x14C
    int   m_n150;  // +0x150
};

struct MDLCacheObjSys
{
    u8    pad_00[0xB0];
    void* m_pB0;      // +0xB0
    u8    m_FieldB8[0x20]; // +0xB8
    u8    m_bArrD8[2];// +0xD8
    u8    m_bArrDA[2];// +0xDA
};

struct Bit98ObjSys
{
    u8  pad_00[0x98];
    u32 m_n98; // +0x98
};

struct Big10078ObjSys
{
    u8    pad_00[0x10078];
    void* m_p10078; // +0x10078
};

struct Inner160ObjSys
{
    u8    pad_00[0x160];
    void* m_p160; // +0x160
};

struct Outer08ObjSys
{
    void*           vtable;
    Inner160ObjSys* m_p08; // +0x08
};

struct PtrArr00ObjSys
{
    u32* m_pArr00; // +0x00
};

struct Eng358InnerSys
{
    u8    pad_00[0x20718];
    void* m_p20718; // +0x20718
};

struct ModelLoaderD0ObjSys
{
    u8 pad_00[0xD0];
    u8 m_FieldD0[8]; // +0xD0
};

struct NetStrTableObjSys
{
    u8                 pad_00[0x20];
    int                m_nMax20;      // +0x20
    int                m_nMax24;      // +0x24
    u8                 m_bFlags28;    // +0x28
    u8                 pad_29[3];
    u8                 m_bFlags2C;    // +0x2C
    u8                 pad_2D[0x0B];
    void*              m_p38;         // +0x38
    void*              m_p40;         // +0x40
    IGenericVTableSys* m_pSub48;      // +0x48
};

struct StaticPropFlag6DSys
{
    u8 pad_00[0x6D];
    u8 m_b6D; // +0x6D
};

struct IVFunc938Sys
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
    virtual void S100()=0; virtual void S101()=0; virtual void S102()=0; virtual void S103()=0;
    virtual void S104()=0; virtual void S105()=0; virtual void S106()=0; virtual void S107()=0;
    virtual void S108()=0; virtual void S109()=0; virtual void S10A()=0; virtual void S10B()=0;
    virtual void S10C()=0; virtual void S10D()=0; virtual void S10E()=0; virtual void S10F()=0;
    virtual void S110()=0; virtual void S111()=0; virtual void S112()=0; virtual void S113()=0;
    virtual void S114()=0; virtual void S115()=0; virtual void S116()=0; virtual void S117()=0;
    virtual void S118()=0; virtual void S119()=0; virtual void S11A()=0; virtual void S11B()=0;
    virtual void S11C()=0; virtual void S11D()=0; virtual void S11E()=0; virtual void S11F()=0;
    virtual void S120()=0; virtual void S121()=0; virtual void S122()=0; virtual void S123()=0;
    virtual void S124()=0; virtual void S125()=0; virtual void S126()=0;
    virtual void* V938() = 0; // +0x938
};

struct EngineTimeObjSys
{
    u8     pad_00[0x10];
    double m_d10;  // +0x10
    u8     pad_18[0x08];
    float  m_fl20; // +0x20
    float  m_fl24; // +0x24
};

struct Range38ObjSys
{
    u8  pad_00[0x38];
    u32 m_nCur38; // +0x38
    u32 m_nMax3C; // +0x3C
};

struct DataCacheSecObjSys
{
    void* vtable;
    void* m_pSub08; // +0x08
};

struct Zero18ObjSys
{
    u8  pad_00[0x18];
    u32 m_n18; // +0x18
};

struct PanelFlag474Sys
{
    u8 pad_00[0x474];
    u8 m_b474; // +0x474
};

struct InternalCtx100Sys
{
    u8    pad_00[0x100];
    void* m_p100; // +0x100
};

// ============================================================================
// External Globals & Callees
// ============================================================================

extern "C" {
extern EngineClientStorageSys  g_EngineClientSys;
extern IGameUISys*             g_pGameUISys;
extern s64                     g_hSysFindHandleSys;
extern IFileSystemFindSys*     g_pFileSystemFindSys;
extern IVGuiPropASys*          g_pVGuiPropASys;
extern IVGuiPropBSys*          g_pVGuiPropBSys;
extern SoundEngineStorageSys   g_SoundEngineSys;
extern int                     g_nLoadscreenPakHandleSys;
extern void                  (*g_pfnFlushRenderHookSys)();
extern ConVarIntSys*           g_pCvarTelemetryOptSys;
extern u8                      g_bTelemetryOptCachedSys;
extern void*                   g_pTelemetrySessionSys;
extern u8                      g_bTelemetryOptBusySys;
extern void                  (*g_pfnBikSetPropSys)(void* h, int prop, void* val);
extern StaticAllocObjSys       g_StaticAllocSys;
extern void*                   g_WatchdogForegroundWindow;
extern u8                      g_bWatchdogInitSys;
extern IStudioBoneCacheSys*    g_pStudioBoneCacheSys;
extern IMatSysVideoSys*        g_pMatSysVideoSys;
extern RTL_CS_SYS              g_NetEntryMutexSys;
extern NetEntryClearSys        g_DefaultNetEntrySys;
extern int                     g_nServerStateSys;
extern char                    g_szServerMapNameSys[];
extern ILogFileSys*            g_pLogFileSys;
extern IDebugOverlayClientSys* g_pDebugOverlayClientSys;
extern HostRegOuterSys*        g_pHostRegOuterSys;
extern ConVarIntSys*           g_pCvarBoneCacheSys;
extern BoneCacheTableSys       g_BoneCacheASys;
extern BoneCacheTableSys       g_BoneCacheBSys;
extern RTL_CS_SYS              g_CbufCSSys;
extern CbufSlotObjSys          g_CbufSlotsSys[];

// Leaf globals
extern WorldModelSys*          g_pWorldModelSys;
extern void*                   g_pMDLCache49ASys;
extern void*                   g_pMDLCache49BSys;
extern int                     g_nEng107StateSys;
extern ConVarIntSys*           g_pCvarEng364Sys;
extern void*                   g_Eng433TableSys[];
extern IGenericVTableSys*      g_pEng208IfaceSys;
extern IGenericVTableSys*      g_pVGui24IfaceSys;
extern int                     g_nState23BSys;
extern double                  g_dStudio42Sys;
extern void*                   g_pDataCache2Sys;
extern double                  g_dEng320Sys;
extern u8                      g_bNet268Sys;
extern void*                   g_pStudio2Sys;
extern void*                   g_Vtbl1E3Sys[];
extern int                     g_nClStateSys;
extern int                     g_nEng212StateSys;
extern u32                     g_nEng304StateSys;
extern int                     g_nEng309StateSys;
extern float                   g_flEng4Sys;
extern float                   g_flEng52Sys;
extern float                   g_flEng316Sys;
extern float                   g_flEng218Sys;
extern float                   g_flEng219Sys;
extern float                   g_flEng291Sys;
extern float                   g_flEng300Sys;
extern u8                      g_Obj1DBSys[];
extern void*                   g_pEng1FD8CSys;
extern void*                   g_pEng1FD8DSys;
extern void*                   g_pEng1FD8ESys;
extern void*                   g_pEng1FD8FSys;
extern u8                      g_bEng75Sys;
extern u8                      g_bEng76Sys;
extern void*                   g_pEng77Sys;
extern u8                      g_bEng89Sys;
extern u8                      g_bEng90Sys;
extern u8                      g_bEng91Sys;
extern u8                      g_bEng92Sys;
extern u8                      g_ObjEng372Sys[];
extern u8                      g_bEng383Sys;
extern u8                      g_ObjEng401Sys[];
extern u8                      g_ObjEng416Sys[];
extern u8                      g_ObjEng462Sys[];
extern void*                   g_pEng5Sys;
extern u8                      g_bEng31Sys;
extern u8                      g_bEng314Sys;
extern u8                      g_bEng199Sys;
extern u8                      g_ObjEng204Sys[];
extern u8                      g_bEng214Sys;
extern u8                      g_bEng259Sys;
extern u8                      g_ObjEng220Sys[];
extern u8                      g_ObjEng221Sys[];
extern u8                      g_bDebug32Sys;
extern u8                      g_bEng251Sys;
extern u8                      g_bEng253Sys;
extern u8                      g_bEng254Sys;
extern u8                      g_bEng255Sys;
extern u8                      g_bEng256Sys;
extern void*                   g_pEng292Sys;
extern u8                      g_bEng296Sys;
extern u8                      g_bEng290Sys;
extern void*                   g_pDebug15Sys;
extern u8                      g_Obj211BSys[];
extern u8                      g_ObjTrace21Sys[];
extern u8                      g_Obj2430ESys[];
extern u8                      g_bFlag24BSys;
extern void*                   g_p27EC4Sys;
extern void*                   g_pRenderView20Sys;
extern u8                      g_b2A2ASys;
extern u8                      g_b2A35Sys;
extern u8                      g_Obj2A53Sys[];
extern void*                   g_pStudio39Sys;
extern void*                   g_pStudio40Sys;
extern u8                      g_Obj472CSys[];
extern int                     g_nEng66Sys;
extern int                     g_nEng187Sys;
extern int                     g_nEng325Sys;
extern u8                      g_bEng331Sys;
extern int                     g_nEng373Sys;
extern int                     g_nEng395Sys;
extern int                     g_nEng8Sys;
extern u8                      g_bEng272Sys;
extern u8                      g_bEng273Sys;
extern int                     g_nEng315Sys;
extern int                     g_nEng62Sys;
extern int                     g_nEng201Sys;
extern int                     g_nEng9Sys;
extern int                     g_nBik64Sys;

void              Host_ErrorShutdown_Sys(const char* msg);
bool              BSP_ReadLumpRaw_Sys(int lump, void** pOutPtr, int* pOutSize);
void              Error_Sys(const char* fmt, ...);
void              Pak_UnloadAsync_Sys(int h);
void              Telemetry_SendOptIn_Sys(const char* name);
void              Telemetry_SendOptOut_Sys(const char* name);
void              Telemetry_FlushSlot_Sys(int slot);
u8                CRT_atoi_u8_Sys(const char* s);
float             Studio_SeqDuration_Sys(CStudioHdrWrapSys* pHdr, const void* pSeq, int seq, const void* pPose);
NetEntryClearSys* NetChan_FindEntry_Sys(void* pKey);
int               V_stricmp_Sys(const char* a, const char* b);
void              FileLog_Printf_Sys(void* pFile, const char* fmt, const char* msg);
void              SharedVFunc_4a4f10_Sys(void* pObj);
void              Host_FreeObj_Sys(void* pObj);
const char*       VarArgs_Sys(const char* fmt, ...);
void              Cbuf_AddText_Sys(int slot, const char* text, int flags);
void              BoneCache_Remove_Sys(BoneCacheTableSys* pCache, void* pKey);
void              Cbuf_InsertRaw_Sys(CbufSlotObjSys* pSlot, const char* pText, int a3, int nDelay);

// Leaf callees
u64               DataCache_FlushSub_Sys(u64* pSub, u64 targetBytes);
void              Eng_Helper458_Sys(int code, const char* pszTag);
void              Helper23B_Sys();
void*             Helper_A8C8B0_Sys(void* a, u8 b);
void*             CMDLCache_vfunc_30_Sys(void* self, u16 h);
void*             CMDLCache_vfunc_29_Sys(void* self, u16 h);
void              NET_Config_Sys(void* a);
void              VGui_DrawText22_Sys(void* self, void* pArg, const char* pszText);
void              Helper_22D290_Sys(void* a, u8 b);
void              Helper_293F60_Sys(void* self, void* p);
void*             Helper_276600_Sys(void* a, void* b);
void*             Helper_279050_Sys(void* a, void* b);
void*             Helper_3628D0_Sys(void* a, void* b);
void*             Plat_LaunchExternalWebBrowser_Sys(void* a, int b);
void*             Helper_34C100_Sys(void* a, void* b);
void*             Helper_326C30_Sys(void* a, int b);
void*             Helper_22A2D0_Sys(void* a, void* b);
void*             Helper_210A80_Sys(void* a, void* b);
void*             Helper_2C0C30_Sys(void* a, int b);
void              V_DrawWorldMeshesDepthOnly_Sys(void* a, int b);
void*             Helper_1CB0B0_Sys(void* a, void* b);
void*             Helper_34C200_Sys(int a, void* b);
void*             Helper_34C330_Sys(int a);
void*             Helper_34C460_Sys(int a);
void*             Helper_34C580_Sys(int a);
void*             Helper_326F20_Sys(int a, int b);
void*             Helper_327230_Sys(int a, int b);
void*             Helper_31C4B0_Sys(int a, void* b);
void*             Helper_4715D0_Sys(void* a);
void*             Helper_1DED60_Sys(void* a);
void*             Helper_A8CBF0_Sys(void* a);
void*             Helper_1F0620_Sys(void* a, void* b);
void*             Helper_279C20_Sys(void* a);
void*             Helper_279960_Sys(void* a);
void*             SetupGamemode_Sys(void* a);
void*             Helper_247630_Sys(void* a);
void*             Helper_361D50_Sys(void* a);
void*             Helper_361F10_Sys(void* a);
void*             Helper_31FB00_Sys(void* a);
void*             Helper_325E40_Sys(void* a);
void*             Helper_270E70_Sys(void* a);
void*             Helper_2817C0_Sys(void* a);
void*             Helper_212ED0_Sys(void* a, void* b);
void*             Helper_2137C0_Sys(void* a, void* b);
void*             Helper_278100_Sys(int a);
void*             Helper_362440_Sys(int a);
void*             Helper_326610_Sys(int a);
void*             Helper_326940_Sys(int a);
void*             Helper_31D460_Sys(int a);
void*             Helper_2C1030_Sys(int a);
void*             Helper_23D010_Sys(int a);
}

// ============================================================================
// Verified Exact Matches (46 Functions, 2,719B)
// ============================================================================

// @decomp va=0x140282f90 symbol=CEngineVGui_vfunc_7 status=cleaned name=CEngineVGui::vfunc_7 subsys=engine_core
extern "C" bool CEngineVGui_vfunc_7(CEngineVGuiObjSys* self)
{
    if (self->m_bFlagsE8 & 8)
        return false;

    const char* pszLevel = g_EngineClientSys.AsIface()->GetLevelName690();
    if (!pszLevel || !pszLevel[0])
        return true;

    if (g_EngineClientSys.AsIface()->IsPlayingDemo818())
        return true;

    self->m_pPanel60->SetVisible(false);
    self->m_pPanel68->SetVisible(false);
    self->m_pPanel60->SetKeyBoardInputEnabled(false);
    self->m_pPanel50->SetVisible(true);
    self->m_pPanel50->MoveToFront();
    self->m_pPanel50->V470(true);
    self->m_pPanel50->SetVisible(true);
    g_pGameUISys->HideGameUI();
    return true;
}

// @decomp va=0x1402af030 symbol=Bik_SetSoundVolumes status=cleaned name=Bik_SetSoundVolumes subsys=engine_core
extern "C" void Bik_SetSoundVolumes(BikSoundObjSys* self)
{
    if (!self->m_pHandle || self->m_nActive < 0)
        return;

    g_pfnBikSetPropSys(self->m_pHandle, 0x13, self->m_pVal10);
    g_pfnBikSetPropSys(self->m_pHandle, 0x14, self->m_pVal18);
    g_pfnBikSetPropSys(self->m_pHandle, 0x15, self->m_pVal20);
}

// @decomp va=0x1402954a0 symbol=Sys_FindFirst status=cleaned name=Sys_FindFirst subsys=engine_core
extern "C" const char* Sys_FindFirst(const char* pPattern)
{
    if (g_hSysFindHandleSys != -1)
    {
        Host_ErrorShutdown_Sys("Sys_FindFirst without close");
        g_pFileSystemFindSys->FindClose(g_hSysFindHandleSys);
    }
    return g_pFileSystemFindSys->FindFirst(pPattern, &g_hSysFindHandleSys);
}

// @decomp va=0x140283db0 symbol=VGui_SetPanelProp status=cleaned name=VGui_SetPanelProp subsys=engine_core
extern "C" void VGui_SetPanelProp(void* /*self*/, const VGuiPropReqSys* pReq)
{
    g_pVGuiPropASys->V100(pReq->m_pKey, nullptr);
    g_pVGuiPropBSys->V468(pReq->m_pKey, true);
    g_pVGuiPropASys->V100(pReq->m_pKey, pReq->m_pVal);
}

// @decomp va=0x1401dc3f0 symbol=BSP_GetLumpChecked status=cleaned name=BSP_GetLumpChecked subsys=engine_core
extern "C" void* BSP_GetLumpChecked(int lump, int expectedSize)
{
    void* pPtr;
    int actualSize;
    if (!BSP_ReadLumpRaw_Sys(lump, &pPtr, &actualSize))
    {
        Error_Sys("Couldn't uncompress lump\n");
        return nullptr;
    }
    if (actualSize != expectedSize)
    {
        Error_Sys("Uncompressed lump size %u != expected size %u\n", actualSize, expectedSize);
        return nullptr;
    }
    return pPtr;
}

// @decomp va=0x14023bdd0 symbol=Mod_UnloadLoadscreenPak status=cleaned name=Mod_UnloadLoadscreenPak subsys=engine_core
extern "C" void Mod_UnloadLoadscreenPak()
{
    if (g_nLoadscreenPakHandleSys == -1)
        return;

    g_SoundEngineSys.AsIface()->V140();
    g_SoundEngineSys.AsIface()->V138("", "");
    g_pfnFlushRenderHookSys();
    Pak_UnloadAsync_Sys(g_nLoadscreenPakHandleSys);
}

// @decomp va=0x140276340 symbol=Telemetry_CheckOptIn status=cleaned name=Telemetry_CheckOptIn subsys=engine_core
extern "C" void Telemetry_CheckOptIn()
{
    int val = g_pCvarTelemetryOptSys->m_nIntValue;
    u8 bEnabled = (val != 0);
    if (bEnabled == g_bTelemetryOptCachedSys)
        return;

    g_bTelemetryOptCachedSys = bEnabled;
    if (!g_pTelemetrySessionSys)
        return;

    if (val)
    {
        Telemetry_SendOptIn_Sys("opt_in_tel");
        return;
    }

    g_bTelemetryOptBusySys = 1;
    Telemetry_SendOptOut_Sys("opt_out_tel");
    for (int i = 0; i < 2; ++i)
    {
        Telemetry_FlushSlot_Sys(i);
    }
    g_bTelemetryOptBusySys = 0;
}

// @decomp va=0x140292130 symbol=StaticProp_FreeCluster status=cleaned name=StaticProp_FreeCluster subsys=engine_core
extern "C" void StaticProp_FreeCluster(StaticClusterObjSys* self)
{
    if (self->m_bStatic18004)
        return;

    if (self->m_pBuf18010)
        g_StaticAllocSys.m_pfnFree(&g_StaticAllocSys, self->m_pBuf18010);
    if (self->m_pBuf18008)
        g_StaticAllocSys.m_pfnFree(&g_StaticAllocSys, self->m_pBuf18008);
    g_StaticAllocSys.m_pfnFree(&g_StaticAllocSys, self);
}

// @decomp va=0x1401c8a60 symbol=Studio_GetSeqDesc status=cleaned name=Studio_GetSeqDesc subsys=engine_core
extern "C" void* Studio_GetSeqDesc(StudioHdrBodySys* pStudio, int idx)
{
    if (!pStudio->m_nNumIncls)
    {
        u32 safeIdx = (static_cast<u32>(idx) < pStudio->m_nSeqCount) ? static_cast<u32>(idx) : 0u;
        return reinterpret_cast<u8*>(pStudio) + pStudio->m_nSeqOffset + static_cast<s64>(static_cast<int>(safeIdx)) * 0xD0;
    }
    StudioVirtualModelSys* pVirt = static_cast<StudioVirtualModelSys*>(
        g_pStudioBoneCacheSys->GetVirtualModel130(pStudio, pStudio->m_wVirtHandle));
    return pVirt->m_pSeqs[idx].m_pSeq;
}

// @decomp va=0x14027b790 symbol=Mem_NormalizeFlags status=cleaned name=Mem_NormalizeFlags subsys=engine_core
extern "C" u64 Mem_NormalizeFlags(IFlagQuerySys* self)
{
    u64 f = (self->GetRawFlagsF0() & ~2ULL) | 1ULL;
    if (f & 0x200ULL)
        f ^= 0x300ULL;
    if (f & 0x4000ULL)
        f ^= 0x6000ULL;
    if ((f & 0xF000000ULL) == 0x9000000ULL)
        f ^= 0xB100000ULL;
    return f;
}

// @decomp va=0x1402298b0 symbol=ButtonCode_RemapJoystick status=cleaned name=ButtonCode_RemapJoystick subsys=engine_core
extern "C" int ButtonCode_RemapJoystick(int code)
{
    if (code >= 0x73 && code <= 0xF2)
        return ((code - 0x73) % 32) + 0x73;
    if (code >= 0xF3 && code <= 0x102)
        return ((code - 0xF3) % 4) + 0xF3;
    if (code >= 0x103 && code <= 0x132)
        return ((code - 0x103) % 12) + 0x103;
    return code;
}

// @decomp va=0x140299eb0 symbol=Watchdog_ThreadLoop status=cleaned name=Watchdog_ThreadLoop subsys=engine_core
extern "C" void Watchdog_ThreadLoop()
{
    SetThreadPriority(GetCurrentThread(), -1);
    for (;;)
    {
        g_WatchdogForegroundWindow = GetForegroundWindow();
        if (!g_bWatchdogInitSys)
        {
            g_bWatchdogInitSys = 1;
            timeBeginPeriod(1);
        }
        Sleep(100);
    }
}

// @decomp va=0x14024a0f0 symbol=Cmd_SetVideoConfig_f status=cleaned name=Cmd_SetVideoConfig_f subsys=engine_core
extern "C" void Cmd_SetVideoConfig_f(const CCommandSimpleSys* pCmd)
{
    if (pCmd->m_nArgc < 2)
        return;

    VideoCfgSys cfg = *g_pMatSysVideoSys->GetConfig180();
    const char* arg = "";
    if (pCmd->m_nArgc > 1)
        arg = pCmd->m_pszArg1;
    u8 mode = CRT_atoi_u8_Sys(arg);
    cfg.m_bMode17 = mode;
    cfg.m_bFlag16 = (mode == 2) ? 2 : 1;
    g_pMatSysVideoSys->SetConfig188(&cfg);
}

#pragma float_control(precise, on, push)
// @decomp va=0x1401d6100 symbol=Studio_GetSeqCycleRate status=cleaned name=Studio_GetSeqCycleRate subsys=engine_core
extern "C" float Studio_GetSeqCycleRate(CStudioHdrWrapSys* pHdr, int seq, const void* pPose)
{
    const void* pSeq;
    if (!pHdr->m_pVModel10)
    {
        StudioHdrBodySys* pRaw = pHdr->m_pHdr08;
        u32 safeIdx = (static_cast<u32>(seq) < pRaw->m_nSeqCount) ? static_cast<u32>(seq) : 0u;
        pSeq = reinterpret_cast<u8*>(pRaw) + pRaw->m_nSeqOffset + static_cast<s64>(static_cast<int>(safeIdx)) * 0xD0;
    }
    else
    {
        pSeq = pHdr->m_pVModel10->m_pSeqs[seq].m_pSeq;
    }

    float dur = Studio_SeqDuration_Sys(pHdr, pSeq, seq, pPose);
    if (dur != 0.0f)
        return 1.0f / dur;
    return 0.0f;
}
#pragma float_control(pop)

// @decomp va=0x1401bfe10 symbol=ImageLoader_GetNumMipMapLevels status=cleaned name=ImageLoader_GetNumMipMapLevels subsys=engine_core
extern "C" int ImageLoader_GetNumMipMapLevels(int width, int height, int depth)
{
    int d = (depth > 0) ? depth : 1;
    if (width < 1 || height < 1 || d < 1)
        return 0;

    int levels = 1;
    while (width != 1 || height != 1 || d != 1)
    {
        width >>= 1;
        height >>= 1;
        d >>= 1;
        if (width < 1) width = 1;
        if (height < 1) height = 1;
        if (d < 1) d = 1;
        ++levels;
    }
    return levels;
}

// @decomp va=0x140264300 symbol=NetChan_ClearEntryLocked status=cleaned name=NetChan_ClearEntryLocked subsys=engine_core
extern "C" void NetChan_ClearEntryLocked(void* pKey)
{
    EnterCriticalSection(&g_NetEntryMutexSys);
    NetEntryClearSys* pEntry = NetChan_FindEntry_Sys(pKey);
    if (pEntry && pEntry != &g_DefaultNetEntrySys)
    {
        pEntry->m_q04 = 0;
        pEntry->m_q0C = 0;
        pEntry->m_w14 = 0;
        pEntry->m_d00 = 0;
        pEntry->m_b17 = 0;
    }
    LeaveCriticalSection(&g_NetEntryMutexSys);
}

// @decomp va=0x1402453e0 symbol=UtlString_CompareLess status=cleaned name=UtlString_CompareLess subsys=engine_core
extern "C" bool UtlString_CompareLess(const UtlStrViewSys* pA, const UtlStrViewSys* pB)
{
    const char* b = (pB->m_nLen == 0) ? "" : pB->m_psz;
    const char* a = (pA->m_nLen == 0) ? "" : pA->m_psz;
    if (!a)
        return false;
    if (!b)
        return true;
    return (u32(V_stricmp_Sys(a, b)) >> 31) != 0;
}

// @decomp va=0x1401e0bd0 symbol=CCmdLibFileLoggingListener_vfunc_1 status=cleaned name=CCmdLibFileLoggingListener::vfunc_1 subsys=engine_core
extern "C" void CCmdLibFileLoggingListener_vfunc_1(CmdLogListenerSys* self, const LogContextSys* pCtx, const char* pszMsg)
{
    if (!self->m_pFile || (pCtx->m_bFlags04 & 1))
        return;

    FileLog_Printf_Sys(self->m_pFile, "%s", pszMsg);
    g_pLogFileSys->Flush40(self->m_pFile);
}

// @decomp va=0x140206750 symbol=DebugOverlay_Dispatch status=cleaned name=DebugOverlay_Dispatch subsys=engine_core
extern "C" void DebugOverlay_Dispatch()
{
    if (!g_pDebugOverlayClientSys)
        return;

    if (g_pDebugOverlayClientSys->IsActive138())
        g_pDebugOverlayClientSys->OnActive860();
    else
        SharedVFunc_4a4f10_Sys(g_pDebugOverlayClientSys);
}

// @decomp va=0x14022fbf0 symbol=Host_UnregisterAndFree status=cleaned name=Host_UnregisterAndFree subsys=engine_core
extern "C" void Host_UnregisterAndFree(HostUnregObjSys* pObj)
{
    g_pHostRegOuterSys->AsSub08()->Unregister78(pObj, 0, pObj->m_Field108);
    if (pObj)
        Host_FreeObj_Sys(pObj);
}

// @decomp va=0x14023cb80 symbol=Cmd_MapRestartA_f status=cleaned name=Cmd_MapRestartA_f subsys=engine_core
extern "C" void Cmd_MapRestartA_f()
{
    if (g_nServerStateSys < 2)
        return;
    Cbuf_AddText_Sys(0, VarArgs_Sys("map %s", g_szServerMapNameSys), 0);
}

// @decomp va=0x14023cbc0 symbol=Cmd_MapRestartB_f status=cleaned name=Cmd_MapRestartB_f subsys=engine_core
extern "C" void Cmd_MapRestartB_f()
{
    if (g_nServerStateSys < 2)
        return;
    Cbuf_AddText_Sys(0, VarArgs_Sys("changelevel %s\n", g_szServerMapNameSys), 0);
}

// @decomp va=0x1401d2240 symbol=BoneCache_RemoveLocked status=cleaned name=BoneCache_RemoveLocked subsys=engine_core
extern "C" void BoneCache_RemoveLocked(void* pKey)
{
    BoneCacheTableSys* pCache = g_pCvarBoneCacheSys->m_nIntValue ? &g_BoneCacheBSys : &g_BoneCacheASys;
    EnterCriticalSection(&pCache->m_CS80);
    BoneCache_Remove_Sys(pCache, pKey);
    LeaveCriticalSection(&pCache->m_CS80);
}

// @decomp va=0x14025cec0 symbol=NetStr_ErrorDump status=cleaned name=NetStr_ErrorDump subsys=engine_core
extern "C" void NetStr_ErrorDump(const NetStrErrObjSys* self, ICount08Sys* pTable, const char* pszMsg)
{
    for (u32 i = 0; i < static_cast<u32>(pTable->GetCount08()); ++i)
    {
    }
    Error_Sys("String table \"%s\" is full, can't add \"%s\". Check console for list of strings\n", self->m_pszName10, pszMsg);
}

// @decomp va=0x14020d3e0 symbol=Cbuf_InsertTextLocked status=cleaned name=Cbuf_InsertTextLocked subsys=engine_core
extern "C" void Cbuf_InsertTextLocked(int slot, const char* pText, int nDelay)
{
    EnterCriticalSection(&g_CbufCSSys);
    Cbuf_InsertRaw_Sys(&g_CbufSlotsSys[slot], pText, 0, nDelay);
    LeaveCriticalSection(&g_CbufCSSys);
}

// @decomp va=0x1401e51b0 symbol=CMDLCache_vfunc_49 status=cleaned name=CMDLCache::vfunc_49 subsys=engine_core
extern "C" void CMDLCache_vfunc_49(void* /*self*/, void* a, void* b)
{
    g_pMDLCache49ASys = a;
    g_pMDLCache49BSys = b;
}

// @decomp va=0x1401f7310 symbol=CDataCache_vfunc_8 status=cleaned name=CDataCache::vfunc_8 subsys=engine_core
extern "C" u64 CDataCache_vfunc_8(CDataCacheObjSys* self, u64 maxBytes)
{
    self->m_nMax10 = maxBytes;
    return DataCache_FlushSub_Sys(&self->m_Sub08, 0);
}

// @decomp va=0x1401febc0 symbol=CEngineClient_vfunc_107 status=cleaned name=CEngineClient::vfunc_107 subsys=engine_core
extern "C" bool CEngineClient_vfunc_107(void* /*self*/)
{
    return static_cast<u32>(g_nEng107StateSys - 1) <= 1u;
}

// @decomp va=0x1401ffeb0 symbol=CEngineClient_vfunc_364 status=cleaned name=CEngineClient::vfunc_364 subsys=engine_core
extern "C" bool CEngineClient_vfunc_364(void* /*self*/)
{
    return g_pCvarEng364Sys->m_nIntValue != 0;
}

// @decomp va=0x140200d30 symbol=CEngineClient_vfunc_433 status=cleaned name=CEngineClient::vfunc_433 subsys=engine_core
extern "C" void* CEngineClient_vfunc_433(void* /*self*/, u8 idx)
{
    return g_Eng433TableSys[idx];
}

// @decomp va=0x140244000 symbol=CModelRender_vfunc_19 status=cleaned name=CModelRender::vfunc_19 subsys=engine_core
extern "C" void* CModelRender_vfunc_19(void* /*self*/)
{
    return g_pWorldModelSys->m_pField178;
}

// @decomp va=0x140462910 symbol=CStdMemAlloc_vfunc_29 status=cleaned name=CStdMemAlloc::vfunc_29 subsys=engine_core
extern "C" void* CStdMemAlloc_vfunc_29(StdMemAlloc21B0Sys* self, void* pNew)
{
    void* pOld = self->m_pField21B0;
    self->m_pField21B0 = pNew;
    return pOld;
}

// @decomp va=0x1401fb140 symbol=NET_SetConVar_vfunc_3 status=cleaned name=NET_SetConVar::vfunc_3 subsys=engine_core
extern "C" bool NET_SetConVar_vfunc_3(NetMsgBaseSys* self)
{
    return self->m_pHandler18->V10(self);
}

// @decomp va=0x1401fb360 symbol=CLC_ClaimClientSidePickup_vfunc_3 status=cleaned name=CLC_ClaimClientSidePickup::vfunc_3 subsys=engine_core
extern "C" bool CLC_ClaimClientSidePickup_vfunc_3(NetMsgBaseSys* self)
{
    return self->m_pHandler18->V78(self);
}

// @decomp va=0x140201430 symbol=CEngineClient_vfunc_458 status=cleaned name=CEngineClient::vfunc_458 subsys=engine_core
extern "C" void CEngineClient_vfunc_458(void* /*self*/, int code)
{
    Eng_Helper458_Sys(code, "msg");
}

// @decomp va=0x140201cd0 symbol=CEngineClient_vfunc_19 status=cleaned name=CEngineClient::vfunc_19 subsys=engine_core
extern "C" void CEngineClient_vfunc_19(void* /*self*/, int* pW, int* pH)
{
    *pW = 1920;
    *pH = 1080;
}

// @decomp va=0x1402046d0 symbol=CEngineClient_vfunc_208 status=cleaned name=CEngineClient::vfunc_208 subsys=engine_core
extern "C" void* CEngineClient_vfunc_208(void* /*self*/)
{
    return g_pEng208IfaceSys->V58();
}

// @decomp va=0x1402297b0 symbol=CLC_VoiceData_vfunc_3 status=cleaned name=CLC_VoiceData::vfunc_3 subsys=engine_core
extern "C" bool CLC_VoiceData_vfunc_3(NetMsgBaseSys* self)
{
    return self->m_pHandler18->V38(self);
}

// @decomp va=0x140229840 symbol=SVC_UpdateStringTable_vfunc_3 status=cleaned name=SVC_UpdateStringTable::vfunc_3 subsys=engine_core
extern "C" bool SVC_UpdateStringTable_vfunc_3(NetMsgBaseSys* self)
{
    return self->m_pHandler18->V60(self);
}

// @decomp va=0x140243a50 symbol=CModelRender_vfunc_16 status=cleaned name=CModelRender::vfunc_16 subsys=engine_core
extern "C" bool CModelRender_vfunc_16(void* /*self*/, const ModelFlags114Sys* pModel)
{
    return (pModel->m_nFlags114 & 0x404) != 0;
}

// @decomp va=0x140282c40 symbol=CEngineVGui_vfunc_24 status=cleaned name=CEngineVGui::vfunc_24 subsys=engine_core
extern "C" void* CEngineVGui_vfunc_24(void* /*self*/)
{
    return g_pVGui24IfaceSys->V10();
}

// @decomp va=0x1402859f0 symbol=CEngineVGui_vfunc_41 status=cleaned name=CEngineVGui::vfunc_41 subsys=engine_core
extern "C" void* CEngineVGui_vfunc_41(void* /*self*/)
{
    return g_pVGui24IfaceSys->V78();
}

// @decomp va=0x1402a7c60 symbol=NET_MTXUserMsg_vfunc_3 status=cleaned name=NET_MTXUserMsg::vfunc_3 subsys=engine_core
extern "C" bool NET_MTXUserMsg_vfunc_3(NetMsgBaseSys* self)
{
    return self->m_pHandler18->V20(self);
}

// @decomp va=0x140470730 symbol=ConVar_vfunc_1 status=cleaned name=ConVar::vfunc_1 subsys=engine_core
extern "C" void* ConVar_vfunc_1(ConVarParent08Sys* self)
{
    return self->m_pParent08->V80();
}

// @decomp va=0x14025ef60 symbol=PtrU32_CompareGreater status=cleaned name=PtrU32_CompareGreater subsys=engine_core
extern "C" bool PtrU32_CompareGreater(const u32* const* a, const u32* const* b)
{
    return **a > **b;
}

// @decomp va=0x14023b940 symbol=Engine_CheckState23B status=cleaned name=Engine_CheckState23B subsys=engine_core
extern "C" void Engine_CheckState23B()
{
    if (g_nState23BSys < 2)
        Helper23B_Sys();
}

// ============================================================================
// Engine Interface Accessors, Thunks & Leaf Methods (6B - 13B)
// ============================================================================

// @decomp va=0x1402292b0 symbol=Vec2_InitReturn status=cleaned name=Vec2_InitReturn subsys=engine_core
extern "C" Vec2F32Sys* Vec2_InitReturn(Vec2F32Sys* self, float x, float y)
{
    self->x = x;
    self->y = y;
    return self;
}

// @decomp va=0x140281fd0 symbol=CEngineVGui_vfunc_9 status=cleaned name=CEngineVGui::vfunc_9 subsys=engine_core
extern "C" bool CEngineVGui_vfunc_9(const CEngineVGuiObjSys* self)
{
    return (self->m_bFlagsE8 >> 3) & 1;
}

// @decomp va=0x14028dda0 symbol=CClientState_vfunc_9 status=cleaned name=CClientState::vfunc_9 subsys=engine_core
extern "C" bool CClientState_vfunc_9(ClientStateObjSys* self, const ClientMsg20Sys* pMsg)
{
    self->m_b150 = pMsg->m_b20;
    return true;
}

// @decomp va=0x140457c30 symbol=CStudioRenderContext_vfunc_24 status=cleaned name=CStudioRenderContext::vfunc_24 subsys=engine_core
extern "C" void CStudioRenderContext_vfunc_24(StudioRenderCtxSys* self, float flVal, int nVal)
{
    self->m_fl4C = flVal;
    self->m_n150 = nVal;
}

// @decomp va=0x140458840 symbol=CStudioRenderContext_vfunc_42 status=cleaned name=CStudioRenderContext::vfunc_42 subsys=engine_core
extern "C" void CStudioRenderContext_vfunc_42(void* /*self*/, double* pOut)
{
    *pOut = g_dStudio42Sys;
}

// @decomp va=0x1401e3c20 symbol=CMDLCache_vfunc_56 status=cleaned name=CMDLCache::vfunc_56 subsys=engine_core
extern "C" void CMDLCache_vfunc_56(MDLCacheObjSys* self, int idx, u8 val)
{
    self->m_bArrD8[idx] = val;
}

// @decomp va=0x1401e3c30 symbol=CMDLCache_vfunc_58 status=cleaned name=CMDLCache::vfunc_58 subsys=engine_core
extern "C" void CMDLCache_vfunc_58(MDLCacheObjSys* self, int idx, u8 val)
{
    self->m_bArrDA[idx] = val;
}

// @decomp va=0x1401e3c40 symbol=CMDLCache_vfunc_55 status=cleaned name=CMDLCache::vfunc_55 subsys=engine_core
extern "C" u8 CMDLCache_vfunc_55(const MDLCacheObjSys* self, int idx)
{
    return self->m_bArrD8[idx];
}

// @decomp va=0x1401e3c50 symbol=CMDLCache_vfunc_57 status=cleaned name=CMDLCache::vfunc_57 subsys=engine_core
extern "C" u8 CMDLCache_vfunc_57(const MDLCacheObjSys* self, int idx)
{
    return self->m_bArrDA[idx];
}

// @decomp va=0x1401e6600 symbol=CMDLCache_vfunc_25 status=cleaned name=CMDLCache::vfunc_25 subsys=engine_core
extern "C" void* CMDLCache_vfunc_25(void* /*self*/, void* a, u8 b)
{
    return Helper_A8C8B0_Sys(a, b);
}

// @decomp va=0x1401e7e80 symbol=CMDLCache_vfunc_47 status=cleaned name=CMDLCache::vfunc_47 subsys=engine_core
extern "C" void* CMDLCache_vfunc_47(void* self, const StudioHdrBodySys* pStudio)
{
    return CMDLCache_vfunc_30_Sys(self, pStudio->m_wVirtHandle);
}

// @decomp va=0x1401e7e90 symbol=CMDLCache_vfunc_46 status=cleaned name=CMDLCache::vfunc_46 subsys=engine_core
extern "C" void* CMDLCache_vfunc_46(void* self, const StudioHdrBodySys* pStudio)
{
    return CMDLCache_vfunc_29_Sys(self, pStudio->m_wVirtHandle);
}

// @decomp va=0x1401f7230 symbol=CDataCache_vfunc_2 status=cleaned name=CDataCache::vfunc_2 subsys=engine_core
extern "C" void CDataCache_vfunc_2(void* /*self*/)
{
    g_pDataCache2Sys = nullptr;
}

// @decomp va=0x1401fd900 symbol=SharedVFunc_1fd900 status=cleaned name=shared_vfunc_1fd900 subsys=engine_core
extern "C" bool SharedVFunc_1fd900(const Bit98ObjSys* self)
{
    return (self->m_n98 >> 12) & 1;
}

// @decomp va=0x1401fe220 symbol=CEngineClient_vfunc_320 status=cleaned name=CEngineClient::vfunc_320 subsys=engine_core
extern "C" void CEngineClient_vfunc_320(void* /*self*/)
{
    _mm_store_sd(&g_dEng320Sys, _mm_setzero_pd());
}

// @decomp va=0x1402681e0 symbol=NET_SetConfigActive status=cleaned name=NET_SetConfigActive subsys=engine_core
extern "C" void NET_SetConfigActive(void* a)
{
    g_bNet268Sys = 1;
    NET_Config_Sys(a);
}

// @decomp va=0x140269b70 symbol=Math_InWrappedRangeU32 status=cleaned name=Math_InWrappedRangeU32 subsys=engine_core
extern "C" bool Math_InWrappedRangeU32(u32 val, u32 lo, u32 hi)
{
    return (val - lo) <= (hi - lo);
}

// @decomp va=0x140283940 symbol=CEngineVGui_vfunc_21 status=cleaned name=CEngineVGui::vfunc_21 subsys=engine_core
extern "C" void CEngineVGui_vfunc_21(void* self, void* pArg)
{
    VGui_DrawText22_Sys(self, pArg, "ingamemenu_activate");
}

// @decomp va=0x1402861c0 symbol=CVRenderView_vfunc_6 status=cleaned name=CVRenderView::vfunc_6 subsys=engine_core
extern "C" void CVRenderView_vfunc_6(void* /*self*/, void* a, u8 b)
{
    Helper_22D290_Sys(a, b);
}

// @decomp va=0x14028dde0 symbol=CClientState_vfunc_35 status=cleaned name=CClientState::vfunc_35 subsys=engine_core
extern "C" bool CClientState_vfunc_35(ClientStateObjSys* self, const ClientMsg20Sys* pMsg)
{
    self->m_n2E4 = pMsg->m_n20;
    return true;
}

// @decomp va=0x140294630 symbol=StaticProp_Forward10078 status=cleaned name=StaticProp_Forward10078 subsys=engine_core
extern "C" void StaticProp_Forward10078(Big10078ObjSys* self)
{
    Helper_293F60_Sys(self, self->m_p10078);
}

// @decomp va=0x1402ace90 symbol=SharedVFunc_2ace90 status=cleaned name=shared_vfunc_2ace90 subsys=engine_core
extern "C" void* SharedVFunc_2ace90(const Outer08ObjSys* self)
{
    return self->m_p08->m_p160;
}

// @decomp va=0x1404566e0 symbol=CStudioRenderContext_vfunc_2 status=cleaned name=CStudioRenderContext::vfunc_2 subsys=engine_core
extern "C" void CStudioRenderContext_vfunc_2(void* /*self*/)
{
    g_pStudio2Sys = nullptr;
}

// @decomp va=0x1401e3120 symbol=Obj1E3_ResetVtable status=cleaned name=Obj1E3_ResetVtable subsys=engine_core
extern "C" void Obj1E3_ResetVtable(void** self)
{
    *self = g_Vtbl1E3Sys;
}

// @decomp va=0x1401e9520 symbol=UtlVec_GetElemPtr32 status=cleaned name=UtlVec_GetElemPtr32 subsys=engine_core
extern "C" u32* UtlVec_GetElemPtr32(PtrArr00ObjSys* self, int idx)
{
    return &self->m_pArr00[idx];
}

// @decomp va=0x1401fe410 symbol=CEngineClient_vfunc_79 status=cleaned name=CEngineClient::vfunc_79 subsys=engine_core
extern "C" void* CEngineClient_vfunc_79(void* /*self*/, void* a, void* b)
{
    return Helper_276600_Sys(a, b);
}

// @decomp va=0x1401fe440 symbol=CEngineClient_vfunc_82 status=cleaned name=CEngineClient::vfunc_82 subsys=engine_core
extern "C" void* CEngineClient_vfunc_82(void* /*self*/, void* a, void* b)
{
    return Helper_279050_Sys(a, b);
}

// @decomp va=0x1401ff6e0 symbol=CEngineClient_vfunc_341 status=cleaned name=CEngineClient::vfunc_341 subsys=engine_core
extern "C" void* CEngineClient_vfunc_341(void* /*self*/, void* a, void* b)
{
    return Helper_3628D0_Sys(a, b);
}

// @decomp va=0x1401ffc90 symbol=CEngineClient_vfunc_358 status=cleaned name=CEngineClient::vfunc_358 subsys=engine_core
extern "C" void* CEngineClient_vfunc_358(void* /*self*/, Eng358InnerSys* const* ppObj)
{
    return (*ppObj)->m_p20718;
}

// @decomp va=0x1401ffee0 symbol=CEngineClient_vfunc_368 status=cleaned name=CEngineClient::vfunc_368 subsys=engine_core
extern "C" void* CEngineClient_vfunc_368(void* /*self*/, void* a, int b)
{
    return Plat_LaunchExternalWebBrowser_Sys(a, b);
}

// @decomp va=0x140200090 symbol=CEngineClient_vfunc_375 status=cleaned name=CEngineClient::vfunc_375 subsys=engine_core
extern "C" void* CEngineClient_vfunc_375(void* /*self*/, void* a, void* b)
{
    return Helper_34C100_Sys(a, b);
}

// @decomp va=0x140200ae0 symbol=CEngineClient_vfunc_423 status=cleaned name=CEngineClient::vfunc_423 subsys=engine_core
extern "C" void* CEngineClient_vfunc_423(void* /*self*/, void* a, int b)
{
    return Helper_326C30_Sys(a, b);
}

// @decomp va=0x1402019a0 symbol=CEngineClient_vfunc_7 status=cleaned name=CEngineClient::vfunc_7 subsys=engine_core
extern "C" void* CEngineClient_vfunc_7(void* /*self*/, void* a, void* b)
{
    return Helper_22A2D0_Sys(a, b);
}

// @decomp va=0x140201c10 symbol=CEngineClient_vfunc_15 status=cleaned name=CEngineClient::vfunc_15 subsys=engine_core
extern "C" void* CEngineClient_vfunc_15(void* /*self*/, void* a, void* b)
{
    return Helper_210A80_Sys(a, b);
}

// @decomp va=0x1402043e0 symbol=CEngineClient_vfunc_195 status=cleaned name=CEngineClient::vfunc_195 subsys=engine_core
extern "C" bool CEngineClient_vfunc_195(void* /*self*/)
{
    return g_nClStateSys == 8;
}

// @decomp va=0x140204410 symbol=CEngineClient_vfunc_197 status=cleaned name=CEngineClient::vfunc_197 subsys=engine_core
extern "C" bool CEngineClient_vfunc_197(void* /*self*/)
{
    return g_nClStateSys >= 2;
}

// @decomp va=0x140204420 symbol=CEngineClient_vfunc_198 status=cleaned name=CEngineClient::vfunc_198 subsys=engine_core
extern "C" bool CEngineClient_vfunc_198(void* /*self*/)
{
    return g_nClStateSys >= 6;
}

// @decomp va=0x140204740 symbol=CEngineClient_vfunc_212 status=cleaned name=CEngineClient::vfunc_212 subsys=engine_core
extern "C" bool CEngineClient_vfunc_212(void* /*self*/)
{
    return g_nEng212StateSys == 1;
}

// @decomp va=0x1402055c0 symbol=CEngineClient_vfunc_299 status=cleaned name=CEngineClient::vfunc_299 subsys=engine_core
extern "C" void* CEngineClient_vfunc_299(void* /*self*/, void* a, int b)
{
    return Helper_2C0C30_Sys(a, b);
}

// @decomp va=0x140205770 symbol=CEngineClient_vfunc_304 status=cleaned name=CEngineClient::vfunc_304 subsys=engine_core
extern "C" bool CEngineClient_vfunc_304(void* /*self*/)
{
    return g_nEng304StateSys <= 3u;
}

// @decomp va=0x1402058f0 symbol=CEngineClient_vfunc_309 status=cleaned name=CEngineClient::vfunc_309 subsys=engine_core
extern "C" bool CEngineClient_vfunc_309(void* /*self*/)
{
    return g_nEng309StateSys >= 2;
}

// @decomp va=0x14023b750 symbol=Host_SetState6 status=cleaned name=Host_SetState6 subsys=engine_core
extern "C" void Host_SetState6()
{
    g_nEng304StateSys = 6;
}

// @decomp va=0x1402562e0 symbol=CModelLoader_vfunc_15 status=cleaned name=CModelLoader::vfunc_15 subsys=engine_core
extern "C" void CModelLoader_vfunc_15(ModelLoaderD0ObjSys* self, void** pOut)
{
    *pOut = self->m_FieldD0;
}

// @decomp va=0x14025df20 symbol=CNetworkStringTable_vfunc_3 status=cleaned name=CNetworkStringTable::vfunc_3 subsys=engine_core
extern "C" void* CNetworkStringTable_vfunc_3(NetStrTableObjSys* self)
{
    return self->m_pSub48->V08();
}

// @decomp va=0x1402863e0 symbol=CVRenderView_vfunc_12 status=cleaned name=CVRenderView::vfunc_12 subsys=engine_core
extern "C" void CVRenderView_vfunc_12(void* /*self*/, void* a, int b)
{
    V_DrawWorldMeshesDepthOnly_Sys(a, b);
}

// @decomp va=0x1402913b0 symbol=CStaticPropMgr_vfunc_5 status=cleaned name=CStaticPropMgr::vfunc_5 subsys=engine_core
extern "C" void CStaticPropMgr_vfunc_5(StaticPropFlag6DSys* self)
{
    if (self->m_b6D)
        self->m_b6D = 0;
}

// @decomp va=0x14046d010 symbol=Tier1_Forward1CB0B0 status=cleaned name=Tier1_Forward1CB0B0 subsys=engine_core
extern "C" void* Tier1_Forward1CB0B0(void* /*self*/, void* a, void* b)
{
    return Helper_1CB0B0_Sys(a, b);
}

// @decomp va=0x14046fe90 symbol=ConVar_IsFlagSet status=cleaned name=ConVar::vfunc_2 subsys=engine_core
extern "C" bool ConVar_IsFlagSet(const ConVarParent08Sys* self, u32 flag)
{
    return (self->m_pData48->m_nFlags38 & flag) != 0;
}

// @decomp va=0x140470710 symbol=ConVar_vfunc_3 status=cleaned name=ConVar::vfunc_3 subsys=engine_core
extern "C" void* ConVar_vfunc_3(ConVarParent08Sys* self)
{
    return self->m_pParent08->V70();
}

// @decomp va=0x140470720 symbol=ConVar_ForwardParent78 status=cleaned name=ConVar::vfunc_2 subsys=engine_core
extern "C" void* ConVar_ForwardParent78(ConVarParent08Sys* self)
{
    return self->m_pParent08->V78();
}

// @decomp va=0x1401f8f90 symbol=Obj1F8_ZeroAndReturn status=cleaned name=Obj1F8_ZeroAndReturn subsys=engine_core
extern "C" u32* Obj1F8_ZeroAndReturn(u32* self)
{
    *self = 0;
    return self;
}

// @decomp va=0x140200080 symbol=CEngineClient_vfunc_374 status=cleaned name=CEngineClient::vfunc_374 subsys=engine_core
extern "C" void* CEngineClient_vfunc_374(void* /*self*/, int a, void* b)
{
    return Helper_34C200_Sys(a, b);
}

// @decomp va=0x140200490 symbol=CEngineClient_vfunc_391 status=cleaned name=CEngineClient::vfunc_391 subsys=engine_core
extern "C" void* CEngineClient_vfunc_391(void* /*self*/)
{
    return Helper_34C330_Sys(1);
}

// @decomp va=0x1402004a0 symbol=CEngineClient_vfunc_392 status=cleaned name=CEngineClient::vfunc_392 subsys=engine_core
extern "C" void* CEngineClient_vfunc_392(void* /*self*/)
{
    return Helper_34C460_Sys(1);
}

// @decomp va=0x1402004b0 symbol=CEngineClient_vfunc_393 status=cleaned name=CEngineClient::vfunc_393 subsys=engine_core
extern "C" void* CEngineClient_vfunc_393(void* /*self*/)
{
    return Helper_34C580_Sys(1);
}

// @decomp va=0x140200af0 symbol=CEngineClient_vfunc_424 status=cleaned name=CEngineClient::vfunc_424 subsys=engine_core
extern "C" void* CEngineClient_vfunc_424(void* /*self*/, int a, int b)
{
    return Helper_326F20_Sys(a, b);
}

// @decomp va=0x140200b00 symbol=CEngineClient_vfunc_425 status=cleaned name=CEngineClient::vfunc_425 subsys=engine_core
extern "C" void* CEngineClient_vfunc_425(void* /*self*/, int a, int b)
{
    return Helper_327230_Sys(a, b);
}

// @decomp va=0x140200c60 symbol=CEngineClient_vfunc_428 status=cleaned name=CEngineClient::vfunc_428 subsys=engine_core
extern "C" void* CEngineClient_vfunc_428(void* /*self*/, int a, void* b)
{
    return Helper_31C4B0_Sys(a, b);
}

// @decomp va=0x140256270 symbol=CModelLoader_vfunc_19 status=cleaned name=CModelLoader::vfunc_19 subsys=engine_core
extern "C" bool CModelLoader_vfunc_19(void* /*self*/, const ModelFlags114Sys* p)
{
    return (p->m_nFlags108 & 1) != 0;
}

// @decomp va=0x140269030 symbol=U16Ptr_CompareLess status=cleaned name=U16Ptr_CompareLess subsys=engine_core
extern "C" bool U16Ptr_CompareLess(const u16* a, const u16* b)
{
    return *a < *b;
}

// @decomp va=0x140281a90 symbol=SharedVFunc_281a90 status=cleaned name=shared_vfunc_281a90 subsys=engine_core
extern "C" void* SharedVFunc_281a90(IVFunc938Sys* self)
{
    return self->V938();
}

// @decomp va=0x140297990 symbol=CEngine_vfunc_8 status=cleaned name=CEngine::vfunc_8 subsys=engine_core
extern "C" float CEngine_vfunc_8(const EngineTimeObjSys* self)
{
    return _mm_cvtss_f32(_mm_cvtpd_ps(_mm_load_sd(&self->m_d10)));
}

// @decomp va=0x14029c730 symbol=Range38_HasRoom status=cleaned name=Range38_HasRoom subsys=engine_core
extern "C" bool Range38_HasRoom(const Range38ObjSys* self)
{
    return self->m_nCur38 < self->m_nMax3C;
}

// @decomp va=0x1401f68d0 symbol=CDataCacheSection_vfunc_13 status=cleaned name=CDataCacheSection::vfunc_13 subsys=engine_core
extern "C" void* CDataCacheSection_vfunc_13(DataCacheSecObjSys* self)
{
    return Helper_4715D0_Sys(self->m_pSub08);
}

// @decomp va=0x140201530 symbol=CEngineClient_vfunc_4 status=cleaned name=CEngineClient::vfunc_4 subsys=engine_core
extern "C" float CEngineClient_vfunc_4(void* /*self*/)
{
    return g_flEng4Sys;
}

// @decomp va=0x1402028d0 symbol=CEngineClient_vfunc_52 status=cleaned name=CEngineClient::vfunc_52 subsys=engine_core
extern "C" float CEngineClient_vfunc_52(void* /*self*/)
{
    return g_flEng52Sys;
}

// @decomp va=0x1402028f0 symbol=CEngineClient_vfunc_316 status=cleaned name=CEngineClient::vfunc_316 subsys=engine_core
extern "C" float CEngineClient_vfunc_316(void* /*self*/)
{
    return g_flEng316Sys;
}

// @decomp va=0x1402047f0 symbol=CEngineClient_vfunc_218 status=cleaned name=CEngineClient::vfunc_218 subsys=engine_core
extern "C" void CEngineClient_vfunc_218(void* /*self*/, float val)
{
    g_flEng218Sys = val;
}

// @decomp va=0x140204800 symbol=CEngineClient_vfunc_219 status=cleaned name=CEngineClient::vfunc_219 subsys=engine_core
extern "C" void CEngineClient_vfunc_219(void* /*self*/, float val)
{
    g_flEng219Sys = val;
}

// @decomp va=0x140205450 symbol=CEngineClient_vfunc_291 status=cleaned name=CEngineClient::vfunc_291 subsys=engine_core
extern "C" void CEngineClient_vfunc_291(void* /*self*/, float val)
{
    g_flEng291Sys = val;
}

// @decomp va=0x1402055d0 symbol=CEngineClient_vfunc_300 status=cleaned name=CEngineClient::vfunc_300 subsys=engine_core
extern "C" float CEngineClient_vfunc_300(void* /*self*/)
{
    return g_flEng300Sys;
}

// @decomp va=0x14025cea0 symbol=CNetworkStringTable_vfunc_28 status=cleaned name=CNetworkStringTable::vfunc_28 subsys=engine_core
extern "C" void CNetworkStringTable_vfunc_28(NetStrTableObjSys* self, void* p40, void* p38)
{
    self->m_p38 = p38;
    self->m_p40 = p40;
}

// @decomp va=0x140282c80 symbol=CEngineVGui_vfunc_18 status=cleaned name=CEngineVGui::vfunc_18 subsys=engine_core
extern "C" bool CEngineVGui_vfunc_18(const CEngineVGuiObjSys* self)
{
    return self->m_pField48 != nullptr;
}

// @decomp va=0x14046feb0 symbol=CEmptyConVar_vfunc_7 status=cleaned name=CEmptyConVar::vfunc_7 subsys=engine_core
extern "C" void* CEmptyConVar_vfunc_7(const ConVarParent08Sys* self)
{
    return self->m_pData48->m_p20;
}

// @decomp va=0x14046ff60 symbol=CEmptyConVar_vfunc_10 status=cleaned name=CEmptyConVar::vfunc_10 subsys=engine_core
extern "C" u8 CEmptyConVar_vfunc_10(const ConVarParent08Sys* self)
{
    return self->m_pData48->m_b10;
}

// @decomp va=0x14046ff70 symbol=ConVar_vfunc_6 status=cleaned name=ConVar::vfunc_6 subsys=engine_core
extern "C" void* ConVar_vfunc_6(const ConVarParent08Sys* self)
{
    return self->m_pData48->m_p18;
}

// @decomp va=0x14046ff80 symbol=ConVar_vfunc_5 status=cleaned name=ConVar::vfunc_5 subsys=engine_core
extern "C" void* ConVar_vfunc_5(const ConVarParent08Sys* self)
{
    return reinterpret_cast<const ConVarParentDataSys*>(self->m_pParent08)->m_p18;
}

// @decomp va=0x1401dbca0 symbol=BSP_GetStaticObj1DB status=cleaned name=BSP_GetStaticObj1DB subsys=engine_core
extern "C" void* BSP_GetStaticObj1DB()
{
    return g_Obj1DBSys;
}

// @decomp va=0x1401e0720 symbol=CBSPPack_vfunc_1 status=cleaned name=CBSPPack::vfunc_1 subsys=engine_core
extern "C" void* CBSPPack_vfunc_1(void* /*self*/, void* a)
{
    return Helper_1DED60_Sys(a);
}

// @decomp va=0x1401e0850 symbol=U32_CopyReturn status=cleaned name=U32_CopyReturn subsys=engine_core
extern "C" u32* U32_CopyReturn(u32* dst, const u32* src)
{
    *dst = *src;
    return dst;
}

// @decomp va=0x1401e3c10 symbol=CMDLCache_vfunc_54 status=cleaned name=CMDLCache::vfunc_54 subsys=engine_core
extern "C" void* CMDLCache_vfunc_54(MDLCacheObjSys* self)
{
    return self->m_FieldB8;
}

// @decomp va=0x1401e5080 symbol=SharedVFunc_1e5080 status=cleaned name=shared_vfunc_1e5080 subsys=engine_core
extern "C" void SharedVFunc_1e5080(MDLCacheObjSys* self, void* p)
{
    self->m_pB0 = p;
}

// @decomp va=0x1401e6610 symbol=CMDLCache_vfunc_26 status=cleaned name=CMDLCache::vfunc_26 subsys=engine_core
extern "C" void* CMDLCache_vfunc_26(void* /*self*/, void* a)
{
    return Helper_A8CBF0_Sys(a);
}

// @decomp va=0x1401e9d60 symbol=Obj1E9_ClearField18 status=cleaned name=Obj1E9_ClearField18 subsys=engine_core
extern "C" void Obj1E9_ClearField18(Zero18ObjSys* self)
{
    self->m_n18 = 0;
}

// @decomp va=0x1401eaf40 symbol=Math_MinU32 status=cleaned name=Math_MinU32 subsys=engine_core
extern "C" u32 Math_MinU32(u32 a, u32 b)
{
    return (a < b) ? a : b;
}

// @decomp va=0x1401f0a30 symbol=Helper_Forward1F0620 status=cleaned name=Helper_Forward1F0620 subsys=engine_core
extern "C" void* Helper_Forward1F0620(void* a)
{
    return Helper_1F0620_Sys(a, a);
}

// @decomp va=0x1401f8fa0 symbol=Math_MaxI32 status=cleaned name=Math_MaxI32 subsys=engine_core
extern "C" int Math_MaxI32(int a, int b)
{
    return (a < b) ? b : a;
}

// @decomp va=0x1401fb130 symbol=NET_SetConVar_vfunc_9 status=cleaned name=NET_SetConVar::vfunc_9 subsys=engine_core
extern "C" const char* NET_SetConVar_vfunc_9(void* /*self*/)
{
    return "net_SetConVar";
}

// @decomp va=0x1401fb350 symbol=CLC_ClaimClientSidePickup_vfunc_9 status=cleaned name=CLC_ClaimClientSidePickup::vfunc_9 subsys=engine_core
extern "C" const char* CLC_ClaimClientSidePickup_vfunc_9(void* /*self*/)
{
    return "clc_ClaimClientSidePickup";
}

// @decomp va=0x1401fb3f0 symbol=CLC_ClientSayText_vfunc_9 status=cleaned name=CLC_ClientSayText::vfunc_9 subsys=engine_core
extern "C" const char* CLC_ClientSayText_vfunc_9(void* /*self*/)
{
    return "clc_ClientSayText";
}

// @decomp va=0x1401fd8c0 symbol=Sys_GetPtr1FD8C status=cleaned name=Sys_GetPtr1FD8C subsys=engine_core
extern "C" void* Sys_GetPtr1FD8C()
{
    return g_pEng1FD8CSys;
}

// @decomp va=0x1401fd8d0 symbol=Sys_GetPtr1FD8D status=cleaned name=Sys_GetPtr1FD8D subsys=engine_core
extern "C" void* Sys_GetPtr1FD8D()
{
    return g_pEng1FD8DSys;
}

// @decomp va=0x1401fd8e0 symbol=Sys_GetPtr1FD8E status=cleaned name=Sys_GetPtr1FD8E subsys=engine_core
extern "C" void* Sys_GetPtr1FD8E()
{
    return g_pEng1FD8ESys;
}

// @decomp va=0x1401fd8f0 symbol=Sys_GetPtr1FD8F status=cleaned name=Sys_GetPtr1FD8F subsys=engine_core
extern "C" void* Sys_GetPtr1FD8F()
{
    return g_pEng1FD8FSys;
}

// @decomp va=0x1401fe380 symbol=CEngineClient_vfunc_72 status=cleaned name=CEngineClient::vfunc_72 subsys=engine_core
extern "C" void* CEngineClient_vfunc_72(void* /*self*/, void* a)
{
    return Helper_279C20_Sys(a);
}

// @decomp va=0x1401fe3b0 symbol=CEngineClient_vfunc_74 status=cleaned name=CEngineClient::vfunc_74 subsys=engine_core
extern "C" void* CEngineClient_vfunc_74(void* /*self*/, void* a)
{
    return Helper_279960_Sys(a);
}

// @decomp va=0x1401fe3c0 symbol=CEngineClient_vfunc_75 status=cleaned name=CEngineClient::vfunc_75 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_75(void* /*self*/)
{
    return g_bEng75Sys;
}

// @decomp va=0x1401fe3d0 symbol=CEngineClient_vfunc_76 status=cleaned name=CEngineClient::vfunc_76 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_76(void* /*self*/)
{
    return g_bEng76Sys;
}

// @decomp va=0x1401fe3e0 symbol=CEngineClient_vfunc_77 status=cleaned name=CEngineClient::vfunc_77 subsys=engine_core
extern "C" void* CEngineClient_vfunc_77(void* /*self*/)
{
    return g_pEng77Sys;
}

// @decomp va=0x1401fe420 symbol=CEngineClient_vfunc_80 status=cleaned name=CEngineClient::vfunc_80 subsys=engine_core
extern "C" void* CEngineClient_vfunc_80(void* /*self*/, void* a)
{
    return SetupGamemode_Sys(a);
}

// @decomp va=0x1401fe5a0 symbol=CEngineClient_vfunc_89 status=cleaned name=CEngineClient::vfunc_89 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_89(void* /*self*/)
{
    return g_bEng89Sys;
}

// @decomp va=0x1401fe5b0 symbol=CEngineClient_vfunc_90 status=cleaned name=CEngineClient::vfunc_90 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_90(void* /*self*/)
{
    return g_bEng90Sys;
}

// @decomp va=0x1401fe5c0 symbol=CEngineClient_vfunc_91 status=cleaned name=CEngineClient::vfunc_91 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_91(void* /*self*/)
{
    return g_bEng91Sys;
}

// @decomp va=0x1401fe5d0 symbol=CEngineClient_vfunc_92 status=cleaned name=CEngineClient::vfunc_92 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_92(void* /*self*/)
{
    return g_bEng92Sys;
}

// @decomp va=0x1401fe8d0 symbol=CEngineClient_vfunc_109 status=cleaned name=CEngineClient::vfunc_109 subsys=engine_core
extern "C" void* CEngineClient_vfunc_109(void* /*self*/, void* a)
{
    return Helper_247630_Sys(a);
}

// @decomp va=0x1401ffcb0 symbol=CEngineClient_vfunc_360 status=cleaned name=CEngineClient::vfunc_360 subsys=engine_core
extern "C" void* CEngineClient_vfunc_360(void* /*self*/, void* a)
{
    return Helper_361D50_Sys(a);
}

// @decomp va=0x1401ffcd0 symbol=CEngineClient_vfunc_362 status=cleaned name=CEngineClient::vfunc_362 subsys=engine_core
extern "C" void* CEngineClient_vfunc_362(void* /*self*/, void* a)
{
    return Helper_361F10_Sys(a);
}

// @decomp va=0x140200020 symbol=CEngineClient_vfunc_372 status=cleaned name=CEngineClient::vfunc_372 subsys=engine_core
extern "C" void* CEngineClient_vfunc_372(void* /*self*/)
{
    return g_ObjEng372Sys;
}

// @decomp va=0x140200520 symbol=CEngineClient_vfunc_383 status=cleaned name=CEngineClient::vfunc_383 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_383(void* /*self*/)
{
    return g_bEng383Sys;
}

// @decomp va=0x1402007e0 symbol=CEngineClient_vfunc_401 status=cleaned name=CEngineClient::vfunc_401 subsys=engine_core
extern "C" void* CEngineClient_vfunc_401(void* /*self*/)
{
    return g_ObjEng401Sys;
}

// @decomp va=0x140200c10 symbol=CEngineClient_vfunc_416 status=cleaned name=CEngineClient::vfunc_416 subsys=engine_core
extern "C" void* CEngineClient_vfunc_416(void* /*self*/)
{
    return g_ObjEng416Sys;
}

// @decomp va=0x140200c70 symbol=CEngineClient_vfunc_429 status=cleaned name=CEngineClient::vfunc_429 subsys=engine_core
extern "C" void* CEngineClient_vfunc_429(void* /*self*/, void* a)
{
    return Helper_31FB00_Sys(a);
}

// @decomp va=0x140200c80 symbol=CEngineClient_vfunc_430 status=cleaned name=CEngineClient::vfunc_430 subsys=engine_core
extern "C" void* CEngineClient_vfunc_430(void* /*self*/, void* a)
{
    return Helper_325E40_Sys(a);
}

// @decomp va=0x140201460 symbol=CEngineClient_vfunc_460 status=cleaned name=CEngineClient::vfunc_460 subsys=engine_core
extern "C" void* CEngineClient_vfunc_460(void* /*self*/, void* a)
{
    return Helper_270E70_Sys(a);
}

// @decomp va=0x140201480 symbol=CEngineClient_vfunc_462 status=cleaned name=CEngineClient::vfunc_462 subsys=engine_core
extern "C" void* CEngineClient_vfunc_462(void* /*self*/)
{
    return g_ObjEng462Sys;
}

// @decomp va=0x140201920 symbol=CEngineClient_vfunc_5 status=cleaned name=CEngineClient::vfunc_5 subsys=engine_core
extern "C" void CEngineClient_vfunc_5(void* /*self*/, void* p)
{
    g_pEng5Sys = p;
}

// @decomp va=0x140202500 symbol=CEngineClient_vfunc_26 status=cleaned name=CEngineClient::vfunc_26 subsys=engine_core
extern "C" void* CEngineClient_vfunc_26(void* /*self*/, void* a)
{
    return Helper_2817C0_Sys(a);
}

// @decomp va=0x140202750 symbol=CEngineClient_vfunc_31 status=cleaned name=CEngineClient::vfunc_31 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_31(void* /*self*/)
{
    return g_bEng31Sys;
}

// @decomp va=0x140204440 symbol=CEngineClient_vfunc_314 status=cleaned name=CEngineClient::vfunc_314 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_314(void* /*self*/)
{
    return g_bEng314Sys;
}

// @decomp va=0x140204450 symbol=CEngineClient_vfunc_199 status=cleaned name=CEngineClient::vfunc_199 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_199(void* /*self*/)
{
    return g_bEng199Sys;
}

// @decomp va=0x140204530 symbol=CEngineClient_vfunc_204 status=cleaned name=CEngineClient::vfunc_204 subsys=engine_core
extern "C" void* CEngineClient_vfunc_204(void* /*self*/)
{
    return g_ObjEng204Sys;
}

// @decomp va=0x1402047b0 symbol=CEngineClient_vfunc_214 status=cleaned name=CEngineClient::vfunc_214 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_214(void* /*self*/)
{
    return g_bEng214Sys;
}

// @decomp va=0x1402047c0 symbol=CEngineClient_vfunc_259 status=cleaned name=CEngineClient::vfunc_259 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_259(void* /*self*/)
{
    return g_bEng259Sys;
}

// @decomp va=0x140204810 symbol=CEngineClient_vfunc_220 status=cleaned name=CEngineClient::vfunc_220 subsys=engine_core
extern "C" void* CEngineClient_vfunc_220(void* /*self*/)
{
    return g_ObjEng220Sys;
}

// @decomp va=0x140204840 symbol=CEngineClient_vfunc_221 status=cleaned name=CEngineClient::vfunc_221 subsys=engine_core
extern "C" void* CEngineClient_vfunc_221(void* /*self*/)
{
    return g_ObjEng221Sys;
}

// @decomp va=0x140204e80 symbol=CIVDebugOverlay_vfunc_32 status=cleaned name=CIVDebugOverlay::vfunc_32 subsys=engine_core
extern "C" u8 CIVDebugOverlay_vfunc_32(void* /*self*/)
{
    return g_bDebug32Sys;
}

// @decomp va=0x140204eb0 symbol=CEngineClient_vfunc_251 status=cleaned name=CEngineClient::vfunc_251 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_251(void* /*self*/)
{
    return g_bEng251Sys;
}

// @decomp va=0x140204ef0 symbol=CEngineClient_vfunc_253 status=cleaned name=CEngineClient::vfunc_253 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_253(void* /*self*/)
{
    return g_bEng253Sys;
}

// @decomp va=0x140204f00 symbol=CEngineClient_vfunc_254 status=cleaned name=CEngineClient::vfunc_254 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_254(void* /*self*/)
{
    return g_bEng254Sys;
}

// @decomp va=0x140204f10 symbol=CEngineClient_vfunc_255 status=cleaned name=CEngineClient::vfunc_255 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_255(void* /*self*/)
{
    return g_bEng255Sys;
}

// @decomp va=0x140204f20 symbol=CEngineClient_vfunc_256 status=cleaned name=CEngineClient::vfunc_256 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_256(void* /*self*/)
{
    return g_bEng256Sys;
}

// @decomp va=0x140205460 symbol=CEngineClient_vfunc_292 status=cleaned name=CEngineClient::vfunc_292 subsys=engine_core
extern "C" void CEngineClient_vfunc_292(void* /*self*/, void* p)
{
    g_pEng292Sys = p;
}

// @decomp va=0x140205470 symbol=CEngineClient_vfunc_293 status=cleaned name=CEngineClient::vfunc_293 subsys=engine_core
extern "C" void* CEngineClient_vfunc_293(void* /*self*/)
{
    return g_pEng292Sys;
}

// @decomp va=0x140205530 symbol=CEngineClient_vfunc_296 status=cleaned name=CEngineClient::vfunc_296 subsys=engine_core
extern "C" void CEngineClient_vfunc_296(void* /*self*/)
{
    g_bEng296Sys = 1;
}

// @decomp va=0x140205540 symbol=CEngineClient_vfunc_290 status=cleaned name=CEngineClient::vfunc_290 subsys=engine_core
extern "C" u8 CEngineClient_vfunc_290(void* /*self*/)
{
    return g_bEng290Sys;
}

// @decomp va=0x140206820 symbol=I32Ptr_CompareLess status=cleaned name=I32Ptr_CompareLess subsys=engine_core
extern "C" bool I32Ptr_CompareLess(const int* a, const int* b)
{
    return *a < *b;
}

// @decomp va=0x140209210 symbol=CIVDebugOverlay_vfunc_15 status=cleaned name=CIVDebugOverlay::vfunc_15 subsys=engine_core
extern "C" void* CIVDebugOverlay_vfunc_15(void* /*self*/)
{
    return g_pDebug15Sys;
}

// @decomp va=0x140211bb0 symbol=CvarQuery_GetGlobalObj status=cleaned name=CvarQuery_GetGlobalObj subsys=engine_core
extern "C" void* CvarQuery_GetGlobalObj()
{
    return g_Obj211BSys;
}

// @decomp va=0x140213cc0 symbol=Helper_Forward212ED0 status=cleaned name=Helper_Forward212ED0 subsys=engine_core
extern "C" void* Helper_Forward212ED0(void* a)
{
    return Helper_212ED0_Sys(a, a);
}

// @decomp va=0x140213fb0 symbol=Helper_Forward2137C0 status=cleaned name=Helper_Forward2137C0 subsys=engine_core
extern "C" void* Helper_Forward2137C0(void* a)
{
    return Helper_2137C0_Sys(a, a);
}

// @decomp va=0x140216d70 symbol=SendProp_NameFloat status=cleaned name=SendProp_NameFloat subsys=engine_core
extern "C" const char* SendProp_NameFloat()
{
    return "DPT_Float";
}

// @decomp va=0x1402180f0 symbol=SendProp_NameDataTable status=cleaned name=SendProp_NameDataTable subsys=engine_core
extern "C" const char* SendProp_NameDataTable()
{
    return "DPT_DataTable";
}

// @decomp va=0x140218a30 symbol=SendProp_NameTicks status=cleaned name=SendProp_NameTicks subsys=engine_core
extern "C" const char* SendProp_NameTicks()
{
    return "DPT_Ticks";
}

// @decomp va=0x140218ed0 symbol=SendProp_NameTime status=cleaned name=SendProp_NameTime subsys=engine_core
extern "C" const char* SendProp_NameTime()
{
    return "DPT_Time";
}

// @decomp va=0x14021def0 symbol=CEngineTraceServer_vfunc_21 status=cleaned name=CEngineTraceServer::vfunc_21 subsys=engine_core
extern "C" void* CEngineTraceServer_vfunc_21(void* /*self*/)
{
    return g_ObjTrace21Sys;
}

// @decomp va=0x1402297a0 symbol=CLC_VoiceData_vfunc_9 status=cleaned name=CLC_VoiceData::vfunc_9 subsys=engine_core
extern "C" const char* CLC_VoiceData_vfunc_9(void* /*self*/)
{
    return "clc_VoiceData";
}

// @decomp va=0x140229830 symbol=SVC_UpdateStringTable_vfunc_9 status=cleaned name=SVC_UpdateStringTable::vfunc_9 subsys=engine_core
extern "C" const char* SVC_UpdateStringTable_vfunc_9(void* /*self*/)
{
    return "svc_UpdateStringTable";
}

// @decomp va=0x1402430e0 symbol=ModelRender_GetStaticObj status=cleaned name=ModelRender_GetStaticObj subsys=engine_core
extern "C" void* ModelRender_GetStaticObj()
{
    return g_Obj2430ESys;
}

// @decomp va=0x1402437f0 symbol=CModelRender_vfunc_13 status=cleaned name=CModelRender::vfunc_13 subsys=engine_core
extern "C" bool CModelRender_vfunc_13(void* /*self*/, const ModelFlags114Sys* p)
{
    return p->m_b12 != 0;
}

// @decomp va=0x14024b420 symbol=MatSys_SetFlag24B status=cleaned name=MatSys_SetFlag24B subsys=engine_core
extern "C" void MatSys_SetFlag24B()
{
    g_bFlag24BSys = 1;
}

// @decomp va=0x14024bff0 symbol=U32Ptr_CompareLess status=cleaned name=U32Ptr_CompareLess subsys=engine_core
extern "C" bool U32Ptr_CompareLess(const u32* a, const u32* b)
{
    return *a < *b;
}

// @decomp va=0x140254370 symbol=CModelLoader_vfunc_10 status=cleaned name=CModelLoader::vfunc_10 subsys=engine_core
extern "C" void CModelLoader_vfunc_10(void* /*self*/, ModelFlags114Sys* p)
{
    p->m_nFlags108 &= ~2u;
}

// @decomp va=0x140256280 symbol=CModelInfoClient_vfunc_29 status=cleaned name=CModelInfoClient::vfunc_29 subsys=engine_core
extern "C" void* CModelInfoClient_vfunc_29(void* /*self*/, const ModelFlags114Sys* p)
{
    return p->m_pField158;
}

// @decomp va=0x14025c590 symbol=CNetworkStringTable_vfunc_23 status=cleaned name=CNetworkStringTable::vfunc_23 subsys=engine_core
extern "C" void CNetworkStringTable_vfunc_23(NetStrTableObjSys* self, bool bVal)
{
    self->m_bFlags28 = (self->m_bFlags28 & 0xFEu) | static_cast<u8>(bVal);
}

// @decomp va=0x140270580 symbol=CLC_PINTelemetryData_vfunc_9 status=cleaned name=CLC_PINTelemetryData::vfunc_9 subsys=engine_core
extern "C" const char* CLC_PINTelemetryData_vfunc_9(void* /*self*/)
{
    return "clc_PINTelemetryData";
}

// @decomp va=0x140270630 symbol=SVC_PlaylistOverrides_vfunc_9 status=cleaned name=SVC_PlaylistOverrides::vfunc_9 subsys=engine_core
extern "C" const char* SVC_PlaylistOverrides_vfunc_9(void* /*self*/)
{
    return "svc_PlaylistOverrides";
}

// @decomp va=0x14027ec40 symbol=Sys_GetPtr27EC4 status=cleaned name=Sys_GetPtr27EC4 subsys=engine_core
extern "C" void* Sys_GetPtr27EC4()
{
    return g_p27EC4Sys;
}

// @decomp va=0x1402819f0 symbol=VGui_GetNamePanel status=cleaned name=VGui_GetNamePanel subsys=engine_core
extern "C" const char* VGui_GetNamePanel()
{
    return "Panel";
}

// @decomp va=0x140281ba0 symbol=VGui_GetNameCheckButton status=cleaned name=VGui_GetNameCheckButton subsys=engine_core
extern "C" const char* VGui_GetNameCheckButton()
{
    return "CheckButton";
}

// @decomp va=0x140281bb0 symbol=SharedVFunc_281bb0 status=cleaned name=shared_vfunc_281bb0 subsys=engine_core
extern "C" u8 SharedVFunc_281bb0(const PanelFlag474Sys* self)
{
    return self->m_b474;
}

// @decomp va=0x140281cc0 symbol=VGui_GetNameEditablePanel status=cleaned name=VGui_GetNameEditablePanel subsys=engine_core
extern "C" const char* VGui_GetNameEditablePanel()
{
    return "EditablePanel";
}

// @decomp va=0x140281fa0 symbol=CEngineVGui_vfunc_31 status=cleaned name=CEngineVGui::vfunc_31 subsys=engine_core
extern "C" void CEngineVGui_vfunc_31(CEngineVGuiObjSys* self)
{
    self->m_bFlagA0 = 1;
}

// @decomp va=0x1402820d0 symbol=InternalContextBase_vfunc_2 status=cleaned name=Concurrency::details::InternalContextBase::vfunc_2 subsys=engine_core
extern "C" void* InternalContextBase_vfunc_2(const InternalCtx100Sys* self)
{
    return self->m_p100;
}

// @decomp va=0x1402869e0 symbol=CVRenderView_vfunc_20 status=cleaned name=CVRenderView::vfunc_20 subsys=engine_core
extern "C" void CVRenderView_vfunc_20(void* /*self*/, void* p)
{
    g_pRenderView20Sys = p;
}

// @decomp va=0x140286cf0 symbol=VGui_GetNameDrawTreeFrame status=cleaned name=VGui_GetNameDrawTreeFrame subsys=engine_core
extern "C" const char* VGui_GetNameDrawTreeFrame()
{
    return "CDrawTreeFrame";
}

// @decomp va=0x1402a19f0 symbol=SVC_Sounds_vfunc_9 status=cleaned name=SVC_Sounds::vfunc_9 subsys=engine_core
extern "C" const char* SVC_Sounds_vfunc_9(void* /*self*/)
{
    return "svc_Sounds";
}

// @decomp va=0x1402a2ae0 symbol=Sound_ClearFlag2A2A status=cleaned name=Sound_ClearFlag2A2A subsys=engine_core
extern "C" void Sound_ClearFlag2A2A()
{
    g_b2A2ASys = 0;
}

// @decomp va=0x1402a3550 symbol=Sound_GetFlag2A35 status=cleaned name=Sound_GetFlag2A35 subsys=engine_core
extern "C" u8 Sound_GetFlag2A35()
{
    return g_b2A35Sys;
}

// @decomp va=0x1402a5360 symbol=Sound_GetStaticObj2A53 status=cleaned name=Sound_GetStaticObj2A53 subsys=engine_core
extern "C" void* Sound_GetStaticObj2A53()
{
    return g_Obj2A53Sys;
}

// @decomp va=0x1402a7c50 symbol=NET_MTXUserMsg_vfunc_9 status=cleaned name=NET_MTXUserMsg::vfunc_9 subsys=engine_core
extern "C" const char* NET_MTXUserMsg_vfunc_9(void* /*self*/)
{
    return "net_MTXUserMsg";
}

// @decomp va=0x1404573b0 symbol=CStudioRenderContext_vfunc_39 status=cleaned name=CStudioRenderContext::vfunc_39 subsys=engine_core
extern "C" void CStudioRenderContext_vfunc_39(void* /*self*/, void* p)
{
    g_pStudio39Sys = p;
}

// @decomp va=0x1404573c0 symbol=CStudioRenderContext_vfunc_40 status=cleaned name=CStudioRenderContext::vfunc_40 subsys=engine_core
extern "C" void CStudioRenderContext_vfunc_40(void* /*self*/, void* p)
{
    g_pStudio40Sys = p;
}

// @decomp va=0x140462920 symbol=CStdMemAlloc_vfunc_31 status=cleaned name=CStdMemAlloc::vfunc_31 subsys=engine_core
extern "C" void* CStdMemAlloc_vfunc_31(const StdMemAlloc21B0Sys* self)
{
    return self->m_pField21B8;
}

// @decomp va=0x14046fea0 symbol=CEmptyConVar_vfunc_5 status=cleaned name=CEmptyConVar::vfunc_5 subsys=engine_core
extern "C" u32 CEmptyConVar_vfunc_5(const ConVarParent08Sys* self)
{
    return self->m_pData48->m_nFlags38;
}

// @decomp va=0x14046ff50 symbol=CEmptyConVar_vfunc_3 status=cleaned name=CEmptyConVar::vfunc_3 subsys=engine_core
extern "C" void CEmptyConVar_vfunc_3(ConVarParent08Sys* self, u32 flag)
{
    self->m_pData48->m_nFlags38 |= flag;
}

// @decomp va=0x140472c60 symbol=Tier1_GetStaticObj472C status=cleaned name=Tier1_GetStaticObj472C subsys=engine_core
extern "C" void* Tier1_GetStaticObj472C()
{
    return g_Obj472CSys;
}

// @decomp va=0x1401fe2a0 symbol=CEngineClient_vfunc_66 status=cleaned name=CEngineClient::vfunc_66 subsys=engine_core
extern "C" int CEngineClient_vfunc_66(void* /*self*/)
{
    return g_nEng66Sys;
}

// @decomp va=0x1401fe2b0 symbol=CEngineClient_vfunc_67 status=cleaned name=CEngineClient::vfunc_67 subsys=engine_core
extern "C" void* CEngineClient_vfunc_67(void* /*self*/, int a)
{
    return Helper_278100_Sys(a);
}

// @decomp va=0x1401ff2d0 symbol=CEngineClient_vfunc_187 status=cleaned name=CEngineClient::vfunc_187 subsys=engine_core
extern "C" int CEngineClient_vfunc_187(void* /*self*/)
{
    return g_nEng187Sys;
}

// @decomp va=0x1401ff310 symbol=CEngineClient_vfunc_325 status=cleaned name=CEngineClient::vfunc_325 subsys=engine_core
extern "C" void CEngineClient_vfunc_325(void* /*self*/)
{
    ++g_nEng325Sys;
}

// @decomp va=0x1401ff320 symbol=CEngineClient_vfunc_326 status=cleaned name=CEngineClient::vfunc_326 subsys=engine_core
extern "C" void CEngineClient_vfunc_326(void* /*self*/)
{
    --g_nEng325Sys;
}

// @decomp va=0x1401ff530 symbol=CEngineClient_vfunc_331 status=cleaned name=CEngineClient::vfunc_331 subsys=engine_core
extern "C" void CEngineClient_vfunc_331(void* /*self*/, u8 val)
{
    g_bEng331Sys = val;
}

// @decomp va=0x1401ff770 symbol=CEngineClient_vfunc_344 status=cleaned name=CEngineClient::vfunc_344 subsys=engine_core
extern "C" void* CEngineClient_vfunc_344(void* /*self*/, int a)
{
    return Helper_362440_Sys(a);
}

// @decomp va=0x140200070 symbol=CEngineClient_vfunc_373 status=cleaned name=CEngineClient::vfunc_373 subsys=engine_core
extern "C" int CEngineClient_vfunc_373(void* /*self*/)
{
    return g_nEng373Sys;
}

// @decomp va=0x140200390 symbol=CEngineClient_vfunc_386 status=cleaned name=CEngineClient::vfunc_386 subsys=engine_core
extern "C" void* CEngineClient_vfunc_386(void* /*self*/)
{
    return Helper_34C330_Sys(0);
}

// @decomp va=0x1402003a0 symbol=CEngineClient_vfunc_387 status=cleaned name=CEngineClient::vfunc_387 subsys=engine_core
extern "C" void* CEngineClient_vfunc_387(void* /*self*/)
{
    return Helper_34C460_Sys(0);
}

// @decomp va=0x1402003b0 symbol=CEngineClient_vfunc_388 status=cleaned name=CEngineClient::vfunc_388 subsys=engine_core
extern "C" void* CEngineClient_vfunc_388(void* /*self*/)
{
    return Helper_34C580_Sys(0);
}

// @decomp va=0x140200550 symbol=CEngineClient_vfunc_395 status=cleaned name=CEngineClient::vfunc_395 subsys=engine_core
extern "C" int CEngineClient_vfunc_395(void* /*self*/)
{
    return g_nEng395Sys;
}

// @decomp va=0x140200990 symbol=CEngineClient_vfunc_419 status=cleaned name=CEngineClient::vfunc_419 subsys=engine_core
extern "C" void* CEngineClient_vfunc_419(void* /*self*/, int a)
{
    return Helper_326610_Sys(a);
}

// @decomp va=0x140200a30 symbol=CEngineClient_vfunc_420 status=cleaned name=CEngineClient::vfunc_420 subsys=engine_core
extern "C" void* CEngineClient_vfunc_420(void* /*self*/, int a)
{
    return Helper_326940_Sys(a);
}

// @decomp va=0x140201030 symbol=CEngineClient_vfunc_442 status=cleaned name=CEngineClient::vfunc_442 subsys=engine_core
extern "C" void* CEngineClient_vfunc_442(void* /*self*/)
{
    return Helper_31D460_Sys(0);
}

// @decomp va=0x1402019b0 symbol=CEngineClient_vfunc_8 status=cleaned name=CEngineClient::vfunc_8 subsys=engine_core
extern "C" void CEngineClient_vfunc_8(void* /*self*/, int val)
{
    g_nEng8Sys = val;
}

// @decomp va=0x1402019c0 symbol=CEngineClient_vfunc_9 status=cleaned name=CEngineClient::vfunc_9 subsys=engine_core
extern "C" int CEngineClient_vfunc_9(void* /*self*/)
{
    return g_nEng8Sys;
}

// @decomp va=0x140201ff0 symbol=CEngineClient_vfunc_272 status=cleaned name=CEngineClient::vfunc_272 subsys=engine_core
extern "C" void CEngineClient_vfunc_272(void* /*self*/, u8 val)
{
    g_bEng272Sys = val;
}

// @decomp va=0x140202000 symbol=CEngineClient_vfunc_273 status=cleaned name=CEngineClient::vfunc_273 subsys=engine_core
extern "C" void CEngineClient_vfunc_273(void* /*self*/, u8 val)
{
    g_bEng273Sys = val;
}

// @decomp va=0x1402028e0 symbol=CEngineClient_vfunc_315 status=cleaned name=CEngineClient::vfunc_315 subsys=engine_core
extern "C" int CEngineClient_vfunc_315(void* /*self*/)
{
    return g_nEng315Sys;
}

// @decomp va=0x1402042b0 symbol=CEngineClient_vfunc_62 status=cleaned name=CEngineClient::vfunc_62 subsys=engine_core
extern "C" int CEngineClient_vfunc_62(void* /*self*/)
{
    return g_nEng62Sys;
}

// @decomp va=0x140204430 symbol=CEngineClient_vfunc_201 status=cleaned name=CEngineClient::vfunc_201 subsys=engine_core
extern "C" int CEngineClient_vfunc_201(void* /*self*/)
{
    return g_nEng201Sys;
}

// @decomp va=0x1402047a0 symbol=CEngineClient_vfunc_213 status=cleaned name=CEngineClient::vfunc_213 subsys=engine_core
extern "C" void CEngineClient_vfunc_213(void* /*self*/, u8 val)
{
    g_bEng214Sys = val;
}

// @decomp va=0x140205550 symbol=CEngineClient_vfunc_297 status=cleaned name=CEngineClient::vfunc_297 subsys=engine_core
extern "C" void* CEngineClient_vfunc_297(void* /*self*/)
{
    return Helper_2C1030_Sys(0);
}

// @decomp va=0x140229a80 symbol=CNetworkStringTable_vfunc_29 status=cleaned name=CNetworkStringTable::vfunc_29 subsys=engine_core
extern "C" bool CNetworkStringTable_vfunc_29(const NetStrTableObjSys* self)
{
    return (self->m_bFlags28 & 1) != 0;
}

// @decomp va=0x14023d120 symbol=Host_DispatchZero23D status=cleaned name=Host_DispatchZero23D subsys=engine_core
extern "C" void* Host_DispatchZero23D()
{
    return Helper_23D010_Sys(0);
}

// @decomp va=0x14025b080 symbol=CNetworkU64Table_vfunc_7 status=cleaned name=CNetworkU64Table::vfunc_7 subsys=engine_core
extern "C" bool CNetworkU64Table_vfunc_7(const NetStrTableObjSys* self, int idx)
{
    return self->m_nMax20 > idx;
}

// @decomp va=0x14025c560 symbol=CNetworkStringTable_vfunc_26 status=cleaned name=CNetworkStringTable::vfunc_26 subsys=engine_core
extern "C" bool CNetworkStringTable_vfunc_26(const NetStrTableObjSys* self)
{
    return (self->m_bFlags2C & 1) != 0;
}

// @decomp va=0x14025ceb0 symbol=CNetworkStringTable_vfunc_7 status=cleaned name=CNetworkStringTable::vfunc_7 subsys=engine_core
extern "C" bool CNetworkStringTable_vfunc_7(const NetStrTableObjSys* self, int idx)
{
    return self->m_nMax24 > idx;
}

// @decomp va=0x1402979a0 symbol=CEngine_vfunc_9 status=cleaned name=CEngine::vfunc_9 subsys=engine_core
extern "C" void CEngine_vfunc_9(void* /*self*/, int val)
{
    g_nEng9Sys = val;
}

// @decomp va=0x1402b0170 symbol=CBik_vfunc_64 status=cleaned name=CBik::vfunc_64 subsys=engine_core
extern "C" int CBik_vfunc_64(void* /*self*/)
{
    return g_nBik64Sys;
}

// @decomp va=0x140457a30 symbol=CStudioRenderContext_vfunc_29 status=cleaned name=CStudioRenderContext::vfunc_29 subsys=engine_core
extern "C" void CStudioRenderContext_vfunc_29(StudioRenderCtxSys* self)
{
    --self->m_n14C;
}

// @decomp va=0x14046d080 symbol=Tier1_PtrAddOffset32 status=cleaned name=Tier1_PtrAddOffset32 subsys=engine_core
extern "C" u8* Tier1_PtrAddOffset32(u8* pBase, int off)
{
    return pBase + off;
}

// @decomp va=0x1401fb120 symbol=SharedVFunc_1fb120 status=cleaned name=shared_vfunc_1fb120 subsys=engine_core
extern "C" int SharedVFunc_1fb120(void* /*self*/)
{
    return 4;
}

// @decomp va=0x1401fb150 symbol=SharedVFunc_1fb150 status=cleaned name=shared_vfunc_1fb150 subsys=engine_core
extern "C" int SharedVFunc_1fb150(void* /*self*/)
{
    return 0x40;
}

// @decomp va=0x1401fb340 symbol=CLC_ClaimClientSidePickup_vfunc_8 status=cleaned name=CLC_ClaimClientSidePickup::vfunc_8 subsys=engine_core
extern "C" int CLC_ClaimClientSidePickup_vfunc_8(void* /*self*/)
{
    return 0x39;
}

// @decomp va=0x1401fb370 symbol=SharedVFunc_1fb370 status=cleaned name=shared_vfunc_1fb370 subsys=engine_core
extern "C" int SharedVFunc_1fb370(void* /*self*/)
{
    return 0x30;
}

// @decomp va=0x1401fb3e0 symbol=CLC_ClientSayText_vfunc_8 status=cleaned name=CLC_ClientSayText::vfunc_8 subsys=engine_core
extern "C" int CLC_ClientSayText_vfunc_8(void* /*self*/)
{
    return 0x3D;
}

// @decomp va=0x1401fb420 symbol=CLC_ClientSayText_vfunc_12 status=cleaned name=CLC_ClientSayText::vfunc_12 subsys=engine_core
extern "C" int CLC_ClientSayText_vfunc_12(void* /*self*/)
{
    return 0x128;
}

// @decomp va=0x1401fd910 symbol=SharedVFunc_1fd910 status=cleaned name=shared_vfunc_1fd910 subsys=engine_core
extern "C" int SharedVFunc_1fd910(void* /*self*/)
{
    return 0x0D;
}

// @decomp va=0x1401ff2e0 symbol=CEngineClient_vfunc_188 status=cleaned name=CEngineClient::vfunc_188 subsys=engine_core
extern "C" int CEngineClient_vfunc_188(void* /*self*/)
{
    return 1000;
}

// @decomp va=0x140229790 symbol=CLC_VoiceData_vfunc_8 status=cleaned name=CLC_VoiceData::vfunc_8 subsys=engine_core
extern "C" int CLC_VoiceData_vfunc_8(void* /*self*/)
{
    return 0x2F;
}

// @decomp va=0x1402297c0 symbol=SharedVFunc_2297c0 status=cleaned name=shared_vfunc_2297c0 subsys=engine_core
extern "C" int SharedVFunc_2297c0(void* /*self*/)
{
    return 0x90;
}

// @decomp va=0x140243750 symbol=SharedVFunc_243750 status=cleaned name=shared_vfunc_243750 subsys=engine_core
extern "C" int SharedVFunc_243750(void* /*self*/)
{
    return 0x14;
}

// @decomp va=0x140270570 symbol=CLC_PINTelemetryData_vfunc_8 status=cleaned name=CLC_PINTelemetryData::vfunc_8 subsys=engine_core
extern "C" int CLC_PINTelemetryData_vfunc_8(void* /*self*/)
{
    return 0x3E;
}

// @decomp va=0x1402705b0 symbol=SharedVFunc_2705b0 status=cleaned name=shared_vfunc_2705b0 subsys=engine_core
extern "C" int SharedVFunc_2705b0(void* /*self*/)
{
    return 0x88;
}

// @decomp va=0x140270620 symbol=SVC_PlaylistOverrides_vfunc_8 status=cleaned name=SVC_PlaylistOverrides::vfunc_8 subsys=engine_core
extern "C" int SVC_PlaylistOverrides_vfunc_8(void* /*self*/)
{
    return 0x22;
}

// @decomp va=0x140297970 symbol=SharedVFunc_297970 status=cleaned name=shared_vfunc_297970 subsys=engine_core
extern "C" float SharedVFunc_297970(const EngineTimeObjSys* self)
{
    return self->m_fl20;
}

// @decomp va=0x140297980 symbol=CEngine_vfunc_7 status=cleaned name=CEngine::vfunc_7 subsys=engine_core
extern "C" float CEngine_vfunc_7(const EngineTimeObjSys* self)
{
    return self->m_fl24;
}

// @decomp va=0x1402a19e0 symbol=SVC_Sounds_vfunc_8 status=cleaned name=SVC_Sounds::vfunc_8 subsys=engine_core
extern "C" int SVC_Sounds_vfunc_8(void* /*self*/)
{
    return 0x11;
}

// @decomp va=0x1402a7c40 symbol=SharedVFunc_2a7c40 status=cleaned name=shared_vfunc_2a7c40 subsys=engine_core
extern "C" int SharedVFunc_2a7c40(void* /*self*/)
{
    return 6;
}
