// Source Engine: Host Systems, CEngine, CGame, Voice, Matchmaking/Party, Job Sync, and CBik helpers

#include "tier0/platform.h"
#include <intrin.h>

// ============================================================================
// OS & External Declarations
// ============================================================================

extern "C" {
__declspec(dllimport) void* __stdcall GetWindowLongPtrW(void* hWnd, int nIndex);
__declspec(dllimport) void* __stdcall SetWindowLongPtrW(void* hWnd, int nIndex, void* dwNewLong);
__declspec(dllimport) void  __stdcall SetLastError(u32 dwErrCode);

void   EngineHost_SizedDelete(void* ptr, size_t size);
int    V_stricmp(const char* s1, const char* s2);
double Plat_FloatTime();
void   Error(const char* fmt, ...);
}

// ============================================================================
// Interfaces & Structures
// ============================================================================

struct SimpleVTableObj
{
    void** m_vtable;
};

struct ConVarHost
{
    void**      m_vtable;
    u8          pad_08[0x50];
    const char* m_pszString; // +0x58
    u8          pad_60[0x08];
    float       m_fValue;    // +0x68
    int         m_nValue;    // +0x6C
};

struct IConVarHostVtbl
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0;
    virtual void SetString(const char* val) = 0; // +0x70
    virtual void SetFloat(float val) = 0;        // +0x78
    virtual void SetInt(int val) = 0;            // +0x80
};

struct CCommandHost
{
    int         m_nArgc;      // +0x00
    int         m_nArgv0Size; // +0x04
    u8          pad_08[0x410];
    const char* m_ppArgv[64]; // +0x418
};

struct CEngineHostObj
{
    void** m_vtable;   // +0x00
    int    m_nState08; // +0x08
    int    m_nState0C; // +0x0C
};

struct IInputSystemHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void AttachToWindow(void* hWnd) = 0;      // +0x40
    virtual void DetachFromWindow() = 0;              // +0x48
    virtual void EnableInput(bool bEnable) = 0;       // +0x50
    virtual void EnableMessagePump(bool bEnable) = 0; // +0x58
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0;
    virtual int  StringToButtonCode(const char* str) = 0; // +0xD0
};

struct IVGuiSurfaceHost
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
    virtual void SBC()=0;
    virtual void EnableWindowsKey(bool bEnable) = 0; // +0x5E8
    virtual void EnableAltTab(bool bEnable) = 0;     // +0x5F0
};

struct VideoConfigBlock
{
    u8 data[0x3C];
};

struct IMaterialSystemHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0;
    virtual void ReloadMaterials() = 0;                  // +0xE8
    virtual void S1E()=0; virtual void S1F()=0; virtual void S20()=0; virtual void S21()=0;
    virtual void S22()=0; virtual void S23()=0; virtual void S24()=0; virtual void S25()=0;
    virtual void S26()=0; virtual void S27()=0; virtual void S28()=0; virtual void S29()=0;
    virtual void S2A()=0; virtual void S2B()=0; virtual void S2C()=0; virtual void S2D()=0;
    virtual void S2E()=0; virtual void S2F()=0;
    virtual VideoConfigBlock* GetCurrentConfig() = 0;    // +0x180
    virtual void S31()=0; virtual void S32()=0; virtual void S33()=0; virtual void S34()=0;
    virtual void S35()=0; virtual void S36()=0; virtual void S37()=0; virtual void S38()=0;
    virtual void S39()=0; virtual void S3A()=0; virtual void S3B()=0; virtual void S3C()=0;
    virtual void S3D()=0; virtual void S3E()=0; virtual void S3F()=0; virtual void S40()=0;
    virtual void S41()=0;
    virtual void BeginFrame(float flTime) = 0;           // +0x210
    virtual void EndFrame() = 0;                         // +0x218
    virtual void S44()=0; virtual void S45()=0; virtual void S46()=0; virtual void S47()=0;
    virtual void S48()=0; virtual void S49()=0; virtual void S4A()=0;
    virtual void SwapBuffers() = 0;                      // +0x258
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
    virtual void FlushQueuedRender() = 0;                // +0x3C0
    virtual void S79()=0; virtual void S7A()=0; virtual void S7B()=0; virtual void S7C()=0;
    virtual void S7D()=0; virtual void S7E()=0; virtual void S7F()=0; virtual void S80()=0;
    virtual void S81()=0; virtual void S82()=0; virtual void S83()=0; virtual void S84()=0;
    virtual void S85()=0; virtual void S86()=0; virtual void S87()=0; virtual void S88()=0;
    virtual void S89()=0; virtual void S8A()=0; virtual void S8B()=0;
    virtual u8   SetRenderFlag(u8 bVal, int nParam) = 0; // +0x460
};

struct IRenderDeviceSub
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0; virtual void S1E()=0;
    virtual void FlushDevice() = 0; // +0xF8
};

struct IEngineVGuiHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0;
    virtual void Forward38() = 0;     // +0x38
    virtual void Simulate() = 0;      // +0x40
    virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0; virtual void S0C()=0;
    virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0; virtual void S10()=0;
    virtual void S11()=0; virtual void S12()=0; virtual void S13()=0; virtual void S14()=0;
    virtual void S15()=0; virtual void S16()=0; virtual void S17()=0; virtual void S18()=0;
    virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0; virtual void S1C()=0;
    virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0; virtual void S20()=0;
    virtual void S21()=0; virtual void S22()=0;
    virtual void DemoTick() = 0;      // +0x118
    virtual void DemoPauseTick() = 0; // +0x120
};

struct EngineVGuiConcrete
{
    void** m_vtable;
    FORCEINLINE IEngineVGuiHost* AsIface() { return reinterpret_cast<IEngineVGuiHost*>(this); }
};

struct IModelLoaderHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0;
    virtual void UnloadWorldModel(void* pWorld) = 0; // +0x50
    virtual void S0B()=0;
    virtual void FlushUnusedModels() = 0;            // +0x60
    virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void Forward80() = 0;                    // +0x80
};

struct ModelLoaderConcrete
{
    void** m_vtable;
    FORCEINLINE IModelLoaderHost* AsIface() { return reinterpret_cast<IModelLoaderHost*>(this); }
};

struct IStaticPropMgrHost
{
    virtual void S00()=0; virtual void S01()=0;
    virtual void LevelShutdown() = 0;    // +0x10
    virtual void S03()=0; virtual void S04()=0; virtual void S05()=0;
    virtual void ClearStaticProps() = 0; // +0x30
};

struct StaticPropMgrConcrete
{
    void** m_vtable;
    FORCEINLINE IStaticPropMgrHost* AsIface() { return reinterpret_cast<IStaticPropMgrHost*>(this); }
};

struct IClientDLLHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0;
    virtual void OnWindowActivate(bool bActive) = 0; // +0x90
    virtual void OnWindowDeactivate() = 0;           // +0x98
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
    virtual void S60()=0; virtual void S61()=0;
    virtual bool ShouldHandleKeyEvent(void* pEvent) = 0; // +0x310
};

struct IStudioRenderHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void BeginFrame() = 0;      // +0x40
    virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0; virtual void S0C()=0;
    virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0; virtual void S10()=0;
    virtual void S11()=0; virtual void S12()=0; virtual void S13()=0; virtual void S14()=0;
    virtual void S15()=0; virtual void S16()=0; virtual void S17()=0; virtual void S18()=0;
    virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0; virtual void S1C()=0;
    virtual void S1D()=0; virtual void S1E()=0;
    virtual void UnloadAllModels() = 0; // +0xF8
};

struct IVGuiPanelHost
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
    virtual void SF4()=0; virtual void SF5()=0;
    virtual void FlushBikAudio() = 0; // +0x7B0
};

struct IWindowMgrHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0;
    virtual void SetWindowFocus(void* hWnd, bool bFocus) = 0; // +0x68
};

struct ICvarHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0;
    virtual void* FindCommandBase(const char* name) = 0; // +0x70
};

struct IGameUIHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0;
    virtual bool IsProgressVisible(bool bFlag) = 0; // +0xD8
};

struct ICommandLineHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0;
    virtual void RemoveParm(const char* psz) = 0; // +0x28
};

struct CommandLineHostObj
{
    void** m_vtable;
    FORCEINLINE ICommandLineHost* AsIface() { return reinterpret_cast<ICommandLineHost*>(this); }
};

struct IVoiceRecordHost
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0;
    virtual void StopCapture() = 0; // +0x28
};

struct IBikAudioSourceHost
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
    virtual void S78()=0; virtual void S79()=0;
    virtual float GetMasterVolume() = 0; // +0x3D0
};

struct CBikMaterialHost
{
    u8            pad_00[0x1B8];
    volatile long m_nUpdateCount; // +0x1B8
    float         m_flLastVolume; // +0x1BC
};

struct CBikNodeHost
{
    CBikMaterialHost* m_pMaterial; // +0x00
    u64               m_nUnused;   // +0x08
};
static_assert(sizeof(CBikNodeHost) == 0x10, "CBikNodeHost size");

struct CBikHost
{
    void**        m_vtable;
    CBikNodeHost* m_pNodes; // +0x08
};

struct WorldPairHost
{
    void* m_pWorld;
    void* m_pClient;
};

struct GameWindowFlagsHost
{
    u8 m_bActive;    // +0x00
    u8 m_bFocusFlag; // +0x01
    u8 m_bInit;      // +0x02
};

struct JTJobSlotHost
{
    u8  pad_00[0x20];
    u64 m_nState;
    u8  pad_28[0x18];
};
static_assert(sizeof(JTJobSlotHost) == 0x40, "JTJobSlotHost size");

struct WorldModelContainer
{
    u8    pad_00[0x140];
    void* m_pBrushData; // +0x140
};

struct BspHeaderHost
{
    u32 m_nIdent;
    int m_nVersion;
};

// ============================================================================
// Globals & External Helpers
// ============================================================================

extern void*                g_IEngineVTable[];
extern void*                g_IEngineVGuiVTable[];
extern void*                g_ServerMsgVTable[];
extern IConVarHostVtbl*     g_pCvarDrawTree;
extern s64                  g_nDrawTreeHandle;
extern void*                g_hGameWindow;
extern void*                g_pfnOldWndProc;
extern GameWindowFlagsHost  g_GameWindowFlags;
extern void*                g_hGameWindowAlt;
extern IWindowMgrHost*      g_pWindowMgrHost;
extern IInputSystemHost*    g_pInputSystemHost;
extern IVGuiSurfaceHost*    g_pVGuiSurfaceHost;
extern IClientDLLHost*      g_pClientDLLHost;
extern IMaterialSystemHost* g_HostMaterialSystem_14D40B320;
extern IMaterialSystemHost* g_HostRenderDevice_14D40B378;
extern IRenderDeviceSub*    g_pRenderDeviceSub;
extern IStudioRenderHost*   g_pStudioRenderHost;
extern ICvarHost*           g_pCvarHost;
extern IGameUIHost*         g_pGameUIHost;
extern IVGuiPanelHost*      g_pBikPanelHost;
extern EngineVGuiConcrete   g_EngineVGuiHost;
extern ModelLoaderConcrete  g_ModelLoaderHost;
extern StaticPropMgrConcrete g_StaticPropMgrHost;
extern IBikAudioSourceHost* g_pBikAudioSourceHost;

extern int                  g_nMatRenderFlagParam;
extern u8                   g_bMaterialDirtyFlag;
extern WorldPairHost        g_WorldPairHost;
extern void*                g_pLevelClient_14b37da68;
extern u8                   g_szServerMapHost[];
extern int                  g_nServerStateHost;
extern u8                   g_ServerBaseHost[];
extern u8                   g_bServerNotifySent;
extern ConVarHost*          g_pHostShowProgress;
extern int                  g_nProgressDepth;
extern float                g_flProgressFrameTime;
extern float                g_flLastProgressTime;
extern u8                   g_bHostClientActive_14B37D968;
extern u8                   g_bHostWindowActive_14B37D969;
extern u8                   g_bDemoPlayingHost;
extern u8                   g_bDemoPausedHost;
extern u8                   g_bDemoSkipFlag;
extern int                  g_nHostLoopCount;
extern int                  g_nClientSignonState;
extern int                  g_nPartyConnectState;
extern ConVarHost*          g_pCvarPartyAutoJoin;
extern u8                   g_bCmdLineInitHost;
extern CommandLineHostObj   g_CommandLineHost;
extern u32                  g_nRenderFrameCur;
extern u32                  g_nRenderFrameTarget;
extern u32                  g_nRenderFrameJobId;
extern JTJobSlotHost        g_JTJobSlotsHost[4096];
extern WorldModelContainer* g_pWorldModelContainer;
extern BspHeaderHost*       g_pLoadedBspHeader;
extern IVoiceRecordHost*    g_pVoiceRecord;
extern u8                   g_bVoiceRecording;
extern u8                   g_bVoiceResumed;
extern int                  g_nClientVoiceMode;
extern IConVarHostVtbl*     g_pDefaultAudioCvar;

extern "C" {
void        Engine_WindowProc();
void        Sys_ShutdownGame();
void        UpdateMaterialSystemConfig();
void        UpdateCurrentVideoConfig(VideoConfigBlock* pCfg, u8 bFlag);
void        MaterialSystem_NotifyLevelChange(bool bChange);
bool        Server_IsActiveCheck();
void        CServer_BroadcastMessage(void* pServer, void* pMsg, bool bReliable, bool bVoice);
void        Host_SetPauseStateExt(bool bPaused);
void        CL_ClearState();
void        DebugOverlay_ClearAllOverlays();
void        EngineVGui_PaintProgress();
void        EngineVGui_RenderOverlay();
void        EngineVGui_FinishFrame();
void        EngineVGui_UpdateNetGraph();
void        EngineVGui_PreRenderWorld();
void        ConVar_PrintDescription(void* pCmdBase);
int         Key_MapButtonCode(int code);
void        Key_SetBinding(int key, const char* binding, int slot);
const char* Party_GetTargetMap();
void        Host_StartMapChange(const char* mapName, bool bFlag);
void        World_FreeBrushData(void* pData);
void        Host_ResetStaticPropState();
void        JT_FinishRenderJob(u32 jobId, JTJobSlotHost* pSlot);
void        Voice_StopRecording();
u8          BikMaterial_IsFinished(CBikMaterialHost* pMat);
void        BikMaterial_ApplyVolume(CBikMaterialHost* pMat);
void        BikMaterial_Update(CBikMaterialHost* pMat);
void        BikMaterial_Dtor(void* pMat);
void        BikMaterial_Free(void* pMat);
}

// ============================================================================
// Verified Engine, Host, Window, Command, Job & Media Functions
// ============================================================================

// @decomp va=0x14027ec10 symbol=IEngine_vfunc_0 status=cleaned name=IEngine::vfunc_0 subsys=engine_core
extern "C" SimpleVTableObj* IEngine_vfunc_0(SimpleVTableObj* self, u32 flags)
{
    self->m_vtable = g_IEngineVTable;
    if (flags & 1)
        EngineHost_SizedDelete(self, 8);
    return self;
}

// @decomp va=0x140281a00 symbol=IEngineVGui_vfunc_0 status=cleaned name=IEngineVGui::vfunc_0 subsys=engine_core
extern "C" SimpleVTableObj* IEngineVGui_vfunc_0(SimpleVTableObj* self, u32 flags)
{
    self->m_vtable = g_IEngineVGuiVTable;
    if (flags & 1)
        EngineHost_SizedDelete(self, 8);
    return self;
}

// @decomp va=0x140288140 symbol=CDrawTreeFrame_vfunc_263 status=cleaned name=CDrawTreeFrame::vfunc_263 subsys=engine_core
extern "C" void CDrawTreeFrame_vfunc_263(void* /*self*/)
{
    g_pCvarDrawTree->SetInt(0);
    g_nDrawTreeHandle = -1;
}

// @decomp va=0x140296be0 symbol=CEngine_vfunc_2 status=cleaned name=CEngine::vfunc_2 subsys=engine_core
extern "C" void CEngine_vfunc_2(CEngineHostObj* self)
{
    Sys_ShutdownGame();
    self->m_nState08 = 0;
    self->m_nState0C = 0;
}

// @decomp va=0x1402993b0 symbol=CGame_AttachToWindow status=cleaned name=CGame__AttachToWindow subsys=engine_core
extern "C" void CGame_AttachToWindow()
{
    if (!g_hGameWindow)
        return;

    g_pfnOldWndProc = GetWindowLongPtrW(g_hGameWindow, -4);
    SetLastError(0);
    SetWindowLongPtrW(g_hGameWindow, -4, reinterpret_cast<void*>(Engine_WindowProc));

    if (g_pInputSystemHost)
    {
        g_pInputSystemHost->AttachToWindow(g_hGameWindow);
        g_pInputSystemHost->EnableInput(true);
        g_pInputSystemHost->EnableMessagePump(false);
    }

    if (g_pVGuiSurfaceHost)
    {
        g_pVGuiSurfaceHost->EnableWindowsKey(true);
        g_pVGuiSurfaceHost->EnableAltTab(true);
    }
}

// @decomp va=0x140299470 symbol=CGame_DetachFromWindow status=cleaned name=CGame::DetachFromWindow subsys=engine_core
extern "C" DECOMP_NOINLINE void CGame_DetachFromWindow()
{
    if (!g_hGameWindow || !g_pfnOldWndProc)
    {
        g_pfnOldWndProc = nullptr;
        return;
    }

    if (g_pVGuiSurfaceHost)
    {
        g_pVGuiSurfaceHost->EnableAltTab(false);
    }

    if (g_pInputSystemHost)
    {
        g_pInputSystemHost->EnableInput(false);
        g_pInputSystemHost->DetachFromWindow();
    }

    SetLastError(0);
    SetWindowLongPtrW(g_hGameWindow, -4, g_pfnOldWndProc);
}

// @decomp va=0x140299500 symbol=CGame_ShutdownWindow status=cleaned name=CGame::ShutdownWindow subsys=engine_core
extern "C" void CGame_ShutdownWindow()
{
    if (!g_GameWindowFlags.m_bInit || !g_pfnOldWndProc)
        return;

    g_pWindowMgrHost->SetWindowFocus(g_hGameWindowAlt, false);
    if (g_GameWindowFlags.m_bActive)
    {
        g_GameWindowFlags.m_bFocusFlag = 0;
        if (g_bHostWindowActive_14B37D969 && g_pClientDLLHost)
        {
            g_pClientDLLHost->OnWindowDeactivate();
            if (g_pClientDLLHost)
            {
                g_pClientDLLHost->OnWindowActivate(false);
            }
        }
        g_GameWindowFlags.m_bActive = 0;
        g_GameWindowFlags.m_bFocusFlag = 1;
    }
    CGame_DetachFromWindow();
}

// @decomp va=0x14024b430 symbol=Engine_FlushMaterialDevice status=cleaned name=sub_14024b430 subsys=engine_core
extern "C" u8 Engine_FlushMaterialDevice()
{
    u8 prev = g_HostMaterialSystem_14D40B320->SetRenderFlag(0, g_nMatRenderFlagParam);
    g_bMaterialDirtyFlag = 0;
    g_pRenderDeviceSub->FlushDevice();
    if (g_WorldPairHost.m_pWorld && g_pLevelClient_14b37da68)
    {
        MaterialSystem_NotifyLevelChange(true);
    }
    return g_HostMaterialSystem_14D40B320->SetRenderFlag(prev, g_nMatRenderFlagParam);
}

// @decomp va=0x14023ce90 symbol=Host_BroadcastServerStop status=cleaned name=sub_14023ce90 subsys=engine_core
extern "C" void Host_BroadcastServerStop()
{
    if (!g_szServerMapHost[0])
        return;
    if (!Server_IsActiveCheck())
        return;

    if (g_nServerStateHost >= 2)
    {
        struct StopMsg
        {
            void** m_vtable;
            int    m_nField08;
            u8     m_bField0C;
            u8     pad_0D[3];
            u64    m_nField10;
            u8     pad_18[8];
            u8     m_bField20;
            u8     pad_21[7];
        } msg;
        g_nServerStateHost = 2;
        msg.m_vtable = g_ServerMsgVTable;
        msg.m_bField0C = 1;
        msg.m_nField10 = 0;
        msg.m_bField20 = 0;
        msg.m_nField08 = 2;
        CServer_BroadcastMessage(g_ServerBaseHost, &msg, false, false);
    }
    g_bServerNotifySent = 1;
}

// @decomp va=0x14023cff0 symbol=Host_TogglePause status=cleaned name=Host_TogglePause subsys=engine_core
extern "C" void Host_TogglePause()
{
    if (g_nServerStateHost >= 2)
    {
        Host_SetPauseStateExt(g_nServerStateHost != 3);
    }
}

// @decomp va=0x1402394c0 symbol=Host_DisconnectCleanup status=cleaned name=Host_DisconnectCleanup subsys=engine_core
extern "C" void Host_DisconnectCleanup(bool bForce)
{
    if (!bForce)
    {
        if (g_nServerStateHost >= 2)
            return;
    }
    else
    {
        CL_ClearState();
        DebugOverlay_ClearAllOverlays();
    }

    g_StaticPropMgrHost.AsIface()->ClearStaticProps();
    if (g_WorldPairHost.m_pWorld)
    {
        g_ModelLoaderHost.AsIface()->UnloadWorldModel(g_WorldPairHost.m_pWorld);
        if (g_WorldPairHost.m_pWorld)
        {
            g_WorldPairHost.m_pWorld = nullptr;
            g_WorldPairHost.m_pClient = nullptr;
        }
    }
    g_ModelLoaderHost.AsIface()->FlushUnusedModels();
}

// @decomp va=0x14023d3b0 symbol=Host_ForwardModelLoader80 status=cleaned name=Host_ForwardModelLoader80 subsys=engine_core
extern "C" void Host_ForwardModelLoader80()
{
    g_ModelLoaderHost.AsIface()->Forward80();
}

// @decomp va=0x140240e80 symbol=Host_ForwardVGui38 status=cleaned name=Host_ForwardVGui38 subsys=engine_core
extern "C" void Host_ForwardVGui38()
{
    g_EngineVGuiHost.AsIface()->Forward38();
}

// @decomp va=0x140213cd0 symbol=Cmd_Help_f status=cleaned name=Cmd_Help_f subsys=engine_core
extern "C" void Cmd_Help_f(const CCommandHost* args)
{
    if (args->m_nArgv0Size == 2)
    {
        void* pBase = g_pCvarHost->FindCommandBase(args->m_ppArgv[0]);
        if (pBase)
        {
            ConVar_PrintDescription(pBase);
        }
    }
}

// @decomp va=0x14022f720 symbol=Cmd_MemOom_f status=cleaned name=Cmd_MemOom_f subsys=engine_core
extern "C" void Cmd_MemOom_f(const CCommandHost* args)
{
    if (args->m_nArgv0Size == 2 && V_stricmp(args->m_ppArgv[0], "oom") == 0)
    {
        for (;;) {}
    }
}

// @decomp va=0x140240770 symbol=Cmd_UnbindKey_f status=cleaned name=Cmd_UnbindKey_f subsys=engine_core
extern "C" void Cmd_UnbindKey_f(const CCommandHost* args)
{
    if (args->m_nArgv0Size != 2)
        return;

    int code = g_pInputSystemHost->StringToButtonCode(args->m_ppArgv[0]);
    if (code != -1 && code != 70)
    {
        Key_SetBinding(code, "", 0);
    }
}

// @decomp va=0x1402407c0 symbol=Cmd_UnbindKeyAlt_f status=cleaned name=Cmd_UnbindKeyAlt_f subsys=engine_core
extern "C" void Cmd_UnbindKeyAlt_f(const CCommandHost* args)
{
    if (args->m_nArgv0Size != 2)
        return;

    int code = g_pInputSystemHost->StringToButtonCode(args->m_ppArgv[0]);
    if (code != -1 && code != 70)
    {
        Key_SetBinding(code, "", 1);
    }
}

// @decomp va=0x1402408f0 symbol=Cmd_UnbindMapped_f status=cleaned name=Cmd_UnbindMapped_f subsys=engine_core
extern "C" void Cmd_UnbindMapped_f(const CCommandHost* args)
{
    if (args->m_nArgv0Size != 2)
        return;

    int code = g_pInputSystemHost->StringToButtonCode(args->m_ppArgv[0]);
    if (code != -1 && code != 70)
    {
        int mapped = Key_MapButtonCode(code);
        Key_SetBinding(mapped, "", 0);
    }
}

// @decomp va=0x140240940 symbol=Cmd_UnbindMappedAlt_f status=cleaned name=Cmd_UnbindMappedAlt_f subsys=engine_core
extern "C" void Cmd_UnbindMappedAlt_f(const CCommandHost* args)
{
    if (args->m_nArgv0Size != 2)
        return;

    int code = g_pInputSystemHost->StringToButtonCode(args->m_ppArgv[0]);
    if (code != -1 && code != 70)
    {
        int mapped = Key_MapButtonCode(code);
        Key_SetBinding(mapped, "", 1);
    }
}

// @decomp va=0x140242540 symbol=Input_ShouldHandleKeyEvent status=cleaned name=Input_ShouldHandleKeyEvent subsys=engine_core
extern "C" bool Input_ShouldHandleKeyEvent(void* pEvent)
{
    return g_pClientDLLHost && g_pClientDLLHost->ShouldHandleKeyEvent(pEvent);
}

// @decomp va=0x140285c60 symbol=EngineVGui_UpdateProgress status=cleaned name=EngineVGui_UpdateProgress subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineVGui_UpdateProgress()
{
    if (g_nProgressDepth > 0)
        return;

    g_nProgressDepth++;
    g_HostRenderDevice_14D40B378->BeginFrame(g_flProgressFrameTime);
    g_EngineVGuiHost.AsIface()->Simulate();
    if (g_WorldPairHost.m_pWorld)
    {
        g_nHostLoopCount++;
        if (g_bHostClientActive_14B37D968)
        {
            EngineVGui_PreRenderWorld();
        }
    }
    g_pStudioRenderHost->BeginFrame();
    EngineVGui_PaintProgress();
    EngineVGui_RenderOverlay();
    g_HostRenderDevice_14D40B378->SwapBuffers();
    EngineVGui_FinishFrame();
    EngineVGui_UpdateNetGraph();
    g_HostRenderDevice_14D40B378->EndFrame();
    g_nProgressDepth--;
}

// @decomp va=0x1402835b0 symbol=EngineVGui_UpdateProgressThrottled status=cleaned name=EngineVGui_UpdateProgressThrottled subsys=engine_core
extern "C" void EngineVGui_UpdateProgressThrottled()
{
    if (g_pHostShowProgress->m_nValue != 0)
        return;

    float flElapsed = static_cast<float>(Plat_FloatTime()) - g_flLastProgressTime;
    float flMinInterval = 0.1f;
    if (g_pGameUIHost->IsProgressVisible(true))
    {
        flMinInterval = 0.01f;
    }
    if (flElapsed >= flMinInterval)
    {
        float flNow = static_cast<float>(Plat_FloatTime());
        EngineVGui_UpdateProgress();
        g_flLastProgressTime = flNow;
    }
}

// @decomp va=0x140245ef0 symbol=Party_CheckTargetMap status=cleaned name=Party_CheckTargetMap subsys=engine_core
extern "C" void Party_CheckTargetMap()
{
    if (!g_pCvarPartyAutoJoin->m_nValue)
        return;
    if (g_nClientSignonState >= 2)
    {
        if (g_nClientSignonState != 8 || g_nPartyConnectState != 1)
            return;
    }
    const char* pszMap = Party_GetTargetMap();
    if (pszMap[0] != '\0')
    {
        Host_StartMapChange(pszMap, true);
    }
}

// @decomp va=0x14024af00 symbol=Video_SyncAndGetConfig status=cleaned name=Video_SyncAndGetConfig subsys=engine_core
extern "C" VideoConfigBlock* Video_SyncAndGetConfig()
{
    g_HostRenderDevice_14D40B378->ReloadMaterials();
    return g_HostRenderDevice_14D40B378->GetCurrentConfig();
}

// @decomp va=0x14024b080 symbol=Video_ResetSafeModeConfig status=cleaned name=Video_ResetSafeModeConfig subsys=engine_core
extern "C" void Video_ResetSafeModeConfig()
{
    ICommandLineHost* pCmd = g_bCmdLineInitHost ? g_CommandLineHost.AsIface() : nullptr;
    pCmd->RemoveParm("-safe");
    UpdateMaterialSystemConfig();
    VideoConfigBlock* pCfg = g_HostRenderDevice_14D40B378->GetCurrentConfig();
    UpdateCurrentVideoConfig(pCfg, 0);
}

// @decomp va=0x140229c40 symbol=Host_FlushWorldAndAudio status=cleaned name=Host_FlushWorldAndAudio subsys=engine_core
extern "C" void Host_FlushWorldAndAudio()
{
    if (g_pWorldModelContainer && g_pWorldModelContainer->m_pBrushData)
    {
        World_FreeBrushData(g_pWorldModelContainer->m_pBrushData);
    }
    g_pStudioRenderHost->UnloadAllModels();
}

// @decomp va=0x140229d50 symbol=Host_ResetStaticProps status=cleaned name=Host_ResetStaticProps subsys=engine_core
extern "C" void Host_ResetStaticProps()
{
    Host_ResetStaticPropState();
    g_StaticPropMgrHost.AsIface()->LevelShutdown();
}

// @decomp va=0x14022a720 symbol=Host_UpdateDemoPlay status=cleaned name=Host_UpdateDemoPlay subsys=engine_core
extern "C" void Host_UpdateDemoPlay()
{
    if (g_bDemoPausedHost)
    {
        g_bDemoSkipFlag = 0;
        g_EngineVGuiHost.AsIface()->DemoPauseTick();
    }
    else if (g_bDemoPlayingHost)
    {
        g_EngineVGuiHost.AsIface()->DemoTick();
    }
}

// @decomp va=0x14022d0b0 symbol=Host_KickRenderJob status=cleaned name=Host_KickRenderJob subsys=engine_core
extern "C" void Host_KickRenderJob()
{
    if (g_nRenderFrameTarget != g_nRenderFrameCur)
    {
        g_HostRenderDevice_14D40B378->FlushQueuedRender();
        g_nRenderFrameCur++;
        u32 jobId = g_nRenderFrameJobId;
        JT_FinishRenderJob(jobId, &g_JTJobSlotsHost[jobId & 0xFFF]);
    }
}

// @decomp va=0x1401dc450 symbol=BSP_ValidateHeader status=cleaned name=BSP_ValidateHeader subsys=engine_core
extern "C" bool BSP_ValidateHeader(const char* pszMapName)
{
    BspHeaderHost* pHdr = g_pLoadedBspHeader;
    if (pHdr->m_nIdent != 0x50534272U)
    {
        Error("%s is not a IBSP file", pszMapName);
        return false;
    }
    if (pHdr->m_nVersion != 47)
    {
        Error("%s is version %i, not %i.  Needs recompile.", pszMapName, pHdr->m_nVersion, 47);
        return false;
    }
    return true;
}

// @decomp va=0x1402a2a90 symbol=Voice_ResumeCapture status=cleaned name=Voice_ResumeCapture subsys=engine_core
extern "C" void Voice_ResumeCapture()
{
    if (g_nClientSignonState != 8)
        return;
    if (static_cast<u32>(g_nClientVoiceMode - 1) > 1)
        return;

    Plat_FloatTime();
    if (g_pVoiceRecord)
    {
        g_pVoiceRecord->StopCapture();
    }
    g_bVoiceResumed = 1;
    Plat_FloatTime();
}

// @decomp va=0x1402a3330 symbol=Voice_StopIfRecording status=cleaned name=Voice_StopIfRecording subsys=engine_core
extern "C" void Voice_StopIfRecording()
{
    if (g_bVoiceRecording)
    {
        g_bVoiceRecording = 0;
        Voice_StopRecording();
    }
}

// @decomp va=0x1402a4580 symbol=MonitorDefaultChanges_vfunc_6 status=cleaned name=MonitorDefaultChanges::vfunc_6 subsys=engine_core
extern "C" int MonitorDefaultChanges_vfunc_6(void* /*self*/, int flow, int role)
{
    if (role == 2 && flow == 1)
    {
        g_pDefaultAudioCvar->SetString("1");
    }
    return 0;
}

#pragma float_control(precise, on, push)
// @decomp va=0x1402b1a70 symbol=CBik_vfunc_30 status=cleaned name=CBik::vfunc_30 subsys=engine_core
extern "C" bool CBik_vfunc_30(CBikHost* self, u16 handle)
{
    CBikMaterialHost* pMat = self->m_pNodes[handle].m_pMaterial;
    if (BikMaterial_IsFinished(pMat))
        return false;

    _InterlockedIncrement(&pMat->m_nUpdateCount);
    float vol = g_pBikAudioSourceHost->GetMasterVolume();
    if (vol != pMat->m_flLastVolume)
    {
        pMat->m_flLastVolume = vol;
        BikMaterial_ApplyVolume(pMat);
    }

    BikMaterial_Update(pMat);
    return !BikMaterial_IsFinished(pMat);
}
#pragma float_control(pop)

// @decomp va=0x1402b23b0 symbol=CBik_vfunc_63 status=cleaned name=CBik::vfunc_63 subsys=engine_core
extern "C" void CBik_vfunc_63(void* /*self*/)
{
    g_pBikPanelHost->FlushBikAudio();
}

// @decomp va=0x1402adaa0 symbol=BikMaterial_DestroyAndFree status=cleaned name=BikMaterial::DestroyAndFree subsys=engine_core
extern "C" void BikMaterial_DestroyAndFree(void* pMat)
{
    BikMaterial_Dtor(pMat);
    if (pMat)
    {
        BikMaterial_Free(pMat);
    }
}
