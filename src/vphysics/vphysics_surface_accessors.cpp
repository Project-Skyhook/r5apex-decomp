// Physics, MatSystemSurface, VTF, and client entity accessor helpers

#include "tier0/platform.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <stdarg.h>
#include <string.h>
#pragma intrinsic(strlen)

extern "C" {
    extern u8 g_MatSurfaceFlag1;
    extern u8 g_MatSurfaceFlag2;
    extern u8 g_MatSurfaceFlag3;
    extern u8 g_EventSystemSingleton[16];

    void MatSystemSurface_VFunc141(void* self, s32 a2, s32 a3);
    void MatSystemSurface_AdjTarget(void* self);
    void CPrediction_PredictedServerEventHandler(void* a1, void* a2, void* a3);
    void CHLClient_ForwardTarget_1406F0130(void* arg);
    void CHLClient_ForwardTarget_14091A230(void* arg);
    void CHLClient_ForwardR9Target(void* a1, void* a2, void* a3);
}

// @decomp va=0x140544be0 symbol=CMatSystemSurface_SetDrawOffset status=cleaned name=CMatSystemSurface::vfunc_26 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetDrawOffset(u8* self, s32 x, s32 y)
{
    *reinterpret_cast<s32*>(self + 0x40) = x;
    *reinterpret_cast<s32*>(self + 0x44) = y;
}

// @decomp va=0x140545a00 symbol=CMatSystemSurface_GetFlag10280 status=cleaned name=CMatSystemSurface::vfunc_173 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_GetFlag10280(const u8* self) { return *reinterpret_cast<const bool*>(self + 0x10280); }

// @decomp va=0x140545a10 symbol=CMatSystemSurface_GetFlag1028C status=cleaned name=CMatSystemSurface::vfunc_174 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_GetFlag1028C(const u8* self) { return *reinterpret_cast<const bool*>(self + 0x1028C); }

// @decomp va=0x140546090 symbol=CMatSystemSurface_SetPtr10198 status=cleaned name=CMatSystemSurface::vfunc_194 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetPtr10198(u8* self, void* ptr) { *reinterpret_cast<void**>(self + 0x10198) = ptr; }

// @decomp va=0x1405468c0 symbol=CMatSystemSurface_GetGlobalFlag1 status=cleaned name=CMatSystemSurface::vfunc_187 subsys=physics
extern "C" DECOMP_NOINLINE u8 CMatSystemSurface_GetGlobalFlag1() { return g_MatSurfaceFlag1; }

// @decomp va=0x140546cb0 symbol=CMatSystemSurface_CallVFunc141 status=cleaned name=CMatSystemSurface::vfunc_113 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_CallVFunc141(void* self, s32 a2) { MatSystemSurface_VFunc141(self, a2, 0); }

// @decomp va=0x140548500 symbol=CMatSystemSurface_GetGlobalFlag2 status=cleaned name=CMatSystemSurface::vfunc_131 subsys=physics
extern "C" DECOMP_NOINLINE u8 CMatSystemSurface_GetGlobalFlag2() { return g_MatSurfaceFlag2; }

// @decomp va=0x140549b40 symbol=CMatSystemSurface_GetGlobalFlag3 status=cleaned name=CMatSystemSurface::vfunc_181 subsys=physics
extern "C" DECOMP_NOINLINE u8 CMatSystemSurface_GetGlobalFlag3() { return g_MatSurfaceFlag3; }

// @decomp va=0x140589730 symbol=IVP_Material_Simple_GetName status=cleaned name=IVP_Material_Simple::vfunc_6 subsys=physics
extern "C" DECOMP_NOINLINE const char* IVP_Material_Simple_GetName() { return "Simple material"; }

// @decomp va=0x14058ae10 symbol=CPhysCollideCompactSurface_GetFlags status=cleaned name=CPhysCollideCompactSurface::vfunc_5 subsys=physics
extern "C" DECOMP_NOINLINE s32 CPhysCollideCompactSurface_GetFlags(const u8* self)
{
    const u8* p = *reinterpret_cast<const u8* const*>(self + 8);
    return *reinterpret_cast<const s32*>(p + 0x24);
}

// @decomp va=0x14058f730 symbol=CPhysicsSurfaceProps_GetPtrB0 status=cleaned name=CPhysicsSurfaceProps::vfunc_13 subsys=physics
extern "C" DECOMP_NOINLINE void* CPhysicsSurfaceProps_GetPtrB0(u8* self) { return self + 0xB0; }

// @decomp va=0x14059bc10 symbol=CEventSystem_GetSingleton status=cleaned name=CEventSystem_GetSingleton subsys=physics
extern "C" DECOMP_NOINLINE void* CEventSystem_GetSingleton() { return g_EventSystemSingleton; }

// @decomp va=0x1405a3250 symbol=CVTFTexture_IsVolumeTexture status=cleaned name=CVTFTexture::vfunc_33 subsys=physics
extern "C" DECOMP_NOINLINE bool CVTFTexture_IsVolumeTexture(const u8* self) { return *reinterpret_cast<const s32*>(self + 0x18) > 1; }

// @decomp va=0x1405a8920 symbol=CClientLeafSystem_GetName status=cleaned name=CClientLeafSystem::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE const char* CClientLeafSystem_GetName() { return "CClientLeafSystem"; }

// @decomp va=0x1405a92f0 symbol=ClientEnt_GetPtrC0 status=cleaned name=shared_vfunc_5a92f0 subsys=physics
extern "C" DECOMP_NOINLINE void* ClientEnt_GetPtrC0(u8* self) { return self + 0xC0; }

// @decomp va=0x1405a9330 symbol=ClientEnt_GetPtr458 status=cleaned name=shared_vfunc_5a9330 subsys=physics
extern "C" DECOMP_NOINLINE void* ClientEnt_GetPtr458(u8* self) { return self + 0x458; }

// @decomp va=0x1405a9550 symbol=ClientEnt_IsZero38 status=cleaned name=ClientEnt_IsZero38 subsys=physics
extern "C" DECOMP_NOINLINE bool ClientEnt_IsZero38(const u8* self) { return *reinterpret_cast<const s32*>(self + 0x38) == 0; }

// @decomp va=0x1405a9930 symbol=ClientEnt_GetPtr41C status=cleaned name=ClientEnt_GetPtr41C subsys=physics
extern "C" DECOMP_NOINLINE void* ClientEnt_GetPtr41C(u8* self) { return self + 0x41C; }

// @decomp va=0x1405a9940 symbol=ClientEnt_GetPtr732 status=cleaned name=shared_vfunc_5a9940 subsys=physics
extern "C" DECOMP_NOINLINE void* ClientEnt_GetPtr732(u8* self) { return self + 0x732; }

// @decomp va=0x1405a9970 symbol=ClientEnt_GetPtr521 status=cleaned name=ClientEnt_GetPtr521 subsys=physics
extern "C" DECOMP_NOINLINE void* ClientEnt_GetPtr521(u8* self) { return self + 0x521; }

// @decomp va=0x1405a9ab0 symbol=ClientEnt_GetU16_E3C status=cleaned name=shared_vfunc_5a9ab0 subsys=physics
extern "C" DECOMP_NOINLINE u16 ClientEnt_GetU16_E3C(const u8* self) { return *reinterpret_cast<const u16*>(self + 0xE3C); }

// @decomp va=0x1405a9af0 symbol=ClientEnt_GetU8_F00 status=cleaned name=shared_vfunc_5a9af0 subsys=physics
extern "C" DECOMP_NOINLINE u8 ClientEnt_GetU8_F00(const u8* self) { return *(self + 0xF00); }

// @decomp va=0x1405a9f20 symbol=ClientEnt_GetPtr1768 status=cleaned name=shared_vfunc_5a9f20 subsys=physics
extern "C" DECOMP_NOINLINE void* ClientEnt_GetPtr1768(u8* self) { return self + 0x1768; }

// @decomp va=0x1405aa030 symbol=ClientEnt_GetU8_2604 status=cleaned name=ClientEnt_GetU8_2604 subsys=physics
extern "C" DECOMP_NOINLINE u8 ClientEnt_GetU8_2604(const u8* self) { return *(self + 0x2604); }

// @decomp va=0x1405aa050 symbol=ClientEnt_GetU8_3094 status=cleaned name=ClientEnt_GetU8_3094 subsys=physics
extern "C" DECOMP_NOINLINE u8 ClientEnt_GetU8_3094(const u8* self) { return *(self + 0x3094); }

// @decomp va=0x1405aa1e0 symbol=ClientEnt_GetU8_1C18 status=cleaned name=ClientEnt_GetU8_1C18 subsys=physics
extern "C" DECOMP_NOINLINE u8 ClientEnt_GetU8_1C18(const u8* self) { return *(self + 0x1C18); }

// @decomp va=0x1405aa210 symbol=ClientEnt_GetU8_21A0 status=cleaned name=ClientEnt_GetU8_21A0 subsys=physics
extern "C" DECOMP_NOINLINE u8 ClientEnt_GetU8_21A0(const u8* self) { return *(self + 0x21A0); }

// @decomp va=0x1405aa230 symbol=CPlayer_GetU8_2800 status=cleaned name=C_Player::vfunc_271 subsys=physics
extern "C" DECOMP_NOINLINE u8 CPlayer_GetU8_2800(const u8* self) { return *(self + 0x2800); }

// @decomp va=0x1405aa2b0 symbol=CPlayer_GetPtr2770 status=cleaned name=C_Player::vfunc_272 subsys=physics
extern "C" DECOMP_NOINLINE void* CPlayer_GetPtr2770(u8* self) { return self + 0x2770; }

// @decomp va=0x1405aa2c0 symbol=CPlayer_GetU8_2A68 status=cleaned name=CPlayer_GetU8_2A68 subsys=physics
extern "C" DECOMP_NOINLINE u8 CPlayer_GetU8_2A68(const u8* self) { return *(self + 0x2A68); }

// @decomp va=0x1405aa2d0 symbol=CPlayer_GetU8_2A73 status=cleaned name=CPlayer_GetU8_2A73 subsys=physics
extern "C" DECOMP_NOINLINE u8 CPlayer_GetU8_2A73(const u8* self) { return *(self + 0x2A73); }

// @decomp va=0x1405aa2f0 symbol=CPlayer_GetU8_2A7C status=cleaned name=CPlayer_GetU8_2A7C subsys=physics
extern "C" DECOMP_NOINLINE u8 CPlayer_GetU8_2A7C(const u8* self) { return *(self + 0x2A7C); }

// @decomp va=0x1405aa380 symbol=CPlayer_GetU8_31A8 status=cleaned name=CPlayer_GetU8_31A8 subsys=physics
extern "C" DECOMP_NOINLINE u8 CPlayer_GetU8_31A8(const u8* self) { return *(self + 0x31A8); }

// @decomp va=0x1405aa390 symbol=CPlayer_GetU8_2815 status=cleaned name=CPlayer_GetU8_2815 subsys=physics
extern "C" DECOMP_NOINLINE u8 CPlayer_GetU8_2815(const u8* self) { return *(self + 0x2815); }

// @decomp va=0x1405aa3a0 symbol=CPlayer_GetPtr21A9 status=cleaned name=CPlayer_GetPtr21A9 subsys=physics
extern "C" DECOMP_NOINLINE void* CPlayer_GetPtr21A9(u8* self) { return self + 0x21A9; }

// @decomp va=0x1405aa3b0 symbol=CPlayer_GetPtr21F9 status=cleaned name=CPlayer_GetPtr21F9 subsys=physics
extern "C" DECOMP_NOINLINE void* CPlayer_GetPtr21F9(u8* self) { return self + 0x21F9; }

// @decomp va=0x1405acd10 symbol=ClientEnt_GetU8_1A10 status=cleaned name=shared_vfunc_5acd10 subsys=physics
extern "C" DECOMP_NOINLINE u8 ClientEnt_GetU8_1A10(const u8* self) { return *(self + 0x1A10); }

// @decomp va=0x1405ace30 symbol=ClientEnt_GetU8_D6C status=cleaned name=ClientEnt_GetU8_D6C subsys=physics
extern "C" DECOMP_NOINLINE u8 ClientEnt_GetU8_D6C(const u8* self) { return *(self + 0xD6C); }

// @decomp va=0x1405acec0 symbol=ClientEnt_GetU8_D78 status=cleaned name=ClientEnt_GetU8_D78 subsys=physics
extern "C" DECOMP_NOINLINE u8 ClientEnt_GetU8_D78(const u8* self) { return *(self + 0xD78); }

// @decomp va=0x1405aced0 symbol=ClientEnt_GetU8_D79 status=cleaned name=ClientEnt_GetU8_D79 subsys=physics
extern "C" DECOMP_NOINLINE u8 ClientEnt_GetU8_D79(const u8* self) { return *(self + 0xD79); }

// @decomp va=0x1405ad610 symbol=CAimAssistTargets_GetName status=cleaned name=CAimAssistTargets::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE const char* CAimAssistTargets_GetName() { return "CAimAssistTargets"; }

// @decomp va=0x1405b2c60 symbol=GamepadCurvePanel_GetName status=cleaned name=GamepadCurvePanel_GetName subsys=physics
extern "C" DECOMP_NOINLINE const char* GamepadCurvePanel_GetName() { return "GamepadCurvePanel"; }

// @decomp va=0x1405b3490 symbol=GamepadDeadzonesPanel_GetName status=cleaned name=GamepadDeadzonesPanel_GetName subsys=physics
extern "C" DECOMP_NOINLINE const char* GamepadDeadzonesPanel_GetName() { return "GamepadDeadzonesPanel"; }

// @decomp va=0x1405b8df0 symbol=CClientThinkList_GetName status=cleaned name=CClientThinkList::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE const char* CClientThinkList_GetName() { return "CClientThinkList"; }

// @decomp va=0x1405b8e00 symbol=TempEnt_GetName status=cleaned name=shared_vfunc_5b8e00 subsys=physics
extern "C" DECOMP_NOINLINE const char* TempEnt_GetName() { return "temp ent"; }

// @decomp va=0x1405b8e10 symbol=TempEntModel_GetName status=cleaned name=shared_vfunc_5b8e10 subsys=physics
extern "C" DECOMP_NOINLINE const char* TempEntModel_GetName() { return "temp ent model"; }

// @decomp va=0x1405b8ff0 symbol=ClientEnt_GetU8_12F2 status=cleaned name=shared_vfunc_5b8ff0 subsys=physics
extern "C" DECOMP_NOINLINE u8 ClientEnt_GetU8_12F2(const u8* self) { return *(self + 0x12F2); }

// @decomp va=0x1405b90f0 symbol=ClientEnt_GetPtr1340 status=cleaned name=shared_vfunc_5b90f0 subsys=physics
extern "C" DECOMP_NOINLINE void* ClientEnt_GetPtr1340(u8* self) { return self + 0x1340; }

// @decomp va=0x1405b91b0 symbol=FullscreenViewport_GetPtr368 status=cleaned name=FullscreenViewport::vfunc_275 subsys=physics
extern "C" DECOMP_NOINLINE void* FullscreenViewport_GetPtr368(const u8* self) { return *reinterpret_cast<void* const*>(self + 0x368); }

// @decomp va=0x1405b92d0 symbol=ClientModeShared_GetName status=cleaned name=ClientModeShared_GetName subsys=physics
extern "C" DECOMP_NOINLINE const char* ClientModeShared_GetName() { return "ClientModeShared"; }

// @decomp va=0x1405b9640 symbol=Client_ForwardPredictedEvent status=cleaned name=Client_ForwardPredictedEvent subsys=physics
extern "C" DECOMP_NOINLINE void Client_ForwardPredictedEvent(void* a1, void* a2) { CPrediction_PredictedServerEventHandler(a1, a2, a1); }

// @decomp va=0x1405bac80 symbol=CHLClient_VFunc98 status=cleaned name=CHLClient::vfunc_98 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_VFunc98(void* unused, void* arg) { (void)unused; CHLClient_ForwardTarget_1406F0130(arg); }

// @decomp va=0x1405bb500 symbol=CHLClient_InitPvsThunk status=cleaned name=CHLClient::vfunc_7 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_InitPvsThunk(void* unused, void* arg) { (void)unused; CHLClient_ForwardTarget_14091A230(arg); }

// @decomp va=0x1405bd520 symbol=Client_ForwardR9Thunk status=cleaned name=Client_ForwardR9Thunk subsys=physics
extern "C" DECOMP_NOINLINE void Client_ForwardR9Thunk(void* a1, void* unused, void* a3, void* a4) { (void)unused; CHLClient_ForwardR9Target(a1, a4, a3); }

// @decomp va=0x140547240 symbol=CMatSystemSurface_GetF32_10248 status=cleaned name=CMatSystemSurface::vfunc_143 subsys=physics
extern "C" DECOMP_NOINLINE f32 CMatSystemSurface_GetF32_10248(const u8* self) { return *reinterpret_cast<const f32*>(self + 0x10248); }

// ---------------------------------------------------------------------------
// Surface props, packed physics parser, and compact surface collision ops
// ---------------------------------------------------------------------------

struct PackedParserEntry
{
    u16 kind;
    u16 type;
    u16 index;
    u16 pad06;
};

struct PackedParserTableEntry
{
    const char* name;
    const char* const* subNames;
    u64 pad10;
};

struct CVPhysicsPackedParserObj
{
    u8 _pad00[0x10];
    PackedParserEntry* m_pEntries; // +0x10
    u16* m_pNameOffsets;           // +0x18
    const char* m_pStrings;        // +0x20
    u32 _pad28;
    s32 m_nCurrentIdx;             // +0x2C
};

class IPhysicsKeyHandlerVtbl
{
public:
    virtual void Slot0() = 0;
    virtual void SetDefaults(void* pOut) = 0; // +0x08
};

struct SurfacePropEntry
{
    u8 _pad00[0x10];
    u16 m_nameSym;      // +0x10
    u16 _pad12;
    f32 m_density;      // +0x14
    f32 m_thickness;    // +0x18
    f32 m_friction;     // +0x1C
    f32 m_elasticity;   // +0x20
    u8 _pad24[0x54];
};
static_assert(sizeof(SurfacePropEntry) == 0x78, "SurfacePropEntry size");

struct CPhysicsSurfacePropsObj
{
    void* _vftable;
    u8 m_stringTable[0x68];        // +0x08
    SurfacePropEntry* m_pProps;    // +0x70
    u8 _pad78[0x10];
    s32 m_nCount;                  // +0x88
    u8 _pad8C[0x140];
    s32 m_nDefaultIndex;           // +0x1CC
};

struct CompactTreeNode
{
    s32 offset_right_node;    // +0x00
    s32 offset_compact_ledge; // +0x04
    u8 _pad08[0x14];
};
static_assert(sizeof(CompactTreeNode) == 0x1C, "CompactTreeNode size");

struct CompactTreeStats
{
    bool hasLedge;
    u8 _pad01[3];
    s32 leafCount;
};

struct CompactSurfaceHdr
{
    u8 _pad00[0x20];
    s32 offset_ledgetree_root; // +0x20
};

struct CPhysCollideCompactSurfaceObj
{
    u8 _pad00[0x10];
    CompactSurfaceHdr* m_pSurface; // +0x10
};

struct RenderCmd50
{
    void (__fastcall* fn)(void* data, u32 a2, u32 a3, u32 a4, f32 a5, f32 a6, f32 a7, f32 a8, f32 a9); // +0x00
    u8 data[0x28]; // +0x08
    u32 a2;        // +0x30
    u32 a3;        // +0x34
    u32 a4;        // +0x38
    f32 a5;        // +0x3C
    f32 a6;        // +0x40
    f32 a7;        // +0x44
    f32 a8;        // +0x48
    f32 a9;        // +0x4C
};

struct RenderCmdStreamObj
{
    u8 _pad00[0x08];
    u8* m_pBase;    // +0x08
    u32 _pad10;
    u32 m_nOffset;  // +0x14
};

struct VTFImageFormatInfo
{
    u8 _pad00[8];
    u8 bytesPerBlock; // +0x08
    u8 _pad09[6];
    u8 flags;         // +0x0F (bit 0 = compressed)
};
static_assert(sizeof(VTFImageFormatInfo) == 0x10, "VTFImageFormatInfo size");

struct CVTFTextureObj
{
    void** _vftable;
    u8 _pad08[0x08];
    s32 width;        // +0x10
    s32 height;       // +0x14
    s32 depth;        // +0x18
    s32 imageFormat;  // +0x1C
    u8 _pad20[0x0C];
    s32 field2C;      // +0x2C
    u8 _pad30[0x08];
    void* field38;    // +0x38
    u8 _pad40[0xC0];
    u32 lodInfo[9];   // +0x100 (0x24 bytes)
};

struct ColorCorrectionEntry
{
    void* handle;     // +0x00
    u8 _pad08[6];
    u8 ready;         // +0x0E
    u8 _pad0F;
};
static_assert(sizeof(ColorCorrectionEntry) == 0x10, "ColorCorrectionEntry size");

struct CEntityListSlot
{
    void* entity;     // +0x00
    u32 serial;       // +0x08
    u32 pad0C;
    u64 pad10;
    u64 pad18;
};
static_assert(sizeof(CEntityListSlot) == 0x20, "CEntityListSlot size");

struct SurfacePropData20
{
    f32 density;
    f32 thickness;
    f32 friction;
    f32 elasticity;
    u32 extra;
};

struct QHullSetT
{
    s32 maxsize;
    u32 pad04;
    void* e[1];
};

struct QHullSetSizeTail
{
    s32 size;
};

struct Vec3F
{
    f32 x;
    f32 y;
    f32 z;
};

struct Vec4F
{
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

struct IVP_VHashObj
{
    s32 sizeKey;  // +0x00
    u32 sizeMask; // +0x04
};

struct MatSurfaceFontEntry
{
    void* key;
    u8 data[0x100];
};
static_assert(sizeof(MatSurfaceFontEntry) == 0x108, "MatSurfaceFontEntry size");

struct RenderCmd28
{
    void (__fastcall* fn)(void* a1, u32 a2, u32 a3, u32 a4, u32 a5, f32 a6);
    void* a1;
    u32 a2;
    u32 a3;
    u32 a4;
    u32 a5;
    f32 a6;
};

struct RenderCmd30
{
    void (__fastcall* fn)(void* a1, void* a2, u32 a3, f32 a4);
    u8 a1[0x10];
    u8 a2[0x10];
    u32 a3;
    f32 a4;
};

struct RenderCmd20
{
    void (__fastcall* fn)(u32 a1, void* a2, u32 a3, f32 a4);
    u32 a1;
    u32 pad0C;
    void* a2;
    u32 a3;
    f32 a4;
};

struct StringViewObj
{
    const char* ptr; // +0x00
    u64 len;         // +0x08
    u64 f10;
    u64 f18;
    u64 f20;
    u32 f28;
};

struct ClientCompareEntry
{
    u32 pad00;
    u8 flag;   // +0x04
    u8 pad05[3];
    f32 score; // +0x08
};

struct PolyConvexBuildParams
{
    u32 f00;
    u16 f04;
    u16 pad06;
    f32 f08;
    u32 pad0C;
    u64 f10;
};

struct IVP_DispatchObj
{
    u16 pad00;
    u16 kind; // +0x02
    u32 pad04;
    void** payload; // +0x08
};

struct MatSysGlobalObj
{
    void (__fastcall** vft)(void* self, void* a2, void* a3, void* a4, u32 a5, u32 a6, u32 a7);
};

class IClientBlurHost
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0;
    virtual void Slot3() = 0; virtual void Slot4() = 0; virtual void Slot5() = 0;
    virtual IClientBlurHost* GetActivePanel() = 0; // +0x30
    virtual void Slot7() = 0; virtual void Slot8() = 0; virtual void Slot9() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual bool WantsBlur() = 0; // +0x70
};

class IConCmdBase
{
public:
    virtual void Slot0() = 0;
    virtual bool IsCommand() = 0; // +0x08
};

class IClientGlobalMgr
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0;
    virtual void Slot3() = 0; virtual void Slot4() = 0; virtual void Slot5() = 0;
    virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Call40(u32 a1, void* a2, s32 a3, void* a4) = 0; // +0x40
};

class IClientVFunc288
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0;
    virtual void GetState(void* outA, void* outB, void* outC) = 0; // +0x288
};

struct ColorCorrectionMgrGlobal
{
    u64 header;
    ColorCorrectionEntry entries[64];
};

extern "C" {
    extern PackedParserTableEntry g_PackedParserNames[7];
    extern VTFImageFormatInfo g_VTFImageFormats[64];
    extern u32 g_IVPCrcTable[256];
    extern s32 g_qhNumPoints;
    extern s32 g_qhHullDim;
    extern f64* g_qhFirstPoint;
    extern QHullSetT* g_qhOtherPoints;
    extern ColorCorrectionMgrGlobal g_ColorCorrectionMgr;
    extern void* g_pVGuiInput;
    extern void* g_pTitanVft0;
    extern void* g_pTitanVft1;
    extern void* g_pTitanVft2;
    extern void* g_pTitanVft3;
    extern void* g_pTitanVft4;
    extern void* g_pEventSystemVftDtor;
    extern void* g_pEventSystemBaseVft;
    extern void (__fastcall* g_pfnDeleteCriticalSection)(void*);
    extern void (__fastcall* g_pfnEventSysLog)(const char*, s32);
    extern s32 (__fastcall* g_pfnWideCharToMultiByte)(u32, u32, const void*, s32, char*, s32, const char*, s32*);
    extern s32 (__fastcall* g_pfnPeekNamedPipe)(void*, void*, u32, u32*, u32*, u32*);
    extern s32 (__fastcall* g_pfnWriteFile)(void*, const void*, u32, u32*, void*);
    extern void* g_pCvarDefault;
    extern void* g_pCvarGlobalPtr;
    extern s32 g_nCvarConnectCount;
    extern void* g_pCvarStaticPtr;
    extern void* g_pCvarInterface;
    extern s32 g_nClientInitCount;
    extern void** g_ppClientInitList;
    extern f32 g_flInchesToMeters;
    extern f32 g_flMetersToInches;
    extern IClientBlurHost* g_pClientBlurHost;
    extern MatSysGlobalObj g_MatSysGlobal;
    extern IClientGlobalMgr* g_pClientGlobalMgr;
    extern CEntityListSlot g_EntityListSlots[65536];
    extern s32 g_QHullIdList[28];
    extern u8 g_ClientStateA[64];
    extern u8 g_ClientStateB[64];
    extern u8 g_ClientStateC[64];
    extern void* g_pClientInputSingleton;
    extern u8 g_ClientPropTable[64 * 0x3EF8];
    extern u8 g_ClientPropDirty;

    void* VPhys_memset(void* dst, s32 val, size_t n);
    void* VPhys_memcpy(void* dst, const void* src, size_t n);
    const char* SurfaceProps_GetString(void* pSymTable, const u16* pSym);
    void CPhysCollideCompactSurface_CountNodes_Ext(void* self, CompactTreeStats* stats, CompactTreeNode* node);
    s32 VPhys_stricmp(const char* a, const char* b);
    void CAnimatedEntityTextureProxy_OnBind(void* self, void* ent);
    s32 qh_setsize_ext(QHullSetT* set);
    __m128 VPhys_ConvertSRGBToLinear(const __m128* v);
    void CEventSystem_UninitList(void* list);
    void CEventSystem_FreeTable(void* list);
    s32 CColorCorrectionMgr_PollHandle(void* mgr, void* handle);
    void VPhys_Warning(const char* msg);
    void C_BaseEntity_CtorBase(void* self);
    void Client_SetPropString(s32 idx, const char* val);
    void CHLClient_EnterLock(void* self, s32 a2, s32 a3);
    void CHLClient_LeaveLock();
    u32 VPhys_MurmurHash(const char* s, u64 len, u32 seed);
    u8* CEventSystem_FindOrCreate(void* table, u32 hash, const char** namePtr);
    void** COM_GetPrintMessageBuffer_Ext();
    void VPhys_PrintMessage(void* buf, void* a2, const char* fmt, s32 a4, va_list ap);
    void CCvar_InitExt(s32 a1, s32 a2);
    void ClientInit_CallItem(void* item);
    void* CPhysicsCollision_PolyFromConvex_Ext(void* self, void* pConvex, s32 count, PolyConvexBuildParams* params);
    IConCmdBase* CCvar_FindBase(void* table, const char* name);
    bool Client_ParseToken(const char* s, void* outBuf);
    void VPhys_Error(const char* fmt, const char* arg);
    s32 IVP_DispatchTargetA(void* a, void* b, void* c);
    s32 IVP_DispatchTargetB(void* self);
}

// @decomp va=0x1405a88c0 symbol=FNV1a_HashLowerDot status=cleaned name=FNV1a_HashLowerDot subsys=physics
extern "C" DECOMP_NOINLINE u64 FNV1a_HashLowerDot(u64 hash, const char* str)
{
    u8 c = static_cast<u8>(*str);
    while (c != 0)
    {
        if (static_cast<u8>(c - 'A') <= 25u)
            c += 0x20;
        else if (c == '.')
            c = '_';
        hash = (hash * 0x100000001B3ULL) ^ c;
        c = static_cast<u8>(*++str);
    }
    return hash;
}

// @decomp va=0x140584080 symbol=qh_setindex status=cleaned name=qh_setindex subsys=physics
extern "C" DECOMP_NOINLINE s32 qh_setindex(QHullSetT* set, void* elem)
{
    s32 maxsize = set->maxsize;
    s32 size = *reinterpret_cast<s32*>(&set->e[maxsize]);
    s32 count = (size != 0) ? (size - 1) : maxsize;
    if (count <= maxsize)
    {
        void** p = set->e;
        for (s32 i = 0; i < count; ++i)
        {
            if (*p++ == elem)
                return i;
        }
    }
    return -1;
}

// @decomp va=0x1405bd4e0 symbol=Client_ParseOrError status=cleaned name=Client_ParseOrError subsys=physics
extern "C" DECOMP_NOINLINE void Client_ParseOrError(void* a1, void* a2, void* a3, const char* str)
{
    (void)a1; (void)a2; (void)a3;
    bool ok;
    {
        u8 buf[16];
        ok = Client_ParseToken(str, buf);
    }
    if (!ok)
    {
        VPhys_Error("Error reading weapon data file for: %s\n", str);
    }
}

// @decomp va=0x1405accc0 symbol=CClientEntityList_GetEntityFromHandle status=cleaned name=CClientEntityList::vfunc_3 subsys=physics
extern "C" DECOMP_NOINLINE void* CClientEntityList_GetEntityFromHandle(const u8* self, const u32* pHandle)
{
    u32 h = *pHandle;
    if (h != 0xFFFFFFFFu)
    {
        const CEntityListSlot* slots = reinterpret_cast<const CEntityListSlot*>(self - 0x280050);
        const CEntityListSlot* slot = &slots[static_cast<u16>(h)];
        if (slot->serial == (h >> 16))
            return slot->entity;
    }
    return nullptr;
}

// ---------------------------------------------------------------------------
// Extended physics, QHull, CVar, VTF, MatSystemSurface, and client helpers
// ---------------------------------------------------------------------------

struct CVarIterBucketTable
{
    void** buckets; // +0x00
    u8 _pad08[0x10];
    s32 count;      // +0x18
};

struct CVarIterResult
{
    s32 index;
    u32 pad04;
    void* item;
};

struct CVarIteratorObj
{
    u8 _pad00[0x10];
    CVarIterBucketTable* table; // +0x10
    CVarIterResult cur;         // +0x18
};

struct UtlListNode10
{
    u8 _pad00[0x10];
    UtlListNode10* prev; // +0x10
    UtlListNode10* next; // +0x18
};

struct UtlListNode08
{
    u8 _pad00[0x08];
    UtlListNode08* prev; // +0x08
    UtlListNode08* next; // +0x10
};

struct UtlLinkedListHdr
{
    u8 _pad00[0x18];
    void* head;      // +0x18
    void* tail;      // +0x20
    u8 _pad28[0x08];
    u64 count;       // +0x30
    u8 _pad38[0x08];
    u8 slabState[16];// +0x40
};

struct SlabChunk
{
    SlabChunk* next; // +0x00
    s64 count;       // +0x08
    u8 data[1];      // +0x10 (32-byte elements)
};

struct SlabStateObj
{
    SlabChunk* chunk; // +0x00
    s64 curIndex;     // +0x08
};

struct QHullVertexNode
{
    QHullVertexNode* next; // +0x00
    QHullVertexNode* prev; // +0x08
    u8 _pad10[0x14];
    u32 idFlags;           // +0x24
};

struct QHullFacetNode
{
    u8 _pad00[0x30];
    QHullFacetNode* prev;  // +0x30
    QHullFacetNode* next;  // +0x38
    u8 _pad40[0x2C];
    u32 id;                // +0x6C
};

struct ClientHashEntry32
{
    u64 key;      // +0x00
    u64 pad08;    // +0x08
    void* valPtr; // +0x10
    u64 pad18;    // +0x18
};
static_assert(sizeof(ClientHashEntry32) == 0x20, "ClientHashEntry32 size");

struct ClientHashTableObj
{
    u8 _pad00[0x1000];
    ClientHashEntry32 entries[0x40000];
};

struct CVarQueuedEntry
{
    void* cvar;     // +0x00
    s32 type;       // +0x08
    u8 _pad0C[0x0C];
    u8 strObj[0x20];// +0x18
};
static_assert(sizeof(CVarQueuedEntry) == 0x38, "CVarQueuedEntry size");

struct MatTexNode20
{
    u8 _pad00[0x0C];
    s32 width;  // +0x0C
    s32 height; // +0x10
};
static_assert(sizeof(MatTexNode20) == 0x14, "MatTexNode20 size");

struct MatTexKey12
{
    s32 id;
    u64 zero;
};

struct IVP_HashChainNode
{
    IVP_HashChainNode* next; // +0x00
    void* elem;              // +0x08
    u8 key[1];               // +0x10
};

struct IVP_VHashTableObj
{
    s32 keySize;             // +0x00
    u32 pad04;
    void* notFound;          // +0x08
    IVP_HashChainNode** buckets; // +0x10
};

class IConCommandNameVtbl
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0;
    virtual void Slot3() = 0; virtual void Slot4() = 0; virtual void Slot5() = 0;
    virtual const char* GetName() = 0; // +0x30
};

struct CVarHashBucketNode
{
    u32 hash;                  // +0x00
    u32 pad04;
    IConCommandNameVtbl* item; // +0x08
    u64 pad10;
    CVarHashBucketNode* next;  // +0x18
};

class IVGuiCursorHost
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void GetCursorPos(s32& x, s32& y) = 0; // +0x120
};

class IMatDisplayHost
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void GetWindowSize(s32& w, s32& h) = 0; // +0x1C8
};

class IProcessPipeStream
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void ReadAll(void* dstBuf, s64 maxBytes) = 0; // +0x20
};

class IProcessObj
{
public:
    virtual void Release() = 0;                     // +0x00
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual s32 WaitForComplete() = 0;              // +0x18
    virtual void Slot4() = 0;
    virtual IProcessPipeStream* GetStdout() = 0;    // +0x28
};

class IProcessUtilsVtbl
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual IProcessObj* StartProcess(const char* cmd, bool capture, const char* cwd) = 0; // +0x48
};

struct VTFResourceEntry8
{
    u32 tagFlags; // +0x00 (low 24 bits = tag)
    u32 offset;   // +0x04
};
static_assert(sizeof(VTFResourceEntry8) == 8, "VTFResourceEntry8 size");

struct MatSurfaceTextSlot
{
    u8* holder; // +0x00 -> [holder+8] is IMaterial*
    u8 _pad08[0x10];
    s32 active; // +0x18
    u8 _pad1C[0x14];
};
static_assert(sizeof(MatSurfaceTextSlot) == 0x30, "MatSurfaceTextSlot size");

class IMatSlotCheck
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0;
    virtual u32 GetMaterialFlags() = 0; // +0x58
};

extern "C" {
    extern s32 g_MatClipX0;
    extern s32 g_MatClipX1;
    extern s32 g_MatClipY0;
    extern s32 g_MatClipY1;
    extern s32 g_qhMemLastSize;
    extern s32 g_qhMemCntShort;
    extern s32* g_qhMemSizeTable;
    extern void** g_qhMemFreeList;
    extern u8 g_HudMgrGlobal[16];
    extern MatSurfaceTextSlot* g_pMatSurfaceTextSlots;
    extern QHullVertexNode* g_qhVertexTail;
    extern QHullVertexNode* g_qhNewVertexList;
    extern QHullVertexNode* g_qhVertexList;
    extern s32 g_qhNumVertices;
    extern s32 g_qhIStracing;
    extern void* g_qhFerr;
    extern ClientHashTableObj g_ClientHashTable;
    extern s32 g_ClientVarOffset;
    extern s32 g_ClientVarStride;
    extern QHullFacetNode* g_qhFacetTail;
    extern QHullFacetNode* g_qhNewFacetList;
    extern QHullFacetNode* g_qhVisibleList;
    extern QHullFacetNode* g_qhFacetNext;
    extern QHullFacetNode* g_qhFacetList;
    extern s32 g_qhNumFacets;
    extern IVGuiCursorHost* g_pVGuiCursorHost;
    extern IMatDisplayHost* g_pMatDisplayHost;
    extern void* g_qhInteriorPoint;
    extern void (__fastcall* g_pfnInitCritSecSpin)(void*, u32);
    extern u8 g_ClientSyncFnA;
    extern u8 g_ClientSyncFnB;

    bool UtlSlab_Contains10(void* list, UtlListNode10* node, void* slabState);
    bool UtlSlab_Contains08(void* list, UtlListNode08* node, void* slabState);
    void qh_memfree_large(void* p);
    u8* CHud_FindElement(void* hud, const char* name);
    void CHudMessage_SetText(void* hudElem, const char* text);
    void* CVTFTexture_FindResource(void* self, u32 tag);
    u32 VTFImage_ComputeSize(s32 w, s32 h, s32 d, s32 a4, s32 fmt, u64 a6);
    void QHull_LogTrace(void* ferr, const char* fmt, u32 id);
    s32 CUtlVector_AddToTail(void* vec);
    void CUtlString_Set(void* strObj, const char* src, u64 len);
    u16 MatTexMap_Find(void* map, const MatTexKey12* key);
    void* VPhys_memmove(void* dst, const void* src, size_t n);
    void CVTFTexture_AllocData(void* vec, void* countPtr, u32 bytes);
    void CVTFTexture_SetResourceData(void* self, u32 tag);
    void CVTFTexture_ClearResourceData(void* self, u32 tag);
    s32 IVP_VHash_CalcIndex_Ext(const IVP_VHashTableObj* self, const void* key);
    s32 VPhys_memcmp(const void* a, const void* b, size_t n);
    u32 CCvar_HashString(const char* s);
    s32 qh_setindex_ext(QHullSetT* set, void* elem);
}

// ---------------------------------------------------------------------------
// Extended 138B-148B physics, MatSystemSurface, VTF, and client operations
// ---------------------------------------------------------------------------

class IClientHandleMgrA
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void ReleaseHandleA(u16 h) = 0; // +0x70
};

class IClientHandleMgrB
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void ReleaseHandleB(u16 h) = 0; // +0x48
};

class IClientSubObjRelease
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void ReleaseSubObj() = 0; // +0x68
};

struct ClientHudCleanupObj
{
    u16 hA;                         // +0x00
    u16 hB;                         // +0x02
    u8 _pad04[0x0C];
    IClientSubObjRelease* items[11];// +0x10
};

struct GlyphDrawRect
{
    f32 x0, y0, u0, v0;
    f32 x1, y1, u1, v1;
};

struct CharRenderInfo48
{
    s32 x;              // +0x00
    s32 y;              // +0x04
    GlyphDrawRect* rect;// +0x08
    s32 texId;          // +0x10
    s32 pad14;          // +0x14
    s32 advanceA;       // +0x18
    s32 advanceB;       // +0x1C
    s32 wide;           // +0x20
    s32 pad24;          // +0x24
    s32 flags;          // +0x28
    u16 pad2C;          // +0x2C
    u8 valid;           // +0x2E
    u8 hasQuad;         // +0x2F
};

struct IVP_VectorPtr
{
    s32 memsize;
    s32 n_elems;
    void** elems;
};

struct DXTUnpackResult
{
    u8 alphaIdx;
    u8 colorIdx;
};

class IMaterialFindHost
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void* FindMaterial(const char* name) = 0; // +0x68
};

class IRenderCtxObj
{
public:
    virtual void Slot0() = 0;
    virtual void Release() = 0; // +0x08
    virtual void Slot2() = 0; virtual void Slot3() = 0; virtual void Slot4() = 0; virtual void Slot5() = 0;
    virtual void Slot6() = 0; virtual void Slot7() = 0; virtual void Slot8() = 0; virtual void Slot9() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void BindTexture(void* tex, s32 slot) = 0; // +0x98
};

class IMaterialSystemCtxHost
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0;
    virtual void Slot92() = 0; virtual void Slot93() = 0; virtual void Slot94() = 0; virtual void Slot95() = 0;
    virtual void Slot96() = 0; virtual void Slot97() = 0; virtual void Slot98() = 0; virtual void Slot99() = 0;
    virtual void Slot100() = 0; virtual void Slot101() = 0; virtual void Slot102() = 0; virtual void Slot103() = 0;
    virtual void Slot104() = 0; virtual void Slot105() = 0; virtual void Slot106() = 0; virtual void Slot107() = 0;
    virtual void Slot108() = 0; virtual void Slot109() = 0; virtual void Slot110() = 0; virtual void Slot111() = 0;
    virtual void Slot112() = 0; virtual void Slot113() = 0; virtual void Slot114() = 0; virtual void Slot115() = 0;
    virtual void Slot116() = 0; virtual void Slot117() = 0; virtual void Slot118() = 0; virtual void Slot119() = 0;
    virtual void Slot120() = 0; virtual void Slot121() = 0; virtual void Slot122() = 0; virtual void Slot123() = 0;
    virtual void Slot124() = 0; virtual void Slot125() = 0;
    virtual IRenderCtxObj* GetRenderContext() = 0; // +0x3F0
};

struct VTFResourceData16
{
    u32 flags;
    s32 size;
    void* data;
};
static_assert(sizeof(VTFResourceData16) == 0x10, "VTFResourceData16 size");

struct UtlListElem10
{
    u8 _pad00[6];
    u16 prev; // +0x06
    u16 next; // +0x08
};
static_assert(sizeof(UtlListElem10) == 10, "UtlListElem10 size");

struct UtlListU16Obj
{
    UtlListElem10* elems; // +0x00
    u16 capacity;         // +0x08
    u8 _pad0A[0x0E];
    u16 head;             // +0x18
    u16 tail;             // +0x1A
    u16 pad1C;
    u16 count;            // +0x1E
    u16 pad20;
    u16 maxIdx;           // +0x22
};

struct Vec3Copy12
{
    f64 xy;
    f32 z;
};

struct MatTextureAnimObj
{
    void** vft;
};

struct GlobalInputHostObj
{
    void (__fastcall** vft)(void*, s32);
};

extern "C" {
    extern IClientHandleMgrA* g_pClientHandleMgrA;
    extern IClientHandleMgrB* g_pClientHandleMgrB;
    extern IMaterialFindHost* g_pMaterialFindHost;
    extern IMaterialSystemCtxHost* g_pMatSysCtxHost;
    extern s32 g_ClientTeamOffset;
    extern void (__fastcall** g_pClientInputVft)(void*, s32);
    extern u8 g_ClientInputObj[16];
    extern void* (__fastcall** g_pMatTexMgrVft)(void*, s32);
    extern u8 g_MatTexMgrObj[16];

    void CMatSystemSurface_FlushDraw(void* self);
    bool CMatSystemSurface_GetCharInfo(void* self, s32 ch, CharRenderInfo48* info);
    void CMatSystemSurface_DrawCharInfo(void* self, CharRenderInfo48* info);
    void IVP_Vector_EnsureCapacity(IVP_VectorPtr* vec);
    void* Material_FindTexture(void* mat, s32 a2, s32 a3);
    void ClientEnt_GetFallbackPos(void* ent, Vec3Copy12* out);
    char* RPak_FormatAssetPath(const char* name);
    void RPak_EnsureLoaded(const char* ext);
    void* RPak_HashAligned(const char* s);
    void* RPak_HashUnaligned(const char* s);
    void* RPak_LookupAsset(void* hash);
    void CMatSystemSurface_BindTexId(void* self, s32 texId);
    bool CMatSystemSurface_EmitQuad(void* quadA, void* quadB);
}

// @decomp va=0x140544aa0 symbol=CMatSystemSurface_DrawSetColorRGBA status=cleaned name=CMatSystemSurface::vfunc_25 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_DrawSetColorRGBA(u8* self, s32 r, s32 g, s32 b, s32 a)
{
    s32 alpha = static_cast<s32>(static_cast<f32>(a) * *reinterpret_cast<f32*>(self + 0x20));
    if (r != self[0x3C] || g != self[0x3D] || b != self[0x3E] || alpha != self[0x3F])
    {
        CMatSystemSurface_FlushDraw(self);
        self[0x3C] = static_cast<u8>(r);
        self[0x3D] = static_cast<u8>(g);
        self[0x3E] = static_cast<u8>(b);
        self[0x3F] = static_cast<u8>(alpha);
    }
}

// @decomp va=0x1405bd430 symbol=CHLClient_CleanupHudObj status=cleaned name=CHLClient::vfunc_46 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_CleanupHudObj(void* unused, ClientHudCleanupObj* obj)
{
    (void)unused;
    if (!obj)
        return;
    if (obj->hA != 0xFFFFu)
    {
        g_pClientHandleMgrA->ReleaseHandleA(obj->hA);
        obj->hA = 0xFFFFu;
    }
    if (obj->hB != 0xFFFFu)
    {
        g_pClientHandleMgrB->ReleaseHandleB(obj->hB);
        obj->hB = 0xFFFFu;
    }
    for (s32 i = 0; i < 11; ++i)
    {
        if (obj->items[i])
        {
            obj->items[i]->ReleaseSubObj();
            obj->items[i] = nullptr;
        }
    }
}

// ---------------------------------------------------------------------------
// Extended 150B-159B physics, QHull, process pipe, and client operations
// ---------------------------------------------------------------------------

class IProcessPipeReadVtbl
{
public:
    virtual s64 GetNumBytesAvailable() = 0; // +0x00
};

struct ProcessReadBuf
{
    void* mem;      // +0x00
    s64 capacity;   // +0x08
    s64 growSize;   // +0x10
    s64 size;       // +0x18
};

class IAimTargetEntity
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0;
    virtual void Slot7() = 0; virtual void Slot8() = 0; virtual void Slot9() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0;
    virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0;
    virtual void Slot19() = 0; virtual void Slot20() = 0; virtual void Slot21() = 0;
    virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0;
    virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0;
    virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0;
    virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0;
    virtual void Slot43() = 0; virtual void Slot44() = 0; virtual void Slot45() = 0;
    virtual void Slot46() = 0; virtual void Slot47() = 0; virtual void Slot48() = 0;
    virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0;
    virtual void Slot55() = 0; virtual void Slot56() = 0; virtual void Slot57() = 0;
    virtual void Slot58() = 0; virtual void Slot59() = 0; virtual void Slot60() = 0;
    virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0;
    virtual void Slot67() = 0; virtual void Slot68() = 0; virtual void Slot69() = 0;
    virtual void Slot70() = 0; virtual void Slot71() = 0; virtual void Slot72() = 0;
    virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0;
    virtual void Slot79() = 0; virtual void Slot80() = 0; virtual void Slot81() = 0;
    virtual void Slot82() = 0; virtual void Slot83() = 0; virtual void Slot84() = 0;
    virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0;
    virtual void Slot91() = 0; virtual void Slot92() = 0; virtual void Slot93() = 0;
    virtual void Slot94() = 0; virtual void Slot95() = 0; virtual void Slot96() = 0;
    virtual void Slot97() = 0; virtual void Slot98() = 0; virtual void Slot99() = 0;
    virtual void Slot100() = 0; virtual void Slot101() = 0; virtual void Slot102() = 0;
    virtual void Slot103() = 0; virtual void Slot104() = 0; virtual void Slot105() = 0;
    virtual void Slot106() = 0; virtual void Slot107() = 0; virtual void Slot108() = 0;
    virtual void Slot109() = 0; virtual void Slot110() = 0; virtual void Slot111() = 0;
    virtual void Slot112() = 0; virtual void Slot113() = 0; virtual void Slot114() = 0;
    virtual void Slot115() = 0; virtual void Slot116() = 0; virtual void Slot117() = 0;
    virtual void Slot118() = 0; virtual void Slot119() = 0; virtual void Slot120() = 0;
    virtual void Slot121() = 0; virtual void Slot122() = 0; virtual void Slot123() = 0;
    virtual void Slot124() = 0; virtual void Slot125() = 0; virtual void Slot126() = 0;
    virtual void Slot127() = 0; virtual void Slot128() = 0; virtual void Slot129() = 0;
    virtual void Slot130() = 0; virtual void Slot131() = 0; virtual void Slot132() = 0;
    virtual void Slot133() = 0; virtual void Slot134() = 0; virtual void Slot135() = 0;
    virtual void Slot136() = 0; virtual void Slot137() = 0; virtual void Slot138() = 0;
    virtual void Slot139() = 0; virtual void Slot140() = 0; virtual void Slot141() = 0;
    virtual void Slot142() = 0; virtual void Slot143() = 0; virtual void Slot144() = 0;
    virtual void Slot145() = 0; virtual void Slot146() = 0; virtual void Slot147() = 0;
    virtual void Slot148() = 0; virtual void Slot149() = 0; virtual void Slot150() = 0;
    virtual void Slot151() = 0; virtual void Slot152() = 0; virtual void Slot153() = 0;
    virtual void Slot154() = 0; virtual void Slot155() = 0; virtual void Slot156() = 0;
    virtual void Slot157() = 0; virtual void Slot158() = 0; virtual void Slot159() = 0;
    virtual void Slot160() = 0; virtual void Slot161() = 0; virtual void Slot162() = 0;
    virtual void Slot163() = 0; virtual void Slot164() = 0; virtual void Slot165() = 0;
    virtual void Slot166() = 0; virtual void Slot167() = 0; virtual void Slot168() = 0;
    virtual void Slot169() = 0; virtual void Slot170() = 0; virtual void Slot171() = 0;
    virtual void Slot172() = 0; virtual void Slot173() = 0; virtual void Slot174() = 0;
    virtual void Slot175() = 0; virtual void Slot176() = 0; virtual void Slot177() = 0;
    virtual void Slot178() = 0; virtual void Slot179() = 0; virtual void Slot180() = 0;
    virtual void Slot181() = 0; virtual void Slot182() = 0; virtual void Slot183() = 0;
    virtual void Slot184() = 0; virtual void Slot185() = 0; virtual void Slot186() = 0;
    virtual void Slot187() = 0; virtual void Slot188() = 0; virtual void Slot189() = 0;
    virtual void Slot190() = 0; virtual void Slot191() = 0; virtual void Slot192() = 0;
    virtual void Slot193() = 0; virtual void Slot194() = 0; virtual void Slot195() = 0;
    virtual void Slot196() = 0; virtual void Slot197() = 0; virtual void Slot198() = 0;
    virtual void Slot199() = 0; virtual void Slot200() = 0; virtual void Slot201() = 0;
    virtual void Slot202() = 0; virtual void Slot203() = 0; virtual void Slot204() = 0;
    virtual void Slot205() = 0; virtual void Slot206() = 0; virtual void Slot207() = 0;
    virtual void Slot208() = 0; virtual void Slot209() = 0; virtual void Slot210() = 0;
    virtual void Slot211() = 0; virtual void Slot212() = 0; virtual void Slot213() = 0;
    virtual void Slot214() = 0; virtual void Slot215() = 0; virtual void Slot216() = 0;
    virtual void Slot217() = 0; virtual void Slot218() = 0; virtual void Slot219() = 0;
    virtual bool IsAimAssistTarget() = 0; // +0x6E0
};

struct AimTargetListNode
{
    void* ent;   // +0x00
    u16 prev;    // +0x08
    u16 next;    // +0x0A
    u32 pad0C;   // +0x0C
};
static_assert(sizeof(AimTargetListNode) == 0x10, "AimTargetListNode size");

struct QHullTimeStruct
{
    s32 tm_sec;
    s32 tm_min;
    s32 tm_hour;
};

struct BatchPadLane
{
    __m128 items[16]; // +0x00..+0x100
    u32 count;        // +0x100
    u32 pad104[3];    // +0x104..+0x110
};
static_assert(sizeof(BatchPadLane) == 0x110, "BatchPadLane size");

struct BatchPadContainer
{
    BatchPadLane lanes[2];
    u8 _pad220[0x50];
    u32 activeMask; // +0x270
};

extern "C" {
    extern s32 g_qhStatTotal;
    extern s32 g_qhLastReport;
    extern s32 g_qhStatA;
    extern s32 g_qhStatB;
    extern QHullSetT* g_qhDelVertices;
    extern s32 g_qhNumVisible;

    void ProcessReadBuf_Grow(ProcessReadBuf* buf, s64 delta);
    char* ProcessReadBuf_GetData(ProcessReadBuf* buf);
    s64 CProcessPipeRead_ReadRaw(IProcessPipeReadVtbl* self, char* dst, s64 n);
    u16 AimTargets_AllocNode(void* list);
    void AimTargets_UnlinkNode(void* list, u16 idx);
    void QHull_GetTime(s64* outTime);
    QHullTimeStruct* QHull_LocalTime(const s64* t);
    void QHull_PrintProgress(const char* fmt, s32 h, s32 m, s32 s, f64 sec, s32 pts, s32 facets, s32 verts);
    void QHull_LogTrace2(void* ferr, const char* fmt, u32 a, u32 b);
    f64 QHull_Sqrt(f64 v);
    void QHull_LogTrace3D(void* ferr, const char* fmt, f64 a, f64 b, f64 c, f64 d);
}

// @decomp va=0x14057b4b0 symbol=qh_printprogress status=cleaned name=qh_printprogress subsys=physics
extern "C" DECOMP_NOINLINE void qh_printprogress()
{
    g_qhLastReport = g_qhStatTotal;
    s64 t;
    QHull_GetTime(&t);
    QHullTimeStruct* tm = QHull_LocalTime(&t);
    s32 pts = g_qhStatA - g_qhStatB + g_qhStatTotal;
    s32 delVerts = qh_setsize_ext(g_qhDelVertices);
    s32 facets = g_qhNumFacets - g_qhNumVisible;
    s32 verts = g_qhNumVertices - delVerts;
    QHull_PrintProgress(
        "\nAt %d:%d:%d & %2.5g CPU secs, qhull has merged %d facets.  The hull\n  contains %d facets and %d vertices.\n",
        tm->tm_hour, tm->tm_min, tm->tm_sec, 1.0, pts, facets, verts);
}

// ---------------------------------------------------------------------------
// Additional 160B-189B physics, QHull, VTF, and MatSystemSurface operations
// ---------------------------------------------------------------------------

class IVTFTextureVtbl186
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual s32 RowSizeInBytes(s32 mip) = 0;     // +0xA0
    virtual s32 FaceSizeInBytes(s32 mip) = 0;    // +0xA8
    virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0;
    virtual void Slot26() = 0; virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0;
    virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void ComputeMipLevelDimensions(s32 mip, s32* w, s32* h, s32* d) = 0; // +0x118
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual u8* ImageData(s32 frame, s32 face, s32 mip) = 0; // +0x148
};

struct IVP_HesseHostObj
{
    u8 _pad00[0x40];
    void* p0;         // +0x40
    u8 _pad48[0x08];
    void** p1Ptr;     // +0x50
    void** p2Ptr;     // +0x58
    u8 _pad60[0xC0];
    f32 nx;           // +0x120
    f32 ny;           // +0x124
    f32 nz;           // +0x128
    f32 dist;         // +0x12C
};

struct QHullRidgeObj
{
    QHullSetT* vertices;  // +0x00
    QHullFacetNode* top;  // +0x08
    QHullFacetNode* bot;  // +0x10
    u32 idFlags;          // +0x18
};

struct QHullFacetCenterObj
{
    u8 _pad00[0x40];
    QHullSetT* vertices;  // +0x40
    u8 _pad48[0x24];
    u32 id;               // +0x6C
};

class IVGuiPanelMgr
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0;
    virtual void* GetParent(void* panel) = 0;      // +0x138
    virtual void MoveToFront(void* panel) = 0;     // +0x140
    virtual void Slot41() = 0; virtual void Slot42() = 0;
    virtual bool IsVisible(void* panel) = 0;       // +0x158
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0;
    virtual bool IsPopup(void* panel) = 0;         // +0x1B8
};

struct ClientCallbackPayload64
{
    __m128 q0;
    __m128 q1;
    __m128 q2;
    __m128 q3;
};

typedef void (__fastcall* FnClientEventCb)(ClientCallbackPayload64 payload);

struct ClientCallbackGroup
{
    u8 _pad00[0x10];
    FnClientEventCb* funcs; // +0x10
    u8 _pad18[0x10];
    s32 count;              // +0x28
};

struct ClientCallbackSlot32
{
    u8 _pad00[0x18];
    ClientCallbackGroup* group; // +0x18
};
static_assert(sizeof(ClientCallbackSlot32) == 0x20, "ClientCallbackSlot32 size");

class IProcessDoneCheck
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual bool IsComplete() = 0; // +0x10
};

extern "C" {
    extern s32 g_qhNormalSize;
    extern s32 g_qhStatCenterCnt;
    extern s32 g_qhStatDelVertCnt;
    extern IVGuiPanelMgr* g_pVGuiPanelMgr;
    extern s32 g_nClientCallbackCount;
    extern ClientCallbackSlot32* g_pClientCallbackSlots;
    extern u8 g_bTimerPeriodInit;
    extern void (__fastcall* g_pfnTimeBeginPeriod)(u32);
    extern void (__fastcall* g_pfnSleep)(u32);
    extern void (__fastcall* g_pfnReadFile)(void*, void*, u32, u32*, void*);

    s32 CVTFTexture_ComputeMipChainSize_Ext(void* self, s32 firstMip, s32 fmt);
    f32 IVP_SqrtF(f32 v);
    void* qh_getcenter_ext(QHullSetT* vertices);
    void qh_distplane_ext(void* point, QHullFacetCenterObj* facet, f64* dist);
    void* qh_projectpoint_ext(void* point, QHullFacetCenterObj* facet, f64 dist);
    void qh_memfree_sized(void* p, s32 size);
    void QHull_LogTraceCenter(void* ferr, const char* fmt, u32 id, s32 nVerts, f64 dist);
    void IVP_CalcHesse_Ext(f32* hesse, void* p0, void* p1, void* p2);
    void CMatSystemSurface_BringToFront_Ext(void* self, void* panel);
    void QHull_LogTrace3(void* ferr, const char* fmt, u32 a, u32 b, u32 c);
    void qh_setdel_ext(QHullSetT* set, void* elem);
    void qh_setlarger_ext(QHullSetT** setp);
    void QHull_LogStr(void* ferr, const char* fmt);
    void QHull_PrintVertexSet(void* ferr, const char* msg, QHullSetT* vertices);
    void CMatSystemSurface_DrawBatch_Ext(void* self, s32 count, void* verts, void* color);
    bool ProcessPipeBuf_EnsureRead(void* buf, s64 count);
    void ProcessPipeBuf_Reset(void* buf);
}

// @decomp va=0x140545fd0 symbol=CMatSystemSurface_MovePanelToFront status=cleaned name=CMatSystemSurface::vfunc_84 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_MovePanelToFront(void* self, void* panel)
{
    if (!panel)
        return;
    while (true)
    {
        if (g_pVGuiPanelMgr->IsVisible(panel) && g_pVGuiPanelMgr->IsPopup(panel))
        {
            g_pVGuiPanelMgr->MoveToFront(panel);
            if (g_pVGuiPanelMgr->IsVisible(panel))
                CMatSystemSurface_BringToFront_Ext(self, panel);
            return;
        }
        panel = g_pVGuiPanelMgr->GetParent(panel);
        if (!panel)
            return;
    }
}

class IConCmdUnreg
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0;
    virtual s32 GetDLLIdentifier() = 0; // +0x58

    IConCmdUnreg* m_pNext; // +0x08
    bool m_bRegistered;    // +0x10
};

struct QHullProjectFacet
{
    u8 _pad00[0x18];
    f64* normal; // +0x18
};

typedef void (__fastcall* FnGlobalChangeCb)(void* var, const char* oldStr, f32 oldVal);

extern "C" {
    extern s32 g_qhNormalSize;
    extern s32 g_qhMemCntQuick;
    extern QHullSetT* g_qhMemTempStack;

    void CCvar_ClearHash(void* hashTable, bool purge);
    void CCvar_HashInsert(void* hashTable, IConCmdUnreg* cmd);
    void* qh_memalloc_ext(s32 size);
    QHullSetT* qh_settemppop_ext();
    void qh_settemppush_ext(QHullSetT* set);
    void qh_setfree_ext(QHullSetT** setp);
    void qh_errexit_ext(s32 code, void* a, void* b);
    void QHull_PrintTempErr(const char* fmt, void* s1, s32 n1, s32 n2, void* s2, s32 n3);
}

// ---------------------------------------------------------------------------
// Extended 194B-220B physics, QHull, IVP, VTF, and client operations
// ---------------------------------------------------------------------------

struct AimCurveEntry
{
    u8 data[0xF8];
};
static_assert(sizeof(AimCurveEntry) == 0xF8, "AimCurveEntry size");

struct QHullRidgeAlloc
{
    u64 q0;
    u64 q1;
    u64 q2;
    union
    {
        u64 q3;
        struct
        {
            u32 idFlags;
            u32 pad1C;
        };
    };
};
static_assert(sizeof(QHullRidgeAlloc) == 0x20, "QHullRidgeAlloc size");

struct CVTFTextureResObj
{
    u8 _pad00[0xA0];
    VTFResourceEntry8* resEntries; // +0xA0
    u8 _padA8[0x18];
    VTFResourceData16* resData;    // +0xC0
};

class IVTFPostProcessVtbl
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0;
    virtual bool IsNormalMap() = 0;       // +0xF8 (31)
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void ComputeNormalMap(s32 flags) = 0; // +0x168 (45)
    virtual void Slot46() = 0;
    virtual void ConvertNormalMap() = 0;  // +0x178 (47)
    virtual void GenerateMipmaps() = 0;   // +0x180 (48)
    virtual void PostProcessFlag12() = 0; // +0x188 (49)
    virtual void PostProcessFlag16() = 0; // +0x190 (50)
    virtual void ComputeReflectivity() = 0; // +0x198 (51)
    virtual void ComputeAlphaFlags() = 0; // +0x1A0 (52)
    virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0; virtual void Slot56() = 0;
    virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0; virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void AdjustGamma() = 0;       // +0x1F0 (62)

    u8 _pad08[0xFC];
    u32 m_nFlags; // +0x104
};

struct ClientBoneItem112
{
    u32 x;
    u32 y;
    u32 z;
    u8 _pad0C[0x64];
};
static_assert(sizeof(ClientBoneItem112) == 0x70, "ClientBoneItem112 size");

struct ClientBoneEnt
{
    u8 _pad00[0x14C];
    s32 count14c;               // +0x14C
    ClientBoneItem112* arr150;  // +0x150
    u8 _pad158[0x10];
    ClientBoneEnt* nextSib168;  // +0x168
    u8 _pad170[0x30];
    ClientBoneEnt* firstChild1a0; // +0x1A0
    u8 _pad1A8[0x08];
    u16 handle1b0;              // +0x1B0
    u8 _pad1B2[0x06];
    u64 mask1b8;                // +0x1B8
    u8 _pad1C0[0x28];
    s32 max1e8;                 // +0x1E8
};

struct IVP_VHash_Elem16
{
    u32 hash_index;
    u32 pad04;
    void* elem;
};
static_assert(sizeof(IVP_VHash_Elem16) == 0x10, "IVP_VHash_Elem16 size");

struct IVP_VHashAddObj
{
    u8 _pad00[0x08];
    s32 size_mm;            // +0x08
    u32 nelems : 24;        // +0x0C
    u32 dont_free : 8;
    IVP_VHash_Elem16* elems; // +0x10
};

struct IVP_CompactOwner
{
    u8 _pad00[0x08];
    void** arr; // +0x08
};

class IIVP_Deletable
{
public:
    virtual void Slot0() = 0;
    virtual void Destroy(s32 flags) = 0; // +0x08
};

struct IVP_CompactLedgeCleanup
{
    IIVP_Deletable* obj00;   // +0x00
    u8 vec08[0x10];          // +0x08
    u8 vec18[0x08];          // +0x18
    void** arr20;            // +0x20
    u8 _pad28[0x08];
    s32 n_points;            // +0x30
    u32 pad34;
    void* obj38;             // +0x38
    u8 _pad40[0x08];
    IVP_CompactOwner* owner; // +0x48
};

struct VTFSubRect4
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;
};

struct MatSurfacePopupVec
{
    void** elems; // +0x00
    u8 _pad08[0x10];
    s32 count;    // +0x18
};

struct CMatSurfacePopupHost
{
    u8 _pad00[0xD0];
    MatSurfacePopupVec popups; // +0xD0
};

extern "C" {
    extern AimCurveEntry g_AimCurveTable[5];
    extern u8 g_LookSens[16];
    extern u8 g_LookSensZoomed[16];
    extern u8 g_LookSensTitan[16];
    extern u8 g_LookSensTitanZoomed[16];
    extern s32 g_qhStatRidges;
    extern u32 g_qhRidgeId;
    extern u32 g_ClientAimTeamOff;
    extern s32 g_qhMemCntLarger;
    extern s32 g_qhMemTotLarger;

    void AimAssist_Snprintf(char* dst, s32 maxLen, const char* fmt, s32 idx);
    bool AimAssist_LoadCurve(const char* path, AimCurveEntry* out);
    void AimAssist_LoadSens(const char* path, void* out);
    void qh_fprintf(void* fp, const char* fmt, ...);
    void QHull_PrintRidgeWarn(const char* fmt, u32 id);
    VTFResourceEntry8* CVTFTexture_CreateResourceEntry(CVTFTextureResObj* self, u32 tag);
    const u8* C_BaseCombatCharacter_GetActiveWeapon(const u8* self);
    void IVP_VHash_Rehash(IVP_VHashAddObj* self, s32 newSize);
    QHullSetT* qh_setnew_ext(s32 size);
    void IVP_Compact_FreePoint(void* pt);
    void IVP_Compact_ClearVec(void* vec);
    void IVP_Compact_Obj38Dtor(void* obj);
    void IVP_Compact_DeleteSized(void* p, u64 size);
    f32 VTF_CeilF(f32 v);
    void MatSurfacePopupVec_Grow(MatSurfacePopupVec* vec);
}

// @decomp va=0x1405b2a80 symbol=AimAssist_LoadConfigs status=cleaned name=AimAssist_LoadConfigs subsys=physics
extern "C" DECOMP_NOINLINE void AimAssist_LoadConfigs()
{
    for (s32 i = 0; i < 5; ++i)
    {
        char path[0x80];
        AimAssist_Snprintf(path, 0x80, "cfg/aimassist/aimcurve_look_%d.txt", i);
        if (!AimAssist_LoadCurve(path, &g_AimCurveTable[i]))
        {
            VPhys_Error("Error trying to load aim curve file \"%s\".\n", path);
        }
    }
    AimAssist_LoadSens("cfg/aimassist/looksensitivity.txt", g_LookSens);
    AimAssist_LoadSens("cfg/aimassist/looksensitivity_zoomed.txt", g_LookSensZoomed);
    AimAssist_LoadSens("cfg/aimassist/looksensitivity_titan.txt", g_LookSensTitan);
    AimAssist_LoadSens("cfg/aimassist/looksensitivity_titan_zoomed.txt", g_LookSensTitanZoomed);
}

// @decomp va=0x1405a1cb0 symbol=CVTFTexture_SetResourceDataImpl status=cleaned name=CVTFTexture::vfunc_6 subsys=physics
extern "C" DECOMP_NOINLINE void* CVTFTexture_SetResourceDataImpl(CVTFTextureResObj* self, u32 tag, const void* pData, u64 nBytes)
{
    tag &= 0xFFFFFFu;
    if (nBytes != 0)
    {
        VTFResourceEntry8* entry = CVTFTexture_CreateResourceEntry(self, tag);
        s32 idx = static_cast<s32>(entry - self->resEntries);
        VTFResourceData16* dataEntry = &self->resData[idx];
        if (nBytes == 4)
        {
            entry->tagFlags |= 0x02000000u;
            u32* dst = &entry->offset;
            if (pData)
                *dst = *static_cast<const u32*>(pData);
            return dst;
        }
        CVTFTexture_AllocData(&dataEntry->data, dataEntry, static_cast<u32>(nBytes));
        dataEntry->size = static_cast<s32>(nBytes);
        if (pData)
            VPhys_memmove(dataEntry->data, pData, nBytes);
        return dataEntry->data;
    }
    CVTFTexture_ClearResourceData(self, tag);
    return nullptr;
}

#define VPHYS_MIN(a, b) ((a) < (b) ? (a) : (b))
#define VPHYS_MAX(a, b) ((a) > (b) ? (a) : (b))

struct QHullDelFacetObj
{
    u8 _pad00[0x18];
    void* normal;           // +0x18
    u8 _pad20[0x08];
    void* center;           // +0x28
    u8 _pad30[0x10];
    QHullSetT* vertices;    // +0x40
    QHullSetT* ridges;      // +0x48
    QHullSetT* neighbors;   // +0x50
    QHullSetT* outsideset;  // +0x58
    QHullSetT* coplanarset; // +0x60
    u8 _pad68[0x04];
    u32 id;                 // +0x6C
};

extern "C" {
    extern QHullDelFacetObj* g_qhFacetA;
    extern QHullDelFacetObj* g_qhFacetB;
    extern s32 g_qhIsCenterBig;
    extern s32 g_qhCenterSize;

    void qh_removefacet_ext(QHullDelFacetObj* facet);
}

// ---------------------------------------------------------------------------
// MatSystemSurface popup traversal and UtlMultiList unlink (221B-383B)
// ---------------------------------------------------------------------------

class IVGuiPanelPaintHost
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual bool IsVisible(void* panel) = 0; // +0x168 (45)
    virtual void Slot46() = 0; virtual void Slot47() = 0; virtual void Slot48() = 0; virtual void Slot49() = 0;
    virtual void Slot50() = 0; virtual void Slot51() = 0; virtual void Slot52() = 0; virtual void Slot53() = 0;
    virtual void Slot54() = 0; virtual void Slot55() = 0; virtual void Slot56() = 0; virtual void Slot57() = 0;
    virtual void Slot58() = 0; virtual void Slot59() = 0; virtual void Slot60() = 0; virtual void Slot61() = 0;
    virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void PaintTraverse(void* panel, bool forceRepaint, bool allowForce, bool a4) = 0; // +0x200 (64)
    virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0; virtual void Slot68() = 0;
    virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0; virtual void Slot72() = 0;
    virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0; virtual void Slot76() = 0;
    virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0; virtual void Slot80() = 0;
    virtual bool IsTopmostPopup(void* panel) = 0; // +0x288 (81)
};

class IRenderCtxPopup
{
public:
    virtual void Slot0() = 0;
    virtual void Release() = 0; // +0x08 (1)
    virtual void Slot2() = 0; virtual void Slot3() = 0; virtual void Slot4() = 0; virtual void Slot5() = 0;
    virtual void Slot6() = 0; virtual void Slot7() = 0; virtual void Slot8() = 0; virtual void Slot9() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0; virtual void Slot21() = 0;
    virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0;
    virtual void Slot26() = 0; virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0;
    virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0;
    virtual void Slot38() = 0; virtual void Slot39() = 0; virtual void Slot40() = 0; virtual void Slot41() = 0;
    virtual void Slot42() = 0; virtual void Slot43() = 0; virtual void Slot44() = 0; virtual void Slot45() = 0;
    virtual void Slot46() = 0; virtual void Slot47() = 0; virtual void Slot48() = 0; virtual void Slot49() = 0;
    virtual void Slot50() = 0; virtual void Slot51() = 0; virtual void Slot52() = 0; virtual void Slot53() = 0;
    virtual void Slot54() = 0; virtual void Slot55() = 0; virtual void Slot56() = 0;
    virtual void PopMatrix(s32 mode) = 0; // +0x1C8 (57)
};

class IMatSysPopupHost
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0;
    virtual void Slot92() = 0; virtual void Slot93() = 0; virtual void Slot94() = 0; virtual void Slot95() = 0;
    virtual void Slot96() = 0; virtual void Slot97() = 0; virtual void Slot98() = 0; virtual void Slot99() = 0;
    virtual void Slot100() = 0; virtual void Slot101() = 0; virtual void Slot102() = 0; virtual void Slot103() = 0;
    virtual void Slot104() = 0; virtual void Slot105() = 0; virtual void Slot106() = 0; virtual void Slot107() = 0;
    virtual void Slot108() = 0; virtual void Slot109() = 0; virtual void Slot110() = 0; virtual void Slot111() = 0;
    virtual void Slot112() = 0; virtual void Slot113() = 0; virtual void Slot114() = 0; virtual void Slot115() = 0;
    virtual void Slot116() = 0; virtual void Slot117() = 0; virtual void Slot118() = 0; virtual void Slot119() = 0;
    virtual void Slot120() = 0; virtual void Slot121() = 0; virtual void Slot122() = 0; virtual void Slot123() = 0;
    virtual void Slot124() = 0; virtual void Slot125() = 0;
    virtual IRenderCtxPopup* GetRenderContext() = 0; // +0x3F0 (126)
};

struct CMatSurfacePaintHost
{
    u8 _pad00[0xD0];
    void** popupElems; // +0xD0
    u8 _padD8[0x10];
    s32 popupCount;    // +0xE8
    u8 _padEC[0x1015C];
    f32 m_flZPos;      // +0x10248
};

struct UtlMultiNode16
{
    u8 _pad00[8];
    u16 prev; // +0x08
    u16 next; // +0x0A
    u32 pad0C;
};
static_assert(sizeof(UtlMultiNode16) == 0x10, "UtlMultiNode16 size");

struct UtlMultiListHdr10
{
    u16 head;  // +0x00
    u16 tail;  // +0x02
    u16 count; // +0x04
    u16 pad06;
    u16 pad08;
};
static_assert(sizeof(UtlMultiListHdr10) == 10, "UtlMultiListHdr10 size");

struct UtlMultiListObj
{
    UtlMultiNode16* nodes;     // +0x00
    u8 _pad08[0x10];
    UtlMultiListHdr10* lists;  // +0x18
    u8 _pad20[0x28];
    u16* elemToList;           // +0x48
    u32 pad50;
    s32 maxElems;              // +0x54
};

class IConVarSetVal
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0;
    virtual void SetValue(const char* val) = 0; // +0x18
};

struct ConVarParentObj
{
    u8 _pad00[0x40];
    IConVarSetVal* vtbl40; // +0x40 (embedded subobject at +0x40!)
    u8 _pad48[0x08];
    const char* defVal;    // +0x50
    const char* curVal;    // +0x58
};

class IConCmdRevert
{
public:
    virtual void Slot0() = 0;
    virtual bool IsCommand() = 0;            // +0x08
    virtual bool IsFlagSet(s32 flag) = 0;    // +0x10

    u8 _pad08[0x30];
    u32 m_nFlags;            // +0x38
    u32 pad3C;
    u8 _pad40[0x08];
    u8* m_pParent;           // +0x48
};

struct CVarRevBucketNode
{
    u64 hash;
    IConCmdRevert* cmd;       // +0x08
    CVarRevBucketNode* prev;  // +0x10
    CVarRevBucketNode* next;  // +0x18
};

struct CVarRevIter
{
    s32 bucket;
    u32 pad04;
    CVarRevBucketNode* node;
};

struct CCvarRevertObj
{
    u8 _pad00[0x58];
    CVarRevBucketNode** buckets; // +0x58
    u8 _pad60[0x10];
    s32 nBuckets;                // +0x70
};

extern "C" {
    extern IVGuiPanelPaintHost* g_pVGuiPanelPaint;
    extern IMatSysPopupHost* g_pMatSysPopupHost;
    extern u8 g_bMatSurfaceInPaint;
    extern u8 g_bMatSurfacePaintFlag2;

    void CEngineVGui_RenderStart(void* self);
    s32 CCvar_StrCmp(const char* a, const char* b);
}




