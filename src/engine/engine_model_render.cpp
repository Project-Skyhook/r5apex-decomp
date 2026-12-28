// Source Engine: Model Render, ModelInfo, StaticPropMgr, VRenderView, MDLCache, EngineVGui, Trace, and DataCache helpers

#include "tier0/platform.h"
#include <xmmintrin.h>

// ============================================================================
// OS & External Declarations
// ============================================================================

struct RTL_CRITICAL_SECTION_OPAQUE
{
    u8 data[40];
};

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(RTL_CRITICAL_SECTION_OPAQUE* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(RTL_CRITICAL_SECTION_OPAQUE* cs);

void  RenderSizedDelete(void* ptr, size_t size);
void* CreateGlobalMemAlloc();
}

// ============================================================================
// Structures & Interfaces
// ============================================================================

struct Vec3Render
{
    float x, y, z;
};

struct SimpleObjRender
{
    void** m_vtable;
};

struct CStaticPropMgrObj
{
    void** m_vtable0;  // +0x00
    void** m_vtable1;  // +0x08
    u8     pad_10[0x5D];
    u8     m_bDirty6D; // +0x6D
};

struct IRenderableRender
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0;
    virtual void* GetModel() = 0; // +0x58
};

struct ModelInstanceEntry20
{
    IRenderableRender* m_pRenderable; // +0x00
    void*              m_pModel;      // +0x08
    u8                 pad_10[0x10];
};
static_assert(sizeof(ModelInstanceEntry20) == 0x20, "ModelInstanceEntry20 size");

struct CModelRenderObj
{
    u8                    pad_00[0x08];
    ModelInstanceEntry20* m_pInstances; // +0x08
};

struct IStudioRenderDecals
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0;
    virtual void DestroyAllDecals(u32 handle) = 0; // +0x100
};

struct IModelInfoSelf
{
    virtual void S00()=0;
    virtual void* GetModel(int modelIndex) = 0; // +0x08
};

struct EngineModelObj
{
    u8    pad_00[0x108];
    u8    m_bFlags108;   // +0x108
    u8    pad_109[7];
    int   m_nType;       // +0x110
    u8    pad_114[0x1C];
    float m_flRadius;    // +0x130
    u8    pad_134[0x0C];
    u16   m_wMdlHandle;  // +0x140
    u8    pad_142[0x0A];
    int   m_nNum14C;     // +0x14C
    union {
        int m_nNum150;   // +0x150
        struct {
            u16 m_wLo150;
            u16 m_wFlags152; // +0x152
        };
    };
    u8    pad_154[0x0C];
};
static_assert(sizeof(EngineModelObj) == 0x160, "EngineModelObj size");

struct CModelLoaderObj
{
    u8              pad_00[0x68];
    EngineModelObj* m_pModels; // +0x68
};

struct IBrushMaterialInfo
{
    u8 m_pad00[0x30];
    u8 m_nSlot; // +0x30
};

struct ModelLightCacheKey
{
    Vec3Render m_vecOrigin; // +0x00
    int        m_nGridIndex;// +0x0C
    u16        m_wCubemap;  // +0x10
    u8         m_bValid;    // +0x12
};

struct NetworkU64Entry
{
    u64 m_nValue;
    u64 m_nUserData;
};

struct CNetworkU64Table
{
    u8               pad_00[0x28];
    int              m_nCount;   // +0x28
    u32              pad_2C;
    NetworkU64Entry* m_pEntries; // +0x30
};

struct OverlayTextNode
{
    u8               pad_00[0x48];
    float            m_flEndTime; // +0x48
    int              m_nEndTick;  // +0x4C
    u8               pad_50[0x18];
    OverlayTextNode* m_pNext;     // +0x68
};

struct OverlayShapeNode
{
    u8                pad_00[0x08];
    float             m_flEndTime; // +0x08
    u32               pad_0C;
    OverlayShapeNode* m_pNext;     // +0x10
};

struct IMDLCacheRender
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0;
    virtual void* GetStudioHdr(u16 handle, int flags) = 0; // +0x68
    virtual void S0E()=0; virtual void S0F()=0; virtual void S10()=0; virtual void S11()=0;
    virtual void S12()=0; virtual void S13()=0; virtual void S14()=0; virtual void S15()=0;
    virtual void S16()=0; virtual void S17()=0; virtual void S18()=0; virtual void S19()=0;
    virtual void S1A()=0; virtual void S1B()=0; virtual void S1C()=0; virtual void S1D()=0;
    virtual void S1E()=0; virtual void S1F()=0; virtual void S20()=0; virtual void S21()=0;
    virtual void S22()=0; virtual void S23()=0; virtual void S24()=0; virtual void S25()=0;
    virtual void S26()=0; virtual void S27()=0; virtual void S28()=0;
    virtual void UnlockStudioHdr(u16 handle) = 0; // +0x148
};

struct IModelLoaderVtblRender
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0;
    virtual void* GetExtraData(const void* pModel) = 0; // +0x28
};

struct ModelLoaderRenderObj
{
    void** m_vtable;
    FORCEINLINE IModelLoaderVtblRender* AsIface() { return reinterpret_cast<IModelLoaderVtblRender*>(this); }
};

struct IStringTableRender
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0;
    virtual int FindStringIndex(const char* str) = 0; // +0x48
};

struct ServerModelSlot
{
    int   m_nFlags; // +0x00
    u32   pad_04;
    void* m_pModel; // +0x08
};

struct IMaterialProxyVtbl
{
    virtual void S00()=0; virtual void S01()=0;
    virtual void Release() = 0; // +0x10
};

struct IClientDLLRender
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
    virtual void S4C()=0; virtual void S4D()=0; virtual void S4E()=0;
    virtual void* CreateMaterialProxy(const char* name) = 0; // +0x278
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
    virtual void NotifyVGuiEvent(void* pArg) = 0; // +0x400
};

struct IGameUIRender
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void V80() = 0; // +0x80
    virtual void V88() = 0; // +0x88
    virtual void V90() = 0; // +0x90
    virtual void V98() = 0; // +0x98
    virtual void VA0() = 0; // +0xA0
    virtual void VA8() = 0; // +0xA8
    virtual void VB0() = 0; // +0xB0
    virtual void S17()=0; virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0;
    virtual void S1B()=0;
    virtual void VE0() = 0; // +0xE0
};

struct IVGuiRootRender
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
    virtual void V7B0() = 0; // +0x7B0
    virtual void SF7()=0; virtual void SF8()=0; virtual void SF9()=0; virtual void SFA()=0;
    virtual void SFB()=0; virtual void SFC()=0; virtual void SFD()=0; virtual void SFE()=0;
    virtual void SFF()=0; virtual void S100()=0; virtual void S101()=0; virtual void S102()=0;
    virtual void S103()=0; virtual void S104()=0; virtual void S105()=0; virtual void S106()=0;
    virtual void S107()=0; virtual void S108()=0; virtual void S109()=0; virtual void S10A()=0;
    virtual void S10B()=0; virtual void S10C()=0; virtual void S10D()=0; virtual void S10E()=0;
    virtual void S10F()=0; virtual void S110()=0; virtual void S111()=0; virtual void S112()=0;
    virtual void S113()=0; virtual void S114()=0; virtual void S115()=0; virtual void S116()=0;
    virtual void S117()=0; virtual void S118()=0; virtual void S119()=0; virtual void S11A()=0;
    virtual void S11B()=0; virtual void S11C()=0; virtual void S11D()=0; virtual void S11E()=0;
    virtual void S11F()=0; virtual void S120()=0; virtual void S121()=0; virtual void S122()=0;
    virtual void S123()=0; virtual void S124()=0; virtual void S125()=0; virtual void S126()=0;
    virtual void S127()=0; virtual void S128()=0; virtual void S129()=0; virtual void S12A()=0;
    virtual void S12B()=0; virtual void S12C()=0; virtual void S12D()=0; virtual void S12E()=0;
    virtual void S12F()=0; virtual void S130()=0; virtual void S131()=0; virtual void S132()=0;
    virtual void S133()=0;
    virtual void V9A0() = 0; // +0x9A0
};

struct IVGuiSystemRender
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
    virtual void S88()=0; virtual void S89()=0; virtual void S8A()=0;
    virtual void V458() = 0; // +0x458
};

struct ISoundRender
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0; virtual void S19()=0; virtual void S1A()=0; virtual void S1B()=0;
    virtual void S1C()=0; virtual void S1D()=0;
    virtual void EmitUISound(const char* name, u8 bFlag) = 0; // +0xF0
};

struct VGuiSoundReq
{
    u8          m_bFlag; // +0x00
    u8          pad_01[7];
    const char* m_pName; // +0x08
};

struct VGuiHolderObj
{
    u8               pad_00[0x3B8];
    IVGuiRootRender* m_pSubPanel; // +0x3B8
};

struct IEngineVGuiRender
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0; virtual void S15()=0; virtual void S16()=0; virtual void S17()=0;
    virtual void S18()=0;
    virtual void VC8() = 0; // +0xC8
};

struct EngineVGuiRenderObj
{
    void** m_vtable;
    FORCEINLINE IEngineVGuiRender* AsIface() { return reinterpret_cast<IEngineVGuiRender*>(this); }
};

struct CClientStateRenderSlot
{
    u8  pad_00[0x172];
    u8  m_bField172; // +0x172
    u8  pad_173[5];
    int m_nField178; // +0x178
    u8  pad_17C[0x348AC];
};
static_assert(sizeof(CClientStateRenderSlot) == 0x34A28, "CClientStateRenderSlot size");

struct IClientStatesMgr
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0;
    virtual int GetActiveSlot() = 0; // +0x28
};

struct ClientStatesMgrObj
{
    CClientStateRenderSlot m_Slots[4];
    FORCEINLINE IClientStatesMgr* AsIface() { return reinterpret_cast<IClientStatesMgr*>(this); }
};

struct IMaterialSystemCacheRender
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0; virtual void S13()=0;
    virtual void S14()=0;
    virtual void RegisterAsyncJob(void* pJob) = 0; // +0xA8
    virtual void S16()=0; virtual void S17()=0; virtual void S18()=0; virtual void S19()=0;
    virtual void S1A()=0; virtual void S1B()=0; virtual void S1C()=0; virtual void S1D()=0;
    virtual void S1E()=0; virtual void S1F()=0; virtual void S20()=0; virtual void S21()=0;
    virtual void S22()=0; virtual void S23()=0; virtual void S24()=0; virtual void S25()=0;
    virtual void S26()=0; virtual void S27()=0; virtual void S28()=0; virtual void S29()=0;
    virtual void S2A()=0; virtual void S2B()=0; virtual void S2C()=0; virtual void S2D()=0;
    virtual void S2E()=0; virtual void S2F()=0; virtual void S30()=0; virtual void S31()=0;
    virtual void S32()=0; virtual void S33()=0; virtual void S34()=0; virtual void S35()=0;
    virtual void S36()=0; virtual void S37()=0; virtual void S38()=0; virtual void S39()=0;
    virtual void S3A()=0; virtual void S3B()=0; virtual void S3C()=0; virtual void S3D()=0;
    virtual void S3E()=0; virtual void S3F()=0; virtual void S40()=0; virtual void S41()=0;
    virtual void S42()=0; virtual void S43()=0; virtual void S44()=0; virtual void S45()=0;
    virtual void S46()=0; virtual void S47()=0; virtual void S48()=0; virtual void S49()=0;
    virtual void S4A()=0; virtual void S4B()=0; virtual void S4C()=0;
    virtual void RegisterCacheCallbackA(void* fn) = 0; // +0x268
    virtual void S4E()=0;
    virtual void RegisterCacheCallbackB(void* fn) = 0; // +0x278
};

struct CMDLCacheObj
{
    u8 pad_00[0x68];
    u8 m_bFlags68; // +0x68
};

struct IBaseFileSystemRender
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0;
    virtual bool FileExists(const char* pFileName, const char* pPathID) = 0; // +0x50
};

struct FileSystemHolderRender
{
    u8 pad_00[0x08];
    FORCEINLINE IBaseFileSystemRender* AsBaseFS() { return reinterpret_cast<IBaseFileSystemRender*>(reinterpret_cast<u8*>(this) + 8); }
};

struct WorldEntRender
{
    u8    pad_00[0x10];
    void* m_pCollideable; // +0x10
};

struct StudioHdrRender
{
    u8  pad_00[0xC0];
    int m_nCountC0; // +0xC0
};

struct VirtualModelRender
{
    u8  pad_00[0x20];
    int m_nCount20; // +0x20
};

struct CStudioHdrWrap
{
    u8                  pad_00[0x08];
    StudioHdrRender*    m_pStudio;  // +0x08
    VirtualModelRender* m_pVirtual; // +0x10
};

struct IDataCacheSectionVtbl
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual void S10()=0; virtual void S11()=0; virtual void S12()=0;
    virtual bool AddEx(void* a2, void* a3, size_t a4, u32 a5, void* a6) = 0; // +0x98
};

struct CDataCacheObj
{
    u8  pad_00[0x08];
    u8  m_Sub[0x08];    // +0x08
    u64 m_nUsed;        // +0x10
    u64 m_nTarget;      // +0x18
};

struct IBSPPackImpl
{
    virtual void* V00() = 0; // +0x00
    virtual void S01()=0; virtual void S02()=0; virtual void S03()=0; virtual void S04()=0;
    virtual void* V28(void* a2) = 0; // +0x28
};

struct IMemAllocRender
{
    virtual void S00()=0;
    virtual void* Alloc(size_t sz) = 0; // +0x08
    virtual void S02()=0; virtual void S03()=0; virtual void S04()=0;
    virtual void Free(void* ptr) = 0;   // +0x28
    virtual void S06()=0; virtual void S07()=0; virtual void S08()=0; virtual void S09()=0;
    virtual void S0A()=0; virtual void S0B()=0; virtual void S0C()=0; virtual void S0D()=0;
    virtual void S0E()=0; virtual void S0F()=0; virtual void S10()=0; virtual void S11()=0;
    virtual void S12()=0; virtual void S13()=0; virtual void S14()=0;
    virtual void FlushMarked() = 0;     // +0xA8
    virtual void S16()=0; virtual void S17()=0; virtual void S18()=0; virtual void S19()=0;
    virtual void S1A()=0; virtual void S1B()=0;
    virtual void CompactAll() = 0;      // +0xE0
    virtual void S1D()=0; virtual void S1E()=0; virtual void S1F()=0;
    virtual void DumpStats() = 0;       // +0x100
};

struct VGuiBufferHolder
{
    u8* m_pBuf;   // +0x00
    u64 m_nSize;  // +0x08
    u8  pad_10[0x20];
    u8* m_pStart; // +0x30
};

struct VGuiAllocCtx
{
    u8                pad_00[0x08];
    void* (*(*m_ppfnAlloc))(void*, u32, u32); // +0x08 -> vtable-like fn ptr
    u8                pad_10[0x18];
    VGuiBufferHolder* m_pHolder; // +0x28
};

struct ConVarVGuiStr
{
    u8          pad_00[0x58];
    const char* m_pszString; // +0x58
};

struct bf_write_render
{
    u8* m_pData;   // +0x00
    u8  pad_08[8];
    int m_iCurBit; // +0x10
};

struct UtlVectorIntRender
{
    int* m_pData;  // +0x00
    u8   pad_08[0x10];
    int  m_nCount; // +0x18
};

struct PrecacheNodeRender
{
    u8                  pad_00[0x10];
    PrecacheNodeRender* m_pNext; // +0x10
};

struct CPrecacheSystemObj
{
    u8                  pad_00[0x08];
    PrecacheNodeRender* m_pHeads[16]; // +0x08
};

struct RenderStateBlock
{
    void** m_vtable;    // +0x00
    u64    m_q08;       // +0x08
    u64    m_q10;       // +0x10
    u64    m_q18;       // +0x18
    u64    m_q20;       // +0x20
    u16    m_w28;       // +0x28
    u8     pad_2A[6];
    u64    m_q30;       // +0x30
    u32    m_d38;       // +0x38
    u32    m_d3C;       // +0x3C
    u64    m_q40;       // +0x40
    u64    m_q48;       // +0x48
    u64    m_q50;       // +0x50
    u32    m_d58;       // +0x58
};

// ============================================================================
// Globals & External Helpers
// ============================================================================

extern u8                          g_bDedicatedRender;
extern void*                       g_StaticPropMgrVTable0[];
extern void*                       g_StaticPropMgrVTable1[];
extern void*                       g_IVModelInfoVTable[];
extern void*                       g_INetworkStringTableVTable[];
extern void*                       g_CTouchLinksServerVTable[];
extern IStudioRenderDecals*        g_pStudioRender;
extern u8*                         g_pBrushModelTable;
extern int                         g_nOverlayMode;
extern RTL_CRITICAL_SECTION_OPAQUE g_OverlayMutex;
extern OverlayTextNode*            g_pOverlayList;
extern OverlayShapeNode*           g_pOverlayShapeList;
extern u8                          g_bOverlayUseTick;
extern float                       g_flOverlayTickInterval;
extern int                         g_nOverlayTickCount;
extern float                       g_flOverlayCurTime;
extern IMDLCacheRender*            g_pMDLCacheRender;
extern ModelLoaderRenderObj        g_ModelLoaderRender;
extern IStringTableRender*         g_pServerModelTable;
extern ServerModelSlot             g_ServerModels[];
extern IClientDLLRender*           g_pClientDLLRender;
extern IGameUIRender*              g_pGameUIRender;
extern IVGuiRootRender*            g_pVGuiRootRender;
extern IVGuiSystemRender*          g_pVGuiSystemRender;
extern ISoundRender*               g_pSoundRender;
extern VGuiHolderObj*              g_pVGuiHolderObj;
extern EngineVGuiRenderObj         g_EngineVGuiRender;
extern ClientStatesMgrObj          g_ClientStatesRender;
extern float                       g_flRenderViewScale;
extern u32                         g_nRenderViewFlags;
extern float                       g_flRenderOriginX;
extern float                       g_flRenderOriginY;
extern float                       g_flRenderOriginZ;
extern u32                         g_nVGuiCvarFlags;
extern ConVarVGuiStr*              g_pVGuiCvar;
extern void*                       g_pMDLCacheTierGlobal;
extern u8                          g_MDLCacheDefaultGlobal[];
extern int                         g_nMDLCacheConnectCount;
extern IMaterialSystemCacheRender* g_pMatSysCacheRender;
extern IMaterialSystemCacheRender* g_pMatSysAsyncRender;
extern u8                          g_MDLCacheAllocObj[];
extern void*                       g_pMDLCacheGlobalPtr;
extern u64                         g_MDLCacheAsyncType;
extern WorldEntRender*             g_pWorldEntRender;
extern FileSystemHolderRender*     g_pFileSystemRender;
extern IBSPPackImpl*               g_pBSPPackImpl;
extern IMemAllocRender*            g_pMemAllocRender;

extern "C" {
void          StaticPropMgr_PreLevelInit(CStaticPropMgrObj* self);
void          StaticPropMgr_PostLevelInit(CStaticPropMgrObj* self);
int           ModelRender_ComputeGridIndex(const Vec3Render* pOrigin, int* pLeaf, u16* pCubemap);
void          EngineVGui_ShowMenuInternal(void* self, void* a2, const char* pszStr);
void          MDLCache_CallbackA();
void          MDLCache_CallbackB();
void          MDLCache_PostConnect();
u64           DataCache_FlushToTarget(void* pSub, u64 target);
IBSPPackImpl* BSPPack_CreateImpl(void* self, void* a2);
}

// ============================================================================
// Verified ModelRender, StaticPropMgr, ModelInfo, NetTable & DebugOverlay
// ============================================================================

// @decomp va=0x140291380 symbol=CStaticPropMgr_vfunc_4 status=cleaned name=CStaticPropMgr::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStaticPropMgr_vfunc_4(CStaticPropMgrObj* self)
{
    if (!g_bDedicatedRender)
    {
        StaticPropMgr_PreLevelInit(self);
        self->m_bDirty6D = 1;
        StaticPropMgr_PostLevelInit(self);
    }
}

// @decomp va=0x14028fb40 symbol=CStaticPropMgr_vfunc_7 status=cleaned name=CStaticPropMgr::vfunc_7 subsys=engine_core
extern "C" DECOMP_NOINLINE CStaticPropMgrObj* CStaticPropMgr_vfunc_7(CStaticPropMgrObj* self, u32 flags)
{
    self->m_vtable0 = g_StaticPropMgrVTable0;
    self->m_vtable1 = g_StaticPropMgrVTable1;
    if (flags & 1)
        RenderSizedDelete(self, 0x280);
    return self;
}

// @decomp va=0x140245070 symbol=CModelRender_vfunc_6 status=cleaned name=CModelRender::vfunc_6 subsys=engine_core
extern "C" DECOMP_NOINLINE void CModelRender_vfunc_6(CModelRenderObj* self, u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return;
    ModelInstanceEntry20* entry = &self->m_pInstances[handle];
    if (entry->m_pModel == entry->m_pRenderable->GetModel())
        g_pStudioRender->DestroyAllDecals(handle);
}

// @decomp va=0x140258590 symbol=CModelInfoClient_vfunc_30 status=cleaned name=CModelInfoClient::vfunc_30 subsys=engine_core
extern "C" DECOMP_NOINLINE int CModelInfoClient_vfunc_30(IModelInfoSelf* self, int modelIndex)
{
    EngineModelObj* pModel = (EngineModelObj*)self->GetModel(modelIndex);
    if (pModel)
    {
        switch (pModel->m_nType)
        {
        case 1:
        {
            u8* entry = g_pBrushModelTable + (s64)modelIndex * 0x48;
            IBrushMaterialInfo* info = *(IBrushMaterialInfo**)(entry - 0x48);
            if (!info)
                return 0;
            int* table = *(int**)(entry - 0x28);
            return table[info->m_nSlot];
        }
        case 3:
            return 1;
        default:
            return 0;
        }
    }
    return 0;
}

// @decomp va=0x140243760 symbol=CModelRender_vfunc_12 status=cleaned name=CModelRender::vfunc_12 subsys=engine_core
extern "C" DECOMP_NOINLINE void CModelRender_vfunc_12(void* /*self*/, ModelLightCacheKey* pKey, const Vec3Render* pOrigin)
{
    if (pKey->m_bValid)
    {
        float dx = pOrigin->x - pKey->m_vecOrigin.x;
        float dy = pOrigin->y - pKey->m_vecOrigin.y;
        float dz = pOrigin->z - pKey->m_vecOrigin.z;
        if (dy * dy + dx * dx + dz * dz < 16.0f)
            return;
    }
    pKey->m_bValid = 1;
    pKey->m_vecOrigin.x = pOrigin->x;
    pKey->m_vecOrigin.y = pOrigin->y;
    pKey->m_vecOrigin.z = pOrigin->z;
    int leaf = -1;
    pKey->m_nGridIndex = ModelRender_ComputeGridIndex(pOrigin, &leaf, &pKey->m_wCubemap);
}

// @decomp va=0x14025b4d0 symbol=CNetworkU64Table_vfunc_13 status=cleaned name=CNetworkU64Table::vfunc_13 subsys=engine_core
extern "C" bool CNetworkU64Table_vfunc_13(CNetworkU64Table* self, int idx, u64* pOut)
{
    if (idx < 0 || idx >= self->m_nCount)
        return false;

    *pOut = self->m_pEntries[idx].m_nValue;
    return true;
}

#pragma float_control(precise, on, push)
// @decomp va=0x1402095b0 symbol=CIVDebugOverlay_vfunc_28 status=cleaned name=CIVDebugOverlay::vfunc_28 subsys=engine_core
extern "C" void CIVDebugOverlay_vfunc_28(void* /*self*/)
{
    if (g_nOverlayMode == 3)
        return;

    EnterCriticalSection(&g_OverlayMutex);
    for (OverlayTextNode* p = g_pOverlayList; p; p = p->m_pNext)
    {
        if (p->m_flEndTime == 0.0f && p->m_nEndTick != -1)
        {
            p->m_nEndTick = 0;
        }
    }
    LeaveCriticalSection(&g_OverlayMutex);
}

#pragma float_control(pop)

// ============================================================================
// Scalar Deleting Destructors
// ============================================================================

// @decomp va=0x1402294e0 symbol=IVModelInfo_vfunc_0 status=cleaned name=IVModelInfo::vfunc_0 subsys=engine_core
extern "C" SimpleObjRender* IVModelInfo_vfunc_0(SimpleObjRender* self, u32 flags)
{
    self->m_vtable = g_IVModelInfoVTable;
    if (flags & 1)
        RenderSizedDelete(self, 8);
    return self;
}

// @decomp va=0x140229850 symbol=INetworkStringTable_vfunc_0 status=cleaned name=INetworkStringTable::vfunc_0 subsys=engine_core
extern "C" SimpleObjRender* INetworkStringTable_vfunc_0(SimpleObjRender* self, u32 flags)
{
    self->m_vtable = g_INetworkStringTableVTable;
    if (flags & 1)
        RenderSizedDelete(self, 8);
    return self;
}

// @decomp va=0x140259640 symbol=CTouchLinks_Server_vfunc_0 status=cleaned name=CTouchLinks_Server::vfunc_0 subsys=engine_core
extern "C" SimpleObjRender* CTouchLinks_Server_vfunc_0(SimpleObjRender* self, u32 flags)
{
    self->m_vtable = g_CTouchLinksServerVTable;
    if (flags & 1)
        RenderSizedDelete(self, 0x76D0);
    return self;
}

// ============================================================================
// CEngineVGui & VGui Forwarders
// ============================================================================

// @decomp va=0x1402821a0 symbol=CEngineVGui_vfunc_13 status=cleaned name=CEngineVGui::vfunc_13 subsys=engine_core
extern "C" void CEngineVGui_vfunc_13(void* /*self*/) { g_pVGuiRootRender->V9A0(); }

// @decomp va=0x140283640 symbol=CEngineVGui_vfunc_12 status=cleaned name=CEngineVGui::vfunc_12 subsys=engine_core
extern "C" void CEngineVGui_vfunc_12(void* /*self*/) { g_pVGuiSystemRender->V458(); }

// @decomp va=0x140285a00 symbol=CEngineVGui_vfunc_42 status=cleaned name=CEngineVGui::vfunc_42 subsys=engine_core
extern "C" void CEngineVGui_vfunc_42(void* /*self*/) { g_pGameUIRender->V80(); }

// @decomp va=0x140285a20 symbol=CEngineVGui_vfunc_43 status=cleaned name=CEngineVGui::vfunc_43 subsys=engine_core
extern "C" void CEngineVGui_vfunc_43(void* /*self*/) { g_pGameUIRender->V88(); }

// @decomp va=0x140285a40 symbol=CEngineVGui_vfunc_44 status=cleaned name=CEngineVGui::vfunc_44 subsys=engine_core
extern "C" void CEngineVGui_vfunc_44(void* /*self*/) { g_pGameUIRender->V90(); }

// @decomp va=0x140285a60 symbol=CEngineVGui_vfunc_45 status=cleaned name=CEngineVGui::vfunc_45 subsys=engine_core
extern "C" void CEngineVGui_vfunc_45(void* /*self*/) { g_pGameUIRender->V98(); }

// @decomp va=0x140285a80 symbol=CEngineVGui_vfunc_46 status=cleaned name=CEngineVGui::vfunc_46 subsys=engine_core
extern "C" void CEngineVGui_vfunc_46(void* /*self*/) { g_pGameUIRender->VA0(); }

// @decomp va=0x140285aa0 symbol=CEngineVGui_vfunc_47 status=cleaned name=CEngineVGui::vfunc_47 subsys=engine_core
extern "C" void CEngineVGui_vfunc_47(void* /*self*/) { g_pGameUIRender->VB0(); }

// @decomp va=0x140285ac0 symbol=CEngineVGui_vfunc_48 status=cleaned name=CEngineVGui::vfunc_48 subsys=engine_core
extern "C" void CEngineVGui_vfunc_48(void* /*self*/) { g_pGameUIRender->VA8(); }

// @decomp va=0x140285b40 symbol=CEngineVGui_vfunc_53 status=cleaned name=CEngineVGui::vfunc_53 subsys=engine_core
extern "C" void CEngineVGui_vfunc_53(void* /*self*/) { g_pGameUIRender->VE0(); }

// @decomp va=0x1402823b0 symbol=EngineVGui_NotifyClient status=cleaned name=EngineVGui_NotifyClient subsys=engine_core
extern "C" void EngineVGui_NotifyClient(void* pArg)
{
    g_pClientDLLRender->NotifyVGuiEvent(pArg);
}

// @decomp va=0x140283d70 symbol=EngineVGui_EmitSound0 status=cleaned name=EngineVGui_EmitSound0 subsys=engine_core
extern "C" void EngineVGui_EmitSound0(void* /*self*/, const VGuiSoundReq* req)
{
    g_pSoundRender->EmitUISound(req->m_pName, 0);
}

// @decomp va=0x140283d90 symbol=EngineVGui_EmitSoundFlag status=cleaned name=EngineVGui_EmitSoundFlag subsys=engine_core
extern "C" void EngineVGui_EmitSoundFlag(void* /*self*/, const VGuiSoundReq* req)
{
    g_pSoundRender->EmitUISound(req->m_pName, req->m_bFlag);
}

// ============================================================================
// ModelInfo, ModelLoader, MaterialProxyFactory & VRenderView
// ============================================================================

// @decomp va=0x1402581f0 symbol=CModelInfoClient_vfunc_25 status=cleaned name=CModelInfoClient::vfunc_25 subsys=engine_core
extern "C" void* CModelInfoClient_vfunc_25(void* /*self*/, u16 handle)
{
    return g_pMDLCacheRender->GetStudioHdr(handle, 0);
}

// @decomp va=0x140258160 symbol=CModelInfoClient_vfunc_12 status=cleaned name=CModelInfoClient::vfunc_12 subsys=engine_core
extern "C" int CModelInfoClient_vfunc_12(void* /*self*/, const EngineModelObj* pModel)
{
    if (pModel)
        return pModel->m_nType;
    return -1;
}

// @decomp va=0x140258180 symbol=CModelInfoClient_vfunc_13 status=cleaned name=CModelInfoClient::vfunc_13 subsys=engine_core
extern "C" void* CModelInfoClient_vfunc_13(void* /*self*/, const void* pModel)
{
    return g_ModelLoaderRender.AsIface()->GetExtraData(pModel);
}

// @decomp va=0x140258ba0 symbol=CModelInfoClient_vfunc_24 status=cleaned name=CModelInfoClient::vfunc_24 subsys=engine_core
extern "C" float CModelInfoClient_vfunc_24(void* /*self*/, const EngineModelObj* pModel)
{
    if (!pModel)
        return 0.0f;
    return pModel->m_flRadius;
}

// @decomp va=0x1402580a0 symbol=CModelInfoClient_vfunc_32 status=cleaned name=CModelInfoClient::vfunc_32 subsys=engine_core
extern "C" int CModelInfoClient_vfunc_32(void* /*self*/, const EngineModelObj* pModel)
{
    if (pModel->m_nType != 2)
        return 0;
    return pModel->m_nNum14C;
}

// @decomp va=0x1402580c0 symbol=CModelInfoClient_vfunc_33 status=cleaned name=CModelInfoClient::vfunc_33 subsys=engine_core
extern "C" int CModelInfoClient_vfunc_33(void* /*self*/, const EngineModelObj* pModel)
{
    if (pModel->m_nType != 2)
        return 0;
    return pModel->m_nNum150;
}

// @decomp va=0x140253320 symbol=Model_UnlockStudioHdr status=cleaned name=Model_UnlockStudioHdr subsys=engine_core
extern "C" void Model_UnlockStudioHdr(const EngineModelObj* pModel)
{
    if (pModel->m_bFlags108 & 2)
    {
        g_pMDLCacheRender->UnlockStudioHdr(pModel->m_wMdlHandle);
    }
}

// @decomp va=0x14024a0a0 symbol=CMaterialProxyFactory_vfunc_1 status=cleaned name=CMaterialProxyFactory::vfunc_1 subsys=engine_core
extern "C" void CMaterialProxyFactory_vfunc_1(void* /*self*/, IMaterialProxyVtbl* pProxy)
{
    if (pProxy)
        pProxy->Release();
}

// @decomp va=0x1402866d0 symbol=CVRenderView_vfunc_21 status=cleaned name=CVRenderView::vfunc_21 subsys=engine_core
extern "C" void CVRenderView_vfunc_21(void* /*self*/)
{
    g_EngineVGuiRender.AsIface()->VC8();
}

// @decomp va=0x140286710 symbol=CVRenderView_vfunc_17 status=cleaned name=CVRenderView::vfunc_17 subsys=engine_core
extern "C" int CVRenderView_vfunc_17(void* /*self*/)
{
    int slot = g_ClientStatesRender.AsIface()->GetActiveSlot();
    return g_ClientStatesRender.m_Slots[slot].m_nField178;
}

// @decomp va=0x1402867b0 symbol=CVRenderView_vfunc_16 status=cleaned name=CVRenderView::vfunc_16 subsys=engine_core
extern "C" u8 CVRenderView_vfunc_16(void* /*self*/)
{
    int slot = g_ClientStatesRender.AsIface()->GetActiveSlot();
    return g_ClientStatesRender.m_Slots[slot].m_bField172;
}

// ============================================================================
// Trace, ScriptLib, Precache & Utility Helpers
// ============================================================================

// @decomp va=0x140220de0 symbol=CEngineTraceServer_vfunc_11 status=cleaned name=CEngineTraceServer::vfunc_11 subsys=engine_core
extern "C" void* CEngineTraceServer_vfunc_11(void* /*self*/)
{
    if (g_pWorldEntRender)
        return g_pWorldEntRender->m_pCollideable;
    return nullptr;
}

// @decomp va=0x1401e1720 symbol=CScriptLib_vfunc_6 status=cleaned name=CScriptLib::vfunc_6 subsys=engine_core
extern "C" bool CScriptLib_vfunc_6(void* /*self*/, const char* pFileName)
{
    return g_pFileSystemRender->AsBaseFS()->FileExists(pFileName, nullptr);
}

// @decomp va=0x1401d1f60 symbol=Studio_GetPoseParamCount status=cleaned name=Studio_GetPoseParamCount subsys=engine_core
extern "C" int Studio_GetPoseParamCount(const CStudioHdrWrap* self)
{
    if (!self->m_pVirtual)
        return self->m_pStudio->m_nCountC0;
    return self->m_pVirtual->m_nCount20;
}

// @decomp va=0x1401bf650 symbol=Int_ClampPtr status=cleaned name=Int_ClampPtr subsys=engine_core
extern "C" int Int_ClampPtr(const int* pVal, const int* pMin, const int* pMax)
{
    int v = *pVal;
    if (v < *pMin)
        return *pMin;
    if (v > *pMax)
        return *pMax;
    return v;
}

// @decomp va=0x140222930 symbol=UtlVectorInt_Find status=cleaned name=UtlVectorInt_Find subsys=engine_core
extern "C" int UtlVectorInt_Find(const UtlVectorIntRender* self, const int* pVal)
{
    int count = self->m_nCount;
    for (int i = 0; i < count; ++i)
    {
        if (self->m_pData[i] == *pVal)
            return i;
    }
    return -1;
}

// @decomp va=0x1402a1930 symbol=CPrecacheSystem_PrecacheSystem_Register status=cleaned name=CPrecacheSystem::PrecacheSystem_Register subsys=engine_core
extern "C" void CPrecacheSystem_PrecacheSystem_Register(CPrecacheSystemObj* self, PrecacheNodeRender* pNode, int category)
{
    PrecacheNodeRender* pCur = self->m_pHeads[category];
    if (pCur)
    {
        for (PrecacheNodeRender* pNext = pCur->m_pNext; pNext; pNext = pNext->m_pNext)
        {
            pCur = pNext;
        }
        pCur->m_pNext = pNode;
    }
    else
    {
        self->m_pHeads[category] = pNode;
    }
}
