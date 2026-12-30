// @decomp-flags /GA
// Client entity network RecvTable initialization helpers.
#include "tier0/platform.h"

// ===========================================================================
extern "C" void* Clear_14119FFD0(void*, int, size_t);
namespace ClientEntityRecvTables {
struct RecvTable;
using RecvVarProxyFn = void (*)();
struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable; const char* m_pVarName; u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    s32 m_ElementStride, m_nElements, m_nArrayStride, m_pad64;
    FORCEINLINE void InitZero() { Clear_14119FFD0(this, 0, 0x68); m_nElements = 1; m_ElementStride = -1; }
    FORCEINLINE RecvProp(const char* name) { InitZero(); m_nFlags=0; m_nSize=4; m_nExtra10=0; m_pVarName=name; m_RecvType=0; m_Offset=0; m_nBits=0; m_ProxyFn=nullptr; }
    struct T0 {};
    FORCEINLINE RecvProp(T0, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T1 {};
    FORCEINLINE RecvProp(T1, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_ProxyFn = proxy; m_nBits = bits; }
    struct T2 {};
    FORCEINLINE RecvProp(T2, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_nFlags = flags; m_nSize = size; m_Offset = offset; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T3 {};
    FORCEINLINE RecvProp(T3, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { InitZero(); m_nFlags = flags; m_nSize = size; m_pVarName = name; m_Offset = offset; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T4 {};
    FORCEINLINE RecvProp(T4, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { InitZero(); m_pVarName = name; m_ProxyFn = proxy; m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_nBits = bits; }
    struct T5 {};
    FORCEINLINE RecvProp(T5, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { InitZero(); m_nFlags = flags; m_pVarName = name; m_nSize = size; m_Offset = offset; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T6 {};
    FORCEINLINE RecvProp(T6, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_RecvType = type; m_pVarName = name; m_nElements = nelem; m_ElementStride = stride; m_nSize = size; m_pArrayProp = arrProp; }
    struct T7 {};
    FORCEINLINE RecvProp(T7, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_nFlags = flags; m_nSize = size; m_RecvType = type; m_Offset = offset; m_nBits = bits; m_ProxyFn = proxy; }
    struct T8 {};
    FORCEINLINE RecvProp(T8, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { InitZero(); m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_pVarName = name; m_nBits = bits; m_ProxyFn = proxy; }
    struct T9 {};
    FORCEINLINE RecvProp(T9, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { InitZero(); m_Offset = offset; m_nFlags = flags; m_pVarName = name; m_RecvType = type; m_DataTableProxyFn = dtProxy; m_nBits = bits; m_pDataTable = table; }
    struct T10 {};
    FORCEINLINE RecvProp(T10, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pDataTable = table; m_ElementStride = stride; m_Offset = offset; m_nFlags = flags; m_pVarName = name; m_RecvType = type; m_nBits = bits; m_DataTableProxyFn = dtProxy; }
    struct T11 {};
    FORCEINLINE RecvProp(T11, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_pDataTable = table; m_Offset = offset; m_nFlags = flags; m_RecvType = type; m_nBits = bits; m_DataTableProxyFn = dtProxy; }
    struct T12 {};
    FORCEINLINE RecvProp(T12, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_DataTableProxyFn = dtProxy; m_ElementStride = stride; m_pDataTable = table; m_Offset = offset; m_nFlags = flags; m_pVarName = name; m_RecvType = type; m_nBits = bits; }
    struct T13 {};
    FORCEINLINE RecvProp(T13, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_ProxyFn = proxy; m_nFlags = flags; m_nSize = size; m_Offset = offset; m_RecvType = type; m_nBits = bits; }
    struct T14 {};
    FORCEINLINE RecvProp(T14, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T15 {};
    FORCEINLINE RecvProp(T15, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { InitZero(); m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_pVarName = name; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T16 {};
    FORCEINLINE RecvProp(T16, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_ProxyFn = proxy; m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_nBits = bits; }
    struct T17 {};
    FORCEINLINE RecvProp(T17, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_ProxyFn = proxy; m_Offset = offset; m_nFlags = flags; m_RecvType = type; m_nBits = bits; m_nStringBufSize = strbuf; }
    struct T18 {};
    FORCEINLINE RecvProp(T18, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ProxyFn = proxy; m_ElementStride = stride; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_Offset = offset; m_nBits = bits; }
    struct T19 {};
    FORCEINLINE RecvProp(T19, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_pArrayProp = arrProp; m_pVarName = name; m_RecvType = type; m_nElements = nelem; m_ElementStride = stride; m_nSize = size; }
};
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E20();
extern "C" void Proxy_1405A7E30();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140632750();
extern "C" void Proxy_140693D20();
extern "C" void Proxy_1406CD120();
extern "C" void Proxy_1406CD1C0();
extern "C" void Proxy_1406CD1E0();
extern "C" void Proxy_140744890();
extern "C" RecvTable g_RecvTable_141F12860;
extern "C" RecvTable g_RecvTable_141F167C0;
extern "C" RecvTable g_RecvTable_141F18500;
extern "C" RecvTable g_RecvTable_141F18EC0;
extern "C" RecvTable g_RecvTable_141F21F60;
extern "C" RecvTable g_RecvTable_141F22440;
extern "C" RecvTable g_RecvTable_141F28D30;
extern "C" RecvTable g_RecvTable_141F2B290;
extern "C" RecvTable g_RecvTable_141F2BE10;
extern "C" RecvTable g_RecvTable_141F303B0;
extern "C" RecvTable g_RecvTable_141F33950;
extern "C" RecvTable g_RecvTable_1422B56A0;
extern "C" RecvTable g_RecvTable_1422B72E0;
extern "C" RecvTable g_RecvTable_1422C2E90;
extern "C" RecvTable g_RecvTable_1422C7040;
extern "C" RecvTable g_RecvTable_1422C7CF0;
extern "C" RecvTable g_RecvTable_1422CBFA0;
extern "C" RecvTable g_RecvTable_1422CD130;
extern "C" RecvTable g_RecvTable_1422CF170;
extern "C" RecvTable g_RecvTable_14231F350;
extern "C" s32 g_ClassSize_141F16C7C;
extern "C" s32 g_ClassSize_141F189BC;
extern "C" s32 g_ClassSize_141F1937C;
extern "C" s32 g_ClassSize_141F2241C;
extern "C" s32 g_ClassSize_141F228FC;
extern "C" s32 g_ClassSize_141F291EC;
extern "C" s32 g_ClassSize_141F2B74C;
extern "C" s32 g_ClassSize_141F2C2CC;
extern "C" s32 g_ClassSize_1422B779C;
extern "C" s32 g_ClassSize_1422C334C;
extern "C" s32 g_ClassSize_1422C74FC;
extern "C" s32 g_ClassSize_1422C81AC;
extern "C" s32 g_ClassSize_1422CF62C;
} 
namespace ClientEntityRecvTables
{
// @decomp va=0x1406868b0 symbol=ClientClassInit_1406868B0 status=cleaned name=ClientClassInit<DT_Local> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406868B0() {
    g_ClassSize_1422B779C = 0x2e8;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T0(), "m_iHideHUD", 0, 0x10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_forceStance", 0, 0x4c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_nDuckTransitionTimeMsecs", 0, 0x14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_superJumpsUsed", 0, 0x18, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_jumpedOffRodeo", 0, 0x1c, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_jumpPressTime", 9, 0x20, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_jumpHoldTime", 9, 0x24, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_jetpackActivateTime", 9, 0x28, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_duckToggleOn", 0, 0x50, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_flSuitPower", 1, 0x2c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_flSuitJumpPower", 1, 0x30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_flSuitGrapplePower", 1, 0x34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_flFallVelocity", 1, 0x38, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_accelScale", 1, 0x54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_powerRegenRateScale", 1, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_dodgePowerDelayScale", 1, 0x5c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_bDrawViewmodel", 0, 0x51, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_flStepSize", 1, 0x3c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_bAllowAutoMovement", 0, 0x52, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_airSlowMoFrac", 1, 0x40, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "predictableFlags", 0, 0x44, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_bitsActiveDevices", 0, 0x48, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T4(), "m_hSkyCamera", 0, 0x74, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T0(), "m_skybox3d.scale", 0, 0x78, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_skybox3d.cellNum", 0, 0x7c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_skybox3d.useWorldFog", 0, 0x80, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_skybox3d.fog.enable", 0, 0xc5, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_skybox3d.fog.botAlt", 1, 0x84, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T5(), "m_skybox3d.fog.topAlt", 1, 0x88, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_skybox3d.fog.halfDistBot", 1, 0x8c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_skybox3d.fog.halfDistTop", 1, 0x90, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_skybox3d.fog.distOffset", 1, 0x9c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_skybox3d.fog.densityScale", 1, 0xa0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_skybox3d.fog.halfAngleDeg", 1, 0xa4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_skybox3d.fog.distColorStr", 1, 0x94, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_skybox3d.fog.dirColorStr", 1, 0x98, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_skybox3d.fog.HDRColorScale", 1, 0xa8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_skybox3d.fog.distColor", 0, 0xac, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E20, nullptr),
        RecvProp(RecvProp::T0(), "m_skybox3d.fog.dirColor", 0, 0xb0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E20, nullptr),
        RecvProp(RecvProp::T2(), "m_skybox3d.fog.direction", 2, 0xb4, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_audio.localSound[0]", 2, 0xcc, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_audio.localSound[1]", 2, 0xd8, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_audio.localSound[2]", 2, 0xe4, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_audio.localSound[3]", 2, 0xf0, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_audio.localSound[4]", 2, 0xfc, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_audio.localSound[5]", 2, 0x108, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_audio.localSound[6]", 2, 0x114, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_audio.localSound[7]", 2, 0x120, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_audio.soundscapeIndex", 0, 0x12c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_audio.localBits", 0, 0x130, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_audio.entIndex", 0, 0x134, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_animNearZ", 1, 0x150, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_airMoveBlockPlanes[0]", 2, 0x184, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T6(), "m_airMoveBlockPlanes", 5, 0x0, 0x0, 24, 0, 0, 0, 2, 12, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_airMoveBlockPlaneTime", 9, 0x19c, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_airMoveBlockPlaneCount", 0, 0x1a0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_queuedMeleePressTime", 9, 0x1a4, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_queuedGrappleMeleeTime", 9, 0x1a8, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_disableMeleeUntilRelease", 0, 0x1ad, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_meleePressTime", 9, 0x1b0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_meleeDisabledCounter", 0, 0x1b4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_meleeInputIndex", 0, 0x1b8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "lastAttacker", 0, 0x154, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T0(), "attackedCount", 0, 0x158, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_trackedChildProjectileCount", 0, 0x1bc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_oneHandedWeaponUsage", 0, 0x1c0, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_flCockpitEntryTime", 9, 0x1c4, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_ejectStartTime", 9, 0x1c8, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_disembarkStartTime", 9, 0x1cc, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_hotDropImpactTime", 9, 0x1d0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_outOfBoundsDeadTime", 9, 0x1d4, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_objectiveIndex", 0, 0x1d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_objectiveEntity", 0, 0x1dc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T2(), "m_objectiveEndTime", 9, 0x1e0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_cinematicEventFlags", 0, 0x1e4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_forcedDialogueOnly", 0, 0x1e8, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_titanBuildTime", 9, 0x1ec, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_titanBubbleShieldTime", 9, 0x1f0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_titanEmbarkEnabled", 0, 0x1f4, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_titanDisembarkEnabled", 0, 0x1f5, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_voicePackIndex", 0, 0x1f8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_playerAnimStationaryGoalFeetYaw", 1, 0x1fc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_playerAnimJumping", 0, 0x200, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_playerAnimJumpStartTime", 9, 0x204, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_playerAnimFirstJumpFrame", 0, 0x208, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_playerAnimDodging", 0, 0x209, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_playerAnimJumpActivity", 0, 0x20c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_playerAnimLanding", 0, 0x210, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_playerAnimShouldLand", 0, 0x211, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_playerAnimLandStartTime", 9, 0x214, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_playerAnimInAirWalk", 0, 0x218, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_playerAnimPrevFrameSequenceMotionYaw", 1, 0x21c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_playerAnimMeleeParity", 0, 0x220, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_playerAnimMeleeStartTime", 9, 0x224, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_playerLocalGravityBlendStartRotation", 6, 0x258, 0x0, 16, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_playerLocalGravityBlendEndRotation", 6, 0x268, 0x0, 16, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_playerLocalGravityBlendEndDirection", 2, 0x278, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_playerLocalGravityBlendStartTime", 9, 0x284, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_playerLocalGravityBlendEndTime", 9, 0x288, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_playerLocalGravityBlendStrength", 1, 0x28c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_playerLocalGravityStrength", 1, 0x290, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_playerLocalGravityType", 0, 0x294, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_playerLocalGravityPoint", 2, 0x298, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_playerLocalGravityLineStart", 2, 0x2a4, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_playerLocalGravityLineEnd", 2, 0x2b0, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_playerLocalGravityEntity", 0, 0x2bc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T0(), "m_playerLocalGravityLineStartEntity", 0, 0x2c0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T0(), "m_playerLocalGravityLineEndEntity", 0, 0x2c4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T2(), "m_playerFloatLookStartTime", 9, 0x2c8, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_playerFloatLookEndTime", 9, 0x2cc, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_wallrunLatestFloorHeight", 1, 0x2d0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_groundNormal", 2, 0x2d4, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_continuousUseBlocked", 0, 0x2e0, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_useEnt", 0, 0x2e4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422B72E0, props + 1, 114, "DT_Local");
    return 1; }
// @decomp va=0x14064a790 symbol=ClientClassInit_14064A790 status=cleaned name=ClientClassInit<DT_ThirdPersonView> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14064A790() {
    g_ClassSize_141F16C7C = 0x68;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T7(), "m_thirdPersonEntViewOffset.x", 1, 0x0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntViewOffset.y", 1, 0x4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntViewOffset.z", 1, 0x8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntBlendEaseInDuration", 1, 0x18, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntBlendTotalDuration", 1, 0x14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntBlendEaseOutDuration", 1, 0x1c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_thirdPersonEntShouldViewAnglesFollowThirdPersonEnt", 0, 0xc, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_thirdPersonEntPitchIsFreelook", 0, 0xd, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_thirdPersonEntYawIsFreelook", 0, 0xe, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_thirdPersonEntUseFixedDist", 0, 0xf, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_thirdPersonEntFixedClientOnly", 0, 0x10, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_thirdPersonEntPushedInByGeo", 0, 0x11, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_thirdPersonEntDrawViewmodel", 0, 0x12, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntFixedPitch", 1, 0x20, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntFixedYaw", 1, 0x24, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntFixedDist", 1, 0x28, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntFixedHeight", 1, 0x2c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntMinYaw", 1, 0x40, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntMaxYaw", 1, 0x44, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntMinPitch", 1, 0x48, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntMaxPitch", 1, 0x4c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntSpringToCenterRate", 1, 0x50, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_thirdPersonEntLookaheadLowerEntSpeed", 1, 0x54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntLookaheadUpperEntSpeed", 1, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntLookaheadMaxAngle", 1, 0x5c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntLookaheadLerpAheadRate", 1, 0x60, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_thirdPersonEntLookaheadLerpToCenterRate", 1, 0x64, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F167C0, props + 1, 27, "DT_ThirdPersonView");
    return 1; }
// @decomp va=0x1405dfc60 symbol=ClientClassInit_1405DFC60 status=cleaned name=ClientClassInit<DT_TitanSoul> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1405DFC60() {
    g_ClassSize_141F2C2CC = 0xd80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T0(), "m_titan", 0, 0xa00, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T0(), "m_shieldHealth", 0, 0x170, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_shieldHealthMax", 0, 0x174, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_lastRodeoHitTime", 9, 0xba0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T8(), "m_stance", 0, 0xd68, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_playerSettingsNum", 7, 0xd70, 0x0, 8, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_doomed", 0, 0xd6c, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_invalidHealthBarEnt", 0, 0xd78, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_bEjecting", 0, 0xd79, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_isValidRodeoTarget", 0, 0xd7a, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_nextCoreChargeAvailable", 9, 0xba8, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_coreChargeExpireTime", 9, 0xbb0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_coreChargeStartTime", 9, 0xbb8, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_coreUseDuration", 9, 0xbbc, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_damageComboLatestUpdateTime", 9, 0xbc0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_damageComboStartHealth", 0, 0xbc4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T9(), "statuseffectsdata_soul", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F12860, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T0(), "m_bossPlayer", 0, 0x124, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T0(), "m_titanSoulScriptNetData", 0, 0xa08, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T0(), "m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F2BE10, props + 1, 20, "DT_TitanSoul");
    return 1; }
// @decomp va=0x1406df210 symbol=ClientClassInit_1406DF210 status=cleaned name=ClientClassInit<DT_PlayerVehicle> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406DF210() {
    g_ClassSize_1422C74FC = 0x13c0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T10(), "DT_PlayerVehicle", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422B56A0, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T11(), "vehicledriverdata", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422CBFA0, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T11(), "vehiclenondriverdata", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422CD130, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T0(), "m_vehicleDriver", 0, 0x1304, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T8(), "m_vehiclePlayers[0]", 0, 0x130c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T6(), "m_vehiclePlayers", 5, 0x0, 0x0, 16, 0, 0, 0, 4, 4, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_vehiclePlayerCount", 0, 0x131c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_vehicleActivated", 0, 0x1320, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_blockDuckInput", 0, 0x1321, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_vehicleFlags", 0, 0x1324, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_vehicleType", 0, 0x1328, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_vehicleLaunchTime", 1, 0x1330, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_vehicleVelocity", 2, 0x1338, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_overrideVehicleAngles", 2, 0x1358, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_overrideVehicleAnglesUntilTick", 0, 0x1364, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_pushingEnt", 0, 0x138c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T2(), "m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_vecViewOffset.x", 1, 0x34, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_vecViewOffset.y", 1, 0x38, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_vecViewOffset.z", 1, 0x3c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422C7040, props + 1, 20, "DT_PlayerVehicle");
    return 1; }
// @decomp va=0x140631430 symbol=ClientClassInit_140631430 status=cleaned name=ClientClassInit<DT_EntityDissolve> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140631430() {
    g_ClassSize_141F1937C = 0xa80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T12(), "DT_EntityDissolve", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T13(), "m_flStartTime", 9, 0xa08, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_flFadeOutStart", 1, 0xa0c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_flFadeOutLength", 1, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_flFadeOutModelStart", 1, 0xa14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_flFadeOutModelLength", 1, 0xa18, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_flFadeInStart", 1, 0xa1c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_flFadeInLength", 1, 0xa20, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "fadeColorR", 0, 0xa2c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "fadeColorG", 0, 0xa30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T8(), "fadeColorB", 0, 0xa34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_nDissolveType", 0, 0xa24, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_vDissolverOrigin", 2, 0xa3c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_nMagnitude", 0, 0xa48, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T14(), "m_isLethal", 0, 0xa38, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F18EC0, props + 1, 15, "DT_EntityDissolve");
    return 1; }
// @decomp va=0x1405e3c80 symbol=ClientClassInit_1405E3C80 status=cleaned name=ClientClassInit<DT_AnimRelativeData> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1405E3C80() {
    g_ClassSize_141F2241C = 0x78;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T7(), "m_animInitialPos", 2, 0x0, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_animInitialVel", 2, 0xc, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_animInitialRot", 6, 0x18, 0x0, 16, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_animInitialCorrectPos", 2, 0x28, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_animInitialCorrectRot", 6, 0x34, 0x0, 16, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_animEntityToRefOffset", 2, 0x44, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_animEntityToRefRotation", 6, 0x50, 0x0, 16, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_animBlendBeginTime", 9, 0x60, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_animBlendEndTime", 9, 0x64, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_animScriptSequence", 0, 0x68, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T15(), "m_animScriptModel", 0, 0x6c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T16(), "m_animIgnoreParentRot", 0, 0x70, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T0(), "m_animMotionMode", 0, 0x74, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F21F60, props + 1, 13, "DT_AnimRelativeData");
    return 1; }
// @decomp va=0x140693e90 symbol=ClientClassInit_140693E90 status=cleaned name=ClientClassInit<DT_ScriptProp> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140693E90() {
    g_ClassSize_141F189BC = 0x1400;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T10(), "DT_ScriptProp", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F33950, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T17(), "m_title", 4, 0x1360, 0x0, 0, 0, 0, 32, 1, 4294967295, 0, nullptr, nullptr, Proxy_140693D20, nullptr),
        RecvProp(RecvProp::T17(), "m_footstepType", 4, 0x1380, 0x0, 0, 0, 0, 64, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E30, nullptr),
        RecvProp(RecvProp::T11(), "m_minimapData", 10, 0x908, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231F350, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T15(), "m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_nameVisibilityFlags", 0, 0x958, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_iHealth", 0, 0x3e0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_iMaxHealth", 0, 0x510, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T16(), "m_renderColorFriendlyIsValid", 0, 0x13c0, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T16(), "m_renderColorFriendly", 0, 0x13c1, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E20, nullptr),
        RecvProp(RecvProp::T0(), "m_armorType", 0, 0x13c8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_scriptPropFlags", 0, 0x13cc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_scriptPropSmartAmmoLockType", 0, 0x13d0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F18500, props + 1, 13, "DT_ScriptProp");
    return 1; }
// @decomp va=0x14064b2f0 symbol=ClientClassInit_14064B2F0 status=cleaned name=ClientClassInit<DT_PlayerZipline> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14064B2F0() {
    g_ClassSize_141F2B74C = 0x70;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T0(), "m_ziplineReenableWeapons", 0, 0x8, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T2(), "m_mountingZiplineDuration", 1, 0xc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_mountingZiplineAlpha", 1, 0x10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_ziplineStartTime", 9, 0x14, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T3(), "m_ziplineEndTime", 9, 0x18, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T2(), "m_mountingZiplineSourcePosition", 2, 0x1c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_mountingZiplineSourceVelocity", 2, 0x28, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_mountingZiplineTargetPosition", 2, 0x34, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_ziplineUsePosition", 2, 0x4c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_slidingZiplineAlpha", 1, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_lastMoveDir2D", 2, 0x5c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_ziplineReverse", 0, 0x68, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F2B290, props + 1, 12, "DT_PlayerZipline");
    return 1; }
// @decomp va=0x140632890 symbol=ClientClassInit_140632890 status=cleaned name=ClientClassInit<DT_CascadeLight> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140632890() {
    g_ClassSize_141F291EC = 0xb80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T12(), "DT_CascadeLight", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T2(), "m_shadowDirection", 2, 0xa00, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_envLightShadowDirection", 2, 0xa18, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_bEnabled", 0, 0xa2c, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T15(), "m_bEnableShadows", 0, 0xa2d, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T16(), "m_LightColor", 0, 0xa2f, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E20, nullptr),
        RecvProp(RecvProp::T17(), "m_cloudMaskName", 4, 0xa33, 0x0, 0, 0, 0, 260, 1, 4294967295, 0, nullptr, nullptr, Proxy_140632750, nullptr),
        RecvProp(RecvProp::T2(), "m_cloudOffset", 2, 0xb38, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_cloudScale", 1, 0xb44, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F28D30, props + 1, 9, "DT_CascadeLight");
    return 1; }
// @decomp va=0x1406ca6e0 symbol=ClientClassInit_1406CA6E0 status=cleaned name=ClientClassInit<DT_ImportantOnEntSound> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406CA6E0() {
    g_ClassSize_1422C81AC = 0xa40;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T12(), "DT_ImportantOnEntSound", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T0(), "m_networkTableSoundID", 0, 0xa00, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_hAttachedToEntity", 0, 0xa04, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T13(), "m_beginTime", 9, 0xa08, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T15(), "m_hSuppressedClient", 0, 0xa0c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T14(), "m_milesSignal", 0, 0xa10, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422C7CF0, props + 1, 6, "DT_ImportantOnEntSound");
    return 1; }
// @decomp va=0x1406cffd0 symbol=ClientClassInit_1406CFFD0 status=cleaned name=ClientClassInit<DT_BaseBeam> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406CFFD0() {
    g_ClassSize_1422CF62C = 0x68;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T0(), "m_nModelIndex", 0, 0x28, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_nHaloIndex", 0, 0x2c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_nStartFrame", 0, 0x30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_nFrameRate", 0, 0x34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_fLife", 1, 0x38, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_fWidth", 1, 0x3c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_fEndWidth", 1, 0x40, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_nFadeLength", 0, 0x44, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_fAmplitude", 1, 0x48, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_nSpeed", 0, 0x5c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "r", 0, 0x4c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "g", 0, 0x50, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "b", 0, 0x54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "a", 0, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T0(), "m_nFlags", 0, 0x60, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422CF170, props + 1, 15, "DT_BaseBeam");
    return 1; }
} // namespace ClientEntityRecvTables

// ===========================================================================
extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace ClientScriptedRecvTables
{
struct RecvTable;
using RecvVarProxyFn = void (*)();

struct RecvProp
{
    s32             m_RecvType;         // +0x00
    s32             m_Offset;           // +0x04
    s32             m_nFlags;           // +0x08
    s32             m_nSize;            // +0x0c
    s32             m_nExtra10;         // +0x10
    s32             m_nBits;            // +0x14
    s32             m_nStringBufSize;   // +0x18
    s32             m_pad1c;            // +0x1c
    RecvTable*      m_pDataTable;       // +0x20
    const char*     m_pVarName;         // +0x28
    u8              m_pad30[0x10];      // +0x30
    RecvProp*       m_pArrayProp;       // +0x40
    RecvVarProxyFn  m_ProxyFn;          // +0x48
    RecvVarProxyFn  m_DataTableProxyFn; // +0x50
    s32             m_ElementStride;    // +0x58
    s32             m_nElements;        // +0x5c
    s32             m_nArrayStride;     // +0x60
    s32             m_pad64;            // +0x64

    FORCEINLINE void InitZero()
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
    }

    FORCEINLINE RecvProp(const char* name)
    {
        InitZero();
        m_nFlags = 0;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_Offset = 0;
        m_nBits = 0;
        m_ProxyFn = nullptr;
    }

    FORCEINLINE RecvProp(const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy)
    {
        if (type == 5)
        {
            Clear_14119FFD0(this, 0, 0x68);
            m_RecvType = 5;
            m_nElements = nelem;
            m_ElementStride = stride;
            m_nSize = size;
            m_pVarName = name;
            m_pArrayProp = nullptr;
            return;
        }
        InitZero();
        if (type == 10)
        {
            m_Offset = offset;
            m_nFlags = flags;
            m_pVarName = name;
            m_RecvType = 10;
            m_nBits = bits;
            m_DataTableProxyFn = dtProxy;
            m_pDataTable = table;
            return;
        }
        if (type == 4)
        {
            m_pVarName = name;
            m_Offset = offset;
            m_nFlags = flags;
            m_RecvType = 4;
            m_nBits = bits;
            m_nStringBufSize = strbuf;
            m_ProxyFn = proxy;
            return;
        }
        if (type == 1 || type == 2 || type == 3 || type == 5 || type == 6 || type == 9)
        {
            m_pVarName = name;
            m_nFlags = flags;
            m_nSize = size;
            m_Offset = offset;
            m_RecvType = type;
            m_nBits = bits;
            if (strbuf) m_nStringBufSize = strbuf;
            if (nelem != 1) m_nElements = nelem;
            if (arrStride) m_nArrayStride = arrStride;
            m_ProxyFn = proxy;
            return;
        }
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
        if (strbuf) m_nStringBufSize = strbuf;
        if (nelem != 1) m_nElements = nelem;
        if (arrStride) m_nArrayStride = arrStride;
        m_ProxyFn = proxy;
    }
};

static_assert(sizeof(RecvProp) == 0x68, "RecvProp must be 0x68 bytes");

extern "C" void InitRecvTable_1405A7AA0(RecvTable* pTable, RecvProp* pProps, s32 nProps, const char* pName);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E10();
extern "C" void Proxy_1405A7E20();
extern "C" void Proxy_1405A7E90();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_14060A180();
extern "C" void Proxy_14060A370();
extern "C" void Proxy_140744890();
extern "C" void Proxy_14089A5F0();
extern "C" RecvTable g_RecvTable_141F18500;
extern "C" RecvTable g_RecvTable_141F303B0;
extern "C" RecvTable g_RecvTable_1422B56A0;
extern "C" RecvTable g_RecvTable_1422CEA50;
extern "C" RecvTable g_RecvTable_14231E510;
extern "C" RecvTable g_RecvTable_14231EE70;
extern "C" RecvTable g_RecvTable_1423205D0;
extern "C" RecvTable g_RecvTable_142320AB0;
extern "C" RecvTable g_RecvTable_142320F90;
extern "C" RecvTable g_RecvTable_142321950;
extern "C" RecvTable g_RecvTable_142321E30;
extern "C" RecvTable g_RecvTable_142322310;
extern "C" RecvTable g_RecvTable_1423227F0;
extern "C" RecvTable g_RecvTable_142322E00;
extern "C" RecvTable g_RecvTable_142323470;
extern "C" RecvTable g_RecvTable_1423245C0;
extern "C" RecvTable g_RecvTable_142325480;
extern "C" RecvTable g_RecvTable_142327E10;
extern "C" RecvTable g_RecvTable_142328640;
extern "C" RecvTable g_RecvTable_142328D50;
extern "C" RecvTable g_RecvTable_1423292D0;
extern "C" RecvTable g_RecvTable_14232CA80;
extern "C" s32 g_ClassSize_14231E9CC;
extern "C" s32 g_ClassSize_142320A8C;
extern "C" s32 g_ClassSize_142320F6C;
extern "C" s32 g_ClassSize_14232144C;
extern "C" s32 g_ClassSize_142321E0C;
extern "C" s32 g_ClassSize_1423222EC;
extern "C" s32 g_ClassSize_1423227CC;
extern "C" s32 g_ClassSize_142322CAC;
extern "C" s32 g_ClassSize_1423232BC;
extern "C" s32 g_ClassSize_142324A7C;
extern "C" s32 g_ClassSize_14232593C;
extern "C" s32 g_ClassSize_1423282CC;
extern "C" s32 g_ClassSize_142328AFC;
extern "C" s32 g_ClassSize_14232920C;
extern "C" s32 g_ClassSize_14232978C;
extern "C" s32 g_ClassSize_14232CF3C;
} // namespace ClientScriptedRecvTables

namespace ClientScriptedRecvTables
{

// @decomp va=0x140897360 symbol=ClientClassInit_140897360 status=cleaned name=ClientClassInit<DT_ScriptMoverTrainNode> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140897360()
{
    g_ClassSize_1423222EC = 0x1040;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_firstChildEntityLink", 0, 0x9e0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_firstParentEntityLink", 0, 0x9e4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_scriptNameIndex", 0, 0x628, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_14060A180, nullptr),
        RecvProp("m_numSmoothPoints", 0, 0xa00, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_trainNodeMakeSmoothPointsParity", 0, 0xa04, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_tangentType", 0, 0xa08, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_perfectCircularRotation", 0, 0xa0c, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142321E30, props + 1, 11, "DT_ScriptMoverTrainNode");
    return 1;
}

// @decomp va=0x140886c20 symbol=ClientClassInit_140886C20 status=cleaned name=ClientClassInit<DT_ScriptNetData_SNDC_GLOBAL> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140886C20()
{
    g_ClassSize_142328AFC = 0xd80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptNetData_SNDC_GLOBAL", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_142323470, nullptr, Proxy_1405A8010),
        RecvProp("m_bools[0]", 0, 0xc40, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bools", 5, 0x0, 0x0, 16, 0, 0, 0, 16, 1, 0, nullptr, nullptr, nullptr),
        RecvProp("m_ranges[0]", 0, 0xc50, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_ranges", 5, 0x0, 0x0, 64, 0, 0, 0, 32, 2, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s[0]", 0, 0xc90, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_times[0]", 9, 0xcb0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_times", 5, 0x0, 0x0, 96, 0, 0, 0, 24, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_entities[0]", 0, 0xd10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_entities", 5, 0x0, 0x0, 64, 0, 0, 0, 16, 4, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142328640, props + 1, 11, "DT_ScriptNetData_SNDC_GLOBAL");
    return 1;
}

// @decomp va=0x1408872b0 symbol=ClientClassInit_1408872B0 status=cleaned name=ClientClassInit<DT_ScriptNetData_SNDC_PLAYER_GLOBAL> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1408872B0()
{
    g_ClassSize_14232593C = 0xd00;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptNetData_SNDC_PLAYER_GLOBAL", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_142323470, nullptr, Proxy_1405A8010),
        RecvProp("m_bools[0]", 0, 0xc40, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bools", 5, 0x0, 0x0, 8, 0, 0, 0, 8, 1, 0, nullptr, nullptr, nullptr),
        RecvProp("m_ranges[0]", 0, 0xc48, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_ranges", 5, 0x0, 0x0, 64, 0, 0, 0, 32, 2, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s[0]", 0, 0xc88, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s", 5, 0x0, 0x0, 48, 0, 0, 0, 12, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_times[0]", 9, 0xcb8, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_times", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_entities[0]", 0, 0xcd8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_entities", 5, 0x0, 0x0, 16, 0, 0, 0, 4, 4, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142325480, props + 1, 11, "DT_ScriptNetData_SNDC_PLAYER_GLOBAL");
    return 1;
}

// @decomp va=0x1408878c0 symbol=ClientClassInit_1408878C0 status=cleaned name=ClientClassInit<DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1408878C0()
{
    g_ClassSize_142324A7C = 0xd00;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_142323470, nullptr, Proxy_1405A8010),
        RecvProp("m_bools[0]", 0, 0xc40, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bools", 5, 0x0, 0x0, 16, 0, 0, 0, 16, 1, 0, nullptr, nullptr, nullptr),
        RecvProp("m_ranges[0]", 0, 0xc50, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_ranges", 5, 0x0, 0x0, 64, 0, 0, 0, 32, 2, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s[0]", 0, 0xc90, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_times[0]", 9, 0xcb0, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_times", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_entities[0]", 0, 0xcd0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_entities", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1423245C0, props + 1, 11, "DT_ScriptNetData_SNDC_PLAYER_EXCLUSIVE");
    return 1;
}

// @decomp va=0x140887f40 symbol=ClientClassInit_140887F40 status=cleaned name=ClientClassInit<DT_ScriptNetData_SNDC_TITAN_SOUL> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140887F40()
{
    g_ClassSize_14232920C = 0xcc0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptNetData_SNDC_TITAN_SOUL", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_142323470, nullptr, Proxy_1405A8010),
        RecvProp("m_bools[0]", 0, 0xc40, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bools", 5, 0x0, 0x0, 8, 0, 0, 0, 8, 1, 0, nullptr, nullptr, nullptr),
        RecvProp("m_ranges[0]", 0, 0xc48, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_ranges", 5, 0x0, 0x0, 32, 0, 0, 0, 16, 2, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s[0]", 0, 0xc68, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s", 5, 0x0, 0x0, 8, 0, 0, 0, 2, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_times[0]", 9, 0xc70, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_times", 5, 0x0, 0x0, 32, 0, 0, 0, 8, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_entities[0]", 0, 0xc90, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_entities", 5, 0x0, 0x0, 16, 0, 0, 0, 4, 4, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142328D50, props + 1, 11, "DT_ScriptNetData_SNDC_TITAN_SOUL");
    return 1;
}

// @decomp va=0x1408885d0 symbol=ClientClassInit_1408885D0 status=cleaned name=ClientClassInit<DT_ScriptNetData_SNDC_DEATH_BOX> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1408885D0()
{
    g_ClassSize_142320F6C = 0xc80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptNetData_SNDC_DEATH_BOX", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_142323470, nullptr, Proxy_1405A8010),
        RecvProp("m_bools[0]", 0, 0xc40, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bools", 5, 0x0, 0x0, 2, 0, 0, 0, 2, 1, 0, nullptr, nullptr, nullptr),
        RecvProp("m_ranges[0]", 0, 0xc42, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_ranges", 5, 0x0, 0x0, 32, 0, 0, 0, 16, 2, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s[0]", 0, 0xc64, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_int32s", 5, 0x0, 0x0, 4, 0, 0, 0, 1, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_times[0]", 9, 0xc68, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_times", 5, 0x0, 0x0, 4, 0, 0, 0, 1, 4, 0, nullptr, nullptr, nullptr),
        RecvProp("m_entities[0]", 0, 0xc6c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_entities", 5, 0x0, 0x0, 4, 0, 0, 0, 1, 4, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142320AB0, props + 1, 11, "DT_ScriptNetData_SNDC_DEATH_BOX");
    return 1;
}

// @decomp va=0x1408a4850 symbol=ClientClassInit_1408A4850 status=cleaned name=ClientClassInit<DT_TriggerPointGravity> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1408A4850()
{
    g_ClassSize_1423232BC = 0xac0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TriggerPointGravity", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422CEA50, nullptr, Proxy_1405A8010),
        RecvProp("m_pullOuterRadius", 1, 0xa80, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_pullInnerRadius", 1, 0xa84, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_reduceSpeedOuterRadius", 1, 0xa88, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_reduceSpeedInnerRadius", 1, 0xa8c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_pullAccel", 1, 0xa90, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_pullSpeed", 1, 0xa94, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142322E00, props + 1, 7, "DT_TriggerPointGravity");
    return 1;
}

// @decomp va=0x140897da0 symbol=ClientClassInit_140897DA0 status=cleaned name=ClientClassInit<DT_SequenceTransitionerLayer> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140897DA0()
{
    g_ClassSize_1423227CC = 0x38;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_sequenceTransitionerLayerActive", 0, 0x18, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_sequenceTransitionerLayerStartCycle", 8, 0x1c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_sequenceTransitionerLayerSequence", 0, 0x20, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_sequenceTransitionerLayerPlaybackRate", 1, 0x28, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_sequenceTransitionerLayerStartTime", 9, 0x2c, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_sequenceTransitionerLayerFadeOutDuration", 8, 0x30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142322310, props + 1, 6, "DT_SequenceTransitionerLayer");
    return 1;
}

// @decomp va=0x14088e340 symbol=ClientClassInit_14088E340 status=cleaned name=ClientClassInit<DT_ScriptMover> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14088E340()
{
    g_ClassSize_14232144C = 0x1540;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ScriptMover", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F18500, nullptr, Proxy_1405A8010),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 2, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecVelocity", 2, 0x41c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecAngVelocity", 2, 0x128, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentHitbox", 0, 0x7f4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142320F90, props + 1, 6, "DT_ScriptMover");
    return 1;
}

// @decomp va=0x140895bc0 symbol=ClientClassInit_140895BC0 status=cleaned name=ClientClassInit<DT_DoorMover> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140895BC0()
{
    g_ClassSize_142321E0C = 0x1580;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecVelocity", 2, 0x41c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecAngVelocity", 2, 0x128, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("moveparent", 0, 0x1c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentIndex", 0, 0x7f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentHitbox", 0, 0x7f4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentModel", 0, 0x7f8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fadeDist", 1, 0x804, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fEffects", 0, 0x40, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usableType", 0, 0x44, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usablePriority", 0, 0x8c8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usableDistanceOverride", 1, 0x8cc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usableFOV", 1, 0x8d0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usePromptSize", 1, 0x8d4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_holdUsePrompt", 4, 0x6b0, 0x0, 0, 0, 0, 8, 1, 4294967295, 0, nullptr, Proxy_1405A7E90, nullptr),
        RecvProp("m_pressUsePrompt", 4, 0x6b8, 0x0, 0, 0, 0, 8, 1, 4294967295, 0, nullptr, Proxy_1405A7E90, nullptr),
        RecvProp("m_scriptNameIndex", 0, 0x628, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_14060A180, nullptr),
        RecvProp("m_iSignifierName", 4, 0x518, 0x0, 0, 0, 0, 8, 1, 4294967295, 0, nullptr, Proxy_1405A7E90, nullptr),
        RecvProp("m_CollisionGroup", 0, 0x4d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Collision", 10, 0x458, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231EE70, nullptr, Proxy_1405A8010),
        RecvProp("m_doorFlags", 0, 0x1540, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142321950, props + 1, 28, "DT_DoorMover");
    return 1;
}
} // namespace ClientScriptedRecvTables

// ===========================================================================
extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace ClientRecvTablesSingle {
struct RecvTable;
using RecvVarProxyFn = void (*)();
struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable; const char* m_pVarName; u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    s32 m_ElementStride, m_nElements, m_nArrayStride, m_pad64;
    FORCEINLINE void InitZero() { Clear_14119FFD0(this, 0, 0x68); m_nElements = 1; m_ElementStride = -1; }
    FORCEINLINE RecvProp(const char* name) { InitZero(); m_nFlags=0; m_nSize=4; m_nExtra10=0; m_pVarName=name; m_RecvType=0; m_Offset=0; m_nBits=0; m_ProxyFn=nullptr; }
    struct T0 {};
    FORCEINLINE RecvProp(T0, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_ProxyFn = proxy; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_Offset = offset; m_nBits = bits; }
    struct T1 {};
    FORCEINLINE RecvProp(T1, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T2 {};
    FORCEINLINE RecvProp(T2, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_ProxyFn = proxy; m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_nBits = bits; }
    struct T3 {};
    FORCEINLINE RecvProp(T3, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_nFlags = flags; m_nSize = size; m_Offset = offset; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T4 {};
    FORCEINLINE RecvProp(T4, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_DataTableProxyFn = dtProxy; m_ElementStride = stride; m_pDataTable = table; m_Offset = offset; m_nFlags = flags; m_pVarName = name; m_RecvType = type; m_nBits = bits; }
    struct T5 {};
    FORCEINLINE RecvProp(T5, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_nFlags = flags; m_nSize = size; m_Offset = offset; m_RecvType = type; m_ProxyFn = proxy; m_nBits = bits; }
    struct T6 {};
    FORCEINLINE RecvProp(T6, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_ElementStride = stride; m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_pVarName = name; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T7 {};
    FORCEINLINE RecvProp(T7, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { InitZero(); m_pVarName = name; m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T8 {};
    FORCEINLINE RecvProp(T8, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_ElementStride = stride; m_nFlags = flags; m_nSize = size; m_pVarName = name; m_Offset = offset; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T9 {};
    FORCEINLINE RecvProp(T9, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_ProxyFn = proxy; m_nFlags = flags; m_nSize = size; m_Offset = offset; m_RecvType = type; m_nBits = bits; }
    struct T10 {};
    FORCEINLINE RecvProp(T10, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_ElementStride = stride; m_pVarName = name; m_nFlags = flags; m_nSize = size; m_Offset = offset; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T11 {};
    FORCEINLINE RecvProp(T11, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_nFlags = flags; m_nSize = size; m_RecvType = type; m_Offset = offset; m_nBits = bits; m_ProxyFn = proxy; }
    struct T12 {};
    FORCEINLINE RecvProp(T12, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_ElementStride = stride; m_Offset = offset; m_nFlags = flags; m_nSize = size; m_nExtra10 = extra10; m_RecvType = type; m_pVarName = name; m_nBits = bits; m_ProxyFn = proxy; }
    struct T13 {};
    FORCEINLINE RecvProp(T13, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_ElementStride = stride; m_nFlags = flags; m_pVarName = name; m_nSize = size; m_Offset = offset; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
};
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E10();
extern "C" void Proxy_1405A7E20();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_14060A370();
extern "C" void Proxy_140744890();
extern "C" void Proxy_14089A5F0();
extern "C" RecvTable g_RecvTable_141F303B0;
extern "C" RecvTable g_RecvTable_1422B56A0;
extern "C" RecvTable g_RecvTable_1422CEA50;
extern "C" RecvTable g_RecvTable_14231E510;
extern "C" RecvTable g_RecvTable_1423205D0;
extern "C" RecvTable g_RecvTable_1423227F0;
extern "C" RecvTable g_RecvTable_142327E10;
extern "C" RecvTable g_RecvTable_1423292D0;
extern "C" RecvTable g_RecvTable_14232CA80;
extern "C" s32 g_ClassSize_14231E9CC;
extern "C" s32 g_ClassSize_142320A8C;
extern "C" s32 g_ClassSize_142322CAC;
extern "C" s32 g_ClassSize_1423282CC;
extern "C" s32 g_ClassSize_14232978C;
extern "C" s32 g_ClassSize_14232CF3C;
} 
namespace ClientRecvTablesSingle
{

// @decomp va=0x140899ab0 symbol=ClientClassInit_SoundData status=cleaned name=ClientClassInit<DT_SoundData> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_SoundData() {
    g_ClassSize_14232CF3C = 0x20;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T0(), "m_targetEnt", 0, 0x0, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T1(), "m_networkTableID", 0, 0x10, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_soundIsStart", 0, 0x14, 0x0, 1, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T1(), "m_soundID", 7, 0x8, 0x0, 8, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_seek", 1, 0x18, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_14232CA80, props + 1, 5, "DT_SoundData");
    return 1;
}

// @decomp va=0x14089a620 symbol=ClientClassInit_Sprite status=cleaned name=ClientClassInit<DT_Sprite> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_Sprite() {
    g_ClassSize_1423282CC = 0xa80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T4(), "DT_Sprite", 10, 0x0, 0x0, 0, 0, 0, 0, 1, s32(0xffffffff), 0, &g_RecvTable_141F303B0, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T2(), "m_hAttachedToEntity", 0, 0xa18, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T1(), "m_nAttachment", 0, 0xa1c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_flScaleDuration", 1, 0xa3c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T5(), "m_flSpriteScale", 1, 0xa38, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_14089A5F0, nullptr),
        RecvProp(RecvProp::T3(), "m_flSpriteFramerate", 1, 0xa20, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_flGlowProxySize", 1, 0xa44, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_flHDRColorScale", 1, 0xa48, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_flFrame", 1, 0xa24, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_flBrightnessDuration", 1, 0xa34, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T6(), "m_nBrightness", 0, 0xa30, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_clrRenderFriendly", 0, 0xa2c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E20, nullptr),
        RecvProp(RecvProp::T1(), "m_iTeamNum", 0, 0x3f0, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T7(), "m_bWorldSpaceScale", 0, 0xa40, 0x0, 1, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142327E10, props + 1, 14, "DT_Sprite");
    return 1;
}

// @decomp va=0x1408531c0 symbol=ClientClassInit_PlayerDecoy status=cleaned name=ClientClassInit<DT_PlayerDecoy> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_PlayerDecoy() {
    g_ClassSize_14232978C = 0x1380;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T4(), "DT_PlayerDecoy", 10, 0x0, 0x0, 0, 0, 0, 0, 1, s32(0xffffffff), 0, &g_RecvTable_1422B56A0, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T1(), "m_currentState", 0, 0x1300, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_decoyFlags", 0, 0x1304, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_lastPulseTime", 9, 0x130c, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T6(), "m_currentClass", 7, 0x1310, 0x0, 8, 0, 4, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_classModsActive", 7, 0x1318, 0x0, 8, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_iHealth", 0, 0x3e0, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_iMaxHealth", 0, 0x510, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_cloakEndTime", 1, 0x19c, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_14060A370, nullptr),
        RecvProp(RecvProp::T3(), "m_cloakFadeInEndTime", 9, 0x1a0, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T3(), "m_cloakFadeOutStartTime", 1, 0x1a4, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_14060A370, nullptr),
        RecvProp(RecvProp::T3(), "m_cloakFadeInDuration", 1, 0x1a8, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_cloakFlickerAmount", 1, 0x1ac, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_cloakFlickerEndTime", 9, 0x1b0, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T1(), "m_nameVisibilityFlags", 0, 0x958, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1423292D0, props + 1, 15, "DT_PlayerDecoy");
    return 1;
}

// @decomp va=0x1408a3e20 symbol=ClientClassInit_TriggerCylinderHeavy status=cleaned name=ClientClassInit<DT_TriggerCylinderHeavy> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_TriggerCylinderHeavy() {
    g_ClassSize_142322CAC = 0xb00;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T4(), "DT_TriggerCylinderHeavy", 10, 0x0, 0x0, 0, 0, 0, 0, 1, s32(0xffffffff), 0, &g_RecvTable_1422CEA50, nullptr, nullptr, Proxy_1405A8010),
        RecvProp(RecvProp::T1(), "m_triggerFilterMask", 7, 0xa80, 0x0, 8, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_radius", 1, 0xa88, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_aboveHeight", 1, 0xa8c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_belowHeight", 1, 0xa90, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_teslaTrapBaseHeight", 1, 0xa94, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_vertOverride", 1, 0xa98, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_launchPower", 1, 0xa9c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_punchSoftAmount", 1, 0xaa0, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_punchHardAmount", 1, 0xaa4, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T8(), "m_punchRandomBoost", 1, 0xaa8, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_triggerType", 0, 0xaac, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T2(), "m_teslaTrapFXVisible", 0, 0xab0, 0x0, 1, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T9(), "m_teslaTrapObstructedEndTime", 9, 0xab8, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T1(), "m_teslaTrapStart", 0, 0xabc, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T1(), "m_teslaTrapEnd", 0, 0xac0, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T10(), "m_teslaTrapUp", 2, 0xac4, 0x0, 12, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_launchDir", 2, 0xad0, 0x0, 12, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1423227F0, props + 1, 18, "DT_TriggerCylinderHeavy");
    return 1;
}

// @decomp va=0x140800f30 symbol=ClientClassInit_EffectData status=cleaned name=ClientClassInit<DT_EffectData> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_EffectData() {
    g_ClassSize_14231E9CC = 0xa8;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T11(), "m_vOrigin.x", 1, 0x0, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_vOrigin.y", 1, 0x4, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_vOrigin.z", 1, 0x8, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_vStart.x", 1, 0xc, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_vStart.y", 1, 0x10, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_vStart.z", 1, 0x14, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_vAngles", 2, 0x24, 0x0, 12, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_vNormal", 2, 0x18, 0x0, 12, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_effectFlags", 0, 0x30, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_flMagnitude", 1, 0x5c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T8(), "m_flScale", 1, 0x58, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_nAttachmentIndex", 0, 0x64, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_attachmentIndexForViewmodel", 0, 0x68, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_nSurfaceProp", 0, 0x6c, 0x0, 1, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T1(), "m_iEffectName", 0, 0xa0, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_nDamageType", 0, 0x70, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T12(), "m_sharedInt32_A", 0, 0x7c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_effectEntHandle", 0, 0x50, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T1(), "m_otherEntHandle", 0, 0x54, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T1(), "m_nOtherEntIndex", 0, 0x74, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_sharedInt32_B", 0, 0x80, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_iImpactEffectTableIndex", 0, 0x84, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_nColor", 0, 0x88, 0x0, 1, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T3(), "m_flRadius", 1, 0x60, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_persistentWeaponEffect", 0, 0x9c, 0x0, 1, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_14231E510, props + 1, 25, "DT_EffectData");
    return 1;
}

// @decomp va=0x140885520 symbol=ClientClassInit_RopeKeyframe status=cleaned name=ClientClassInit<DT_RopeKeyframe> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_RopeKeyframe() {
    g_ClassSize_142320A8C = 0xf00;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T1(), "m_nChangeCount", 0, 0xe40, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_iRopeMaterialModelIndex", 0, 0xb54, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_hStartPoint", 0, 0xddc, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T1(), "m_hEndPoint", 0, 0xde0, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T1(), "m_hPrevPoint", 0, 0xde4, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T1(), "m_iStartAttachment", 0, 0xde8, 0x0, 2, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp(RecvProp::T1(), "m_iEndAttachment", 0, 0xdea, 0x0, 2, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp(RecvProp::T1(), "m_fLockedPoints", 0, 0xe34, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_lockDirectionCutoffLength", 0, 0xe38, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_lockDirectionStrength", 1, 0xe3c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_Slack", 0, 0xe2c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_ropeLength", 0, 0xe1c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_constraintIterations", 0, 0xe24, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_ropeDampening", 1, 0xe28, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_TextureScale", 1, 0xe30, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_RopeFlags", 0, 0xb50, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T13(), "m_TextureScale", 1, 0xe30, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_nSegments", 0, 0xdd8, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_bConstrainBetweenEndpoints", 0, 0xed0, 0x0, 1, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T1(), "m_subdivStackCount", 0, 0xe14, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_subdivSliceCount", 0, 0xe18, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_Width", 1, 0xe44, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_flScrollSpeed", 1, 0xb4c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_ropeZiplineAutoDetachDistance", 1, 0xa00, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_ziplineSagEnable", 0, 0xa04, 0x0, 1, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp(RecvProp::T3(), "m_ziplineSagHeight", 1, 0xa08, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_ziplineMoveSpeedScale", 1, 0xb00, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_wiggleFadeStartTime", 9, 0xb04, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T3(), "m_wiggleEndTime", 9, 0xb08, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T3(), "m_wiggleMaxLen", 1, 0xb0c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_wiggleMagnitude", 1, 0xb10, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_wiggleSpeed", 1, 0xb14, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_localOrigin", 2, 0x4, 0x0, 12, 0, 16, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "moveparent", 0, 0x1c, 0x0, 4, 0, 16, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T6(), "m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_parentAttachmentIndex", 0, 0x7f0, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_parentAttachmentHitbox", 0, 0x7f4, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_parentAttachmentModel", 0, 0x7f8, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T1(), "m_hOwnerEntity", 0, 0x43c, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_140744890, nullptr),
        RecvProp(RecvProp::T1(), "m_visibilityFlags", 0, 0x3e8, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
        RecvProp(RecvProp::T3(), "m_fadeDist", 1, 0x804, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1423205D0, props + 1, 41, "DT_RopeKeyframe");
    return 1;
}
} // namespace ClientRecvTablesSingle

// ===========================================================================
extern "C" void* Clear_14119FFD0(void*, int, size_t);
namespace RecvPlayerTeamShared {
struct RecvTable;
using RecvVarProxyFn = void (*)();
struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable; const char* m_pVarName; u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    s32 m_ElementStride, m_nElements, m_nArrayStride, m_pad64;
    FORCEINLINE void InitZero() { Clear_14119FFD0(this, 0, 0x68); m_nElements = 1; m_ElementStride = -1; }
    FORCEINLINE RecvProp(const char* name) { InitZero(); m_nFlags=0; m_nSize=4; m_nExtra10=0; m_pVarName=name; m_RecvType=0; m_Offset=0; m_nBits=0; m_ProxyFn=nullptr; }
    struct T0 {};
    FORCEINLINE RecvProp(T0, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { Clear_14119FFD0(this, 0, 0x68); m_nElements = nelem; m_pVarName = name; m_ElementStride = stride; m_nFlags = flags; m_nSize = size; m_Offset = offset; m_RecvType = type; m_nBits = bits; m_ProxyFn = proxy; }
    struct T1 {};
    FORCEINLINE RecvProp(T1, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn arrProp, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) { InitZero(); m_nFlags=0; m_nSize=4; m_nExtra10=0; m_pVarName=name; m_RecvType=0; m_Offset=offset; m_nBits=0; m_ProxyFn=nullptr; }
};
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);
extern "C" void Proxy_1405A7B90();
extern "C" RecvTable g_RecvTable_141F22440;
extern "C" s32 g_ClassSize_141F228FC;
} 
namespace RecvPlayerTeamShared
{
// @decomp va=0x1406526d0 symbol=ClientClassInit_PlayerTeamShared status=cleaned name=ClientClassInit<DT_PlayerTeamShared> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_PlayerTeamShared() {
    g_ClassSize_141F228FC = 0x41c0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T0(), "m_lastTimeDamagedByOtherPlayer", 9, 0x2ae0, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_lastTimeDamagedByNPC", 9, 0x2ae4, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_lastTimeDidDamageToOtherPlayer", 9, 0x2ae8, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T0(), "m_lastTimeDidDamageToNPC", 9, 0x2aec, 0x0, 4, 0, 8, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp(RecvProp::T1(), "m_healResources_healthTarget", 0, 0x21a4, 0x0, 4, 0, 0, 0, 1, s32(0xffffffff), 0, nullptr, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F22440, props + 1, 5, "DT_PlayerTeamShared");
    return 1;
}
} // namespace RecvPlayerTeamShared

// ===========================================================================
extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace RecvTeamTable
{
struct RecvTable;
using RecvVarProxyFn = void (*)();

struct RecvProp
{
    s32             m_RecvType;         // +0x00
    s32             m_Offset;           // +0x04
    s32             m_nFlags;           // +0x08
    s32             m_nSize;            // +0x0c
    s32             m_nExtra10;         // +0x10
    s32             m_nBits;            // +0x14
    s32             m_nStringBufSize;   // +0x18
    s32             m_pad1c;            // +0x1c
    RecvTable*      m_pDataTable;       // +0x20
    const char*     m_pVarName;         // +0x28
    u8              m_pad30[0x10];      // +0x30
    RecvVarProxyFn  m_pArrayProp;       // +0x40
    RecvVarProxyFn  m_ProxyFn;          // +0x48
    RecvVarProxyFn  m_DataTableProxyFn; // +0x50
    s32             m_ElementStride;    // +0x58
    s32             m_nElements;        // +0x5c
    s32             m_nArrayStride;     // +0x60
    s32             m_pad64;            // +0x64

    FORCEINLINE void InitZero()
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
    }

    FORCEINLINE RecvProp(const char* name)
    {
        InitZero();
        m_nFlags = 0;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_Offset = 0;
        m_nBits = 0;
        m_ProxyFn = nullptr;
    }

    struct TInt {};
    FORCEINLINE RecvProp(TInt, const char* name, s32 offset, RecvVarProxyFn proxy)
    {
        InitZero();
        m_nFlags = 0;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_Offset = offset;
        m_nBits = 0;
        m_ProxyFn = proxy;
    }

    struct TStr {};
    FORCEINLINE RecvProp(TStr, const char* name, s32 offset, s32 bufSize, RecvVarProxyFn proxy)
    {
        InitZero();
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = 0;
        m_RecvType = 4;
        m_nBits = 0;
        m_nStringBufSize = bufSize;
        m_ProxyFn = proxy;
    }

    struct TArrElem {};
    FORCEINLINE RecvProp(TArrElem, const char* name, RecvVarProxyFn proxy)
    {
        InitZero();
        m_nFlags = 0;
        m_nSize = -1;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_Offset = 0;
        m_nBits = 0;
        m_ProxyFn = proxy;
    }

    struct TArr {};
    FORCEINLINE RecvProp(TArr, const char* name, s32 nelem, RecvVarProxyFn lenProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_RecvType = 5;
        m_nElements = nelem;
        m_ElementStride = 0;
        m_nSize = 0;
        m_pVarName = name;
        m_pArrayProp = lenProxy;
    }
};
static_assert(sizeof(RecvProp) == 0x68, "RecvProp");

extern "C" void InitRecvTable_1405A7AA0(RecvTable* pTable, RecvProp* pProps, s32 nProps, const char* pName);
extern "C" void Proxy_1406CD120();
extern "C" void Proxy_1405A7E30();
extern "C" void Proxy_1406CD1C0();
extern "C" void LenProxy_1406CD1E0();
extern "C" RecvTable g_RecvTable_1422C2E90;
extern "C" s32 g_ClassSize_1422C334C;
} // namespace RecvTeamTable

namespace RecvTeamTable
{

// @decomp va=0x1406cd310 symbol=ClientClassInit_Team status=cleaned name=ClientClassInit<DT_Team> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_Team()
{
    g_ClassSize_1422C334C = 0xb80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::TInt(), "m_iTeamTeamNum", 0xa14, nullptr),
        RecvProp(RecvProp::TInt(), "m_score", 0xa00, Proxy_1406CD120),
        RecvProp(RecvProp::TInt(), "m_score2", 0xa04, Proxy_1406CD120),
        RecvProp(RecvProp::TInt(), "m_kills", 0xa08, Proxy_1406CD120),
        RecvProp(RecvProp::TInt(), "m_deaths", 0xa0c, Proxy_1406CD120),
        RecvProp(RecvProp::TInt(), "m_iRoundsWon", 0xa10, Proxy_1406CD120),
        RecvProp(RecvProp::TStr(), "m_szTeamname", 0xa38, 0x100, Proxy_1405A7E30),
        RecvProp(RecvProp::TInt(), "m_reservedPlayerCount", 0xb38, nullptr),
        RecvProp(RecvProp::TInt(), "m_connectingPlayerCount", 0xb3c, nullptr),
        RecvProp(RecvProp::TInt(), "m_loadingPlayerCount", 0xb40, nullptr),
        RecvProp(RecvProp::TArrElem(), "player_array_element", Proxy_1406CD1C0),
        RecvProp(RecvProp::TArr(), "\"player_array\"", 0x80, LenProxy_1406CD1E0),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422C2E90, props + 1, 12, "DT_Team");
    return 1;
}
} // namespace RecvTeamTable

// ===========================================================================
extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace ClientRecvTablesBatch
{
struct RecvTable;
using RecvVarProxyFn = void (*)();

struct RecvProp
{
    s32             m_RecvType;         // +0x00
    s32             m_Offset;           // +0x04
    s32             m_nFlags;           // +0x08
    s32             m_nSize;            // +0x0c
    s32             m_nExtra10;         // +0x10
    s32             m_nBits;            // +0x14
    s32             m_nStringBufSize;   // +0x18
    s32             m_pad1c;            // +0x1c
    RecvTable*      m_pDataTable;       // +0x20
    const char*     m_pVarName;         // +0x28
    u8              m_pad30[0x10];      // +0x30
    RecvProp*       m_pArrayProp;       // +0x40
    RecvVarProxyFn  m_ProxyFn;          // +0x48
    RecvVarProxyFn  m_DataTableProxyFn; // +0x50
    s32             m_ElementStride;    // +0x58
    s32             m_nElements;        // +0x5c
    s32             m_nArrayStride;     // +0x60
    s32             m_pad64;            // +0x64

    FORCEINLINE void InitZero()
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
    }

    FORCEINLINE RecvProp(const char* name)
    {
        InitZero();
        m_nFlags = 0;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_Offset = 0;
        m_nBits = 0;
        m_ProxyFn = nullptr;
    }

    FORCEINLINE RecvProp(const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 strbuf, s32 nelem, s32 stride, s32 arrStride, RecvTable* table, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy)
    {
        if (type == 5)
        {
            Clear_14119FFD0(this, 0, 0x68);
            m_pVarName = name;
            m_RecvType = 5;
            m_nElements = nelem;
            m_ElementStride = stride;
            m_nSize = size;
            m_pArrayProp = nullptr;
            return;
        }
        InitZero();
        if (type == 10)
        {
            m_Offset = offset;
            m_nFlags = flags;
            m_pVarName = name;
            m_RecvType = 10;
            m_nBits = bits;
            m_DataTableProxyFn = dtProxy;
            m_pDataTable = table;
            return;
        }
        if (type == 4)
        {
            m_pVarName = name;
            m_Offset = offset;
            m_nFlags = flags;
            m_RecvType = 4;
            m_nBits = bits;
            m_nStringBufSize = strbuf;
            m_ProxyFn = proxy;
            return;
        }
        if (type == 1 || type == 2 || type == 3 || type == 5 || type == 6 || type == 9)
        {
            m_pVarName = name;
            m_nFlags = flags;
            m_nSize = size;
            m_Offset = offset;
            m_RecvType = type;
            m_nBits = bits;
            if (strbuf) m_nStringBufSize = strbuf;
            if (nelem != 1) m_nElements = nelem;
            if (arrStride) m_nArrayStride = arrStride;
            m_ProxyFn = proxy;
            return;
        }
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
        if (strbuf) m_nStringBufSize = strbuf;
        if (nelem != 1) m_nElements = nelem;
        if (arrStride) m_nArrayStride = arrStride;
        m_ProxyFn = proxy;
    }
};

static_assert(sizeof(RecvProp) == 0x68, "RecvProp must be 0x68 bytes");

extern "C" void InitRecvTable_1405A7AA0(RecvTable* pTable, RecvProp* pProps, s32 nProps, const char* pName);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E10();
extern "C" void Proxy_1405A7E20();
extern "C" void Proxy_1405A7E30();
extern "C" void Proxy_1405A7E90();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_1405DA880();
extern "C" void Proxy_140632750();
extern "C" void Proxy_14063D4A0();
extern "C" void Proxy_14063D500();
extern "C" void Proxy_140693D20();
extern "C" void Proxy_140744880();
extern "C" void Proxy_140744890();
extern "C" void Proxy_1407448C0();
extern "C" void Proxy_1407448E0();
extern "C" void Proxy_140744900();
extern "C" RecvTable g_RecvTable_141F12380;
extern "C" RecvTable g_RecvTable_141F12860;
extern "C" RecvTable g_RecvTable_141F12D40;
extern "C" RecvTable g_RecvTable_141F13700;
extern "C" RecvTable g_RecvTable_141F15E00;
extern "C" RecvTable g_RecvTable_141F167C0;
extern "C" RecvTable g_RecvTable_141F18500;
extern "C" RecvTable g_RecvTable_141F18EC0;
extern "C" RecvTable g_RecvTable_141F193A0;
extern "C" RecvTable g_RecvTable_141F19880;
extern "C" RecvTable g_RecvTable_141F1AB40;
extern "C" RecvTable g_RecvTable_141F1D5F0;
extern "C" RecvTable g_RecvTable_141F1DB70;
extern "C" RecvTable g_RecvTable_141F1E050;
extern "C" RecvTable g_RecvTable_141F1EAB0;
extern "C" RecvTable g_RecvTable_141F1F8B0;
extern "C" RecvTable g_RecvTable_141F21F60;
extern "C" RecvTable g_RecvTable_141F22440;
extern "C" RecvTable g_RecvTable_141F252D0;
extern "C" RecvTable g_RecvTable_141F269B0;
extern "C" RecvTable g_RecvTable_141F27050;
extern "C" RecvTable g_RecvTable_141F278B0;
extern "C" RecvTable g_RecvTable_141F28D30;
extern "C" RecvTable g_RecvTable_141F29AA0;
extern "C" RecvTable g_RecvTable_141F2AB20;
extern "C" RecvTable g_RecvTable_141F2B290;
extern "C" RecvTable g_RecvTable_141F2BE10;
extern "C" RecvTable g_RecvTable_141F303B0;
extern "C" RecvTable g_RecvTable_141F33950;
extern "C" RecvTable g_RecvTable_1422B56A0;
extern "C" RecvTable g_RecvTable_1422B72E0;
extern "C" RecvTable g_RecvTable_1422B77C0;
extern "C" RecvTable g_RecvTable_1422C3370;
extern "C" RecvTable g_RecvTable_1422C46F0;
extern "C" RecvTable g_RecvTable_1422C4BD0;
extern "C" RecvTable g_RecvTable_1422C5590;
extern "C" RecvTable g_RecvTable_1422C7040;
extern "C" RecvTable g_RecvTable_1422C7CF0;
extern "C" RecvTable g_RecvTable_1422CBFA0;
extern "C" RecvTable g_RecvTable_1422CD130;
extern "C" RecvTable g_RecvTable_1422CF170;
extern "C" RecvTable g_RecvTable_1422CF6D0;
extern "C" RecvTable g_RecvTable_1422D28B0;
extern "C" RecvTable g_RecvTable_1422D3650;
extern "C" RecvTable g_RecvTable_1422D7620;
extern "C" RecvTable g_RecvTable_14231EE70;
extern "C" RecvTable g_RecvTable_14231F350;
extern "C" s32 g_ClassSize_141F131FC;
extern "C" s32 g_ClassSize_141F13BBC;
extern "C" s32 g_ClassSize_141F162BC;
extern "C" s32 g_ClassSize_141F16C7C;
extern "C" s32 g_ClassSize_141F189BC;
extern "C" s32 g_ClassSize_141F1937C;
extern "C" s32 g_ClassSize_141F1985C;
extern "C" s32 g_ClassSize_141F19D3C;
extern "C" s32 g_ClassSize_141F1AFFC;
extern "C" s32 g_ClassSize_141F1DAAC;
extern "C" s32 g_ClassSize_141F1E02C;
extern "C" s32 g_ClassSize_141F1FD6C;
extern "C" s32 g_ClassSize_141F2241C;
extern "C" s32 g_ClassSize_141F228FC;
extern "C" s32 g_ClassSize_141F2578C;
extern "C" s32 g_ClassSize_141F2750C;
extern "C" s32 g_ClassSize_141F291EC;
extern "C" s32 g_ClassSize_141F29F5C;
extern "C" s32 g_ClassSize_141F2AFDC;
extern "C" s32 g_ClassSize_141F2B74C;
extern "C" s32 g_ClassSize_141F2C2CC;
extern "C" s32 g_ClassSize_141F33E0C;
extern "C" s32 g_ClassSize_1422B779C;
extern "C" s32 g_ClassSize_1422B7C7C;
extern "C" s32 g_ClassSize_1422C382C;
extern "C" s32 g_ClassSize_1422C508C;
extern "C" s32 g_ClassSize_1422C5A4C;
extern "C" s32 g_ClassSize_1422C74FC;
extern "C" s32 g_ClassSize_1422C81AC;
extern "C" s32 g_ClassSize_1422CD5EC;
extern "C" s32 g_ClassSize_1422CFB8C;
extern "C" s32 g_ClassSize_1422D2D6C;
extern "C" s32 g_ClassSize_1422D3B0C;
extern "C" s32 g_ClassSize_1422D7ADC;
} // namespace ClientRecvTablesBatch

namespace ClientRecvTablesBatch
{


// @decomp va=0x140691b90 symbol=ClientClassInit_140691B90 status=cleaned name=ClientClassInit<DT_PropSurvival> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140691B90()
{
    g_ClassSize_141F19D3C = 0x1340;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("moveparent", 0, 0x1c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentIndex", 0, 0x7f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentModel", 0, 0x7f8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nSkin", 0, 0xe48, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_skinMod", 0, 0xe4c, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_camoIndex", 0, 0xe54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nBody", 0, 0xe50, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_visibilityFlags", 0, 0x3e8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fEffects", 0, 0x40, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fadeDist", 1, 0x804, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_CollisionGroup", 0, 0x4d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Collision", 10, 0x458, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231EE70, nullptr, Proxy_1405A8010),
        RecvProp("m_ammoInClip", 0, 0x1304, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_customScriptInt", 0, 0x1308, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_survivalProperty", 0, 0x130c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_weaponNameIndex", 0, 0x1310, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_modBitField", 0, 0x1314, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iSignifierName", 4, 0x518, 0x0, 0, 0, 0, 8, 1, 4294967295, 0, nullptr, Proxy_1405A7E90, nullptr),
        RecvProp("m_usableType", 0, 0x44, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usablePriority", 0, 0x8c8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usableDistanceOverride", 1, 0x8cc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usableFOV", 1, 0x8d0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_usePromptSize", 1, 0x8d4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_realmsBitMask", 7, 0x9e8, 0x0, 8, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F19880, props + 1, 32, "DT_PropSurvival");
    return 1;
}




// @decomp va=0x140691260 symbol=ClientClassInit_140691260 status=cleaned name=ClientClassInit<DT_DynamicPropLightweight> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140691260()
{
    g_ClassSize_141F29F5C = 0x1340;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("moveparent", 0, 0x1c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentIndex", 0, 0x7f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentModel", 0, 0x7f8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nSkin", 0, 0xe48, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_skinMod", 0, 0xe4c, 0x0, 2, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E10, nullptr),
        RecvProp("m_visibilityFlags", 0, 0x3e8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fEffects", 0, 0x40, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fadeDist", 1, 0x804, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_CollisionGroup", 0, 0x4d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Collision", 10, 0x458, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231EE70, nullptr, Proxy_1405A8010),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F29AA0, props + 1, 18, "DT_DynamicPropLightweight");
    return 1;
}

// @decomp va=0x1405db100 symbol=ClientClassInit_1405DB100 status=cleaned name=ClientClassInit<DT_AI_BaseNPC> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1405DB100()
{
    g_ClassSize_1422B7C7C = 0x1a40;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_AI_BaseNPC", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F1E050, nullptr, Proxy_1405A8010),
        RecvProp("m_iHealth", 0, 0x3e0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iMaxHealth", 0, 0x510, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_lifeState", 0, 0x730, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_inventory", 10, 0x16b0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F12380, nullptr, Proxy_1405A8010),
        RecvProp("m_fireteamSlotIndex", 0, 0x1880, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("statuseffectsdata_npc", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F269B0, nullptr, Proxy_1405A8010),
        RecvProp("m_title", 4, 0x1a11, 0x0, 0, 0, 0, 32, 1, 4294967295, 0, nullptr, Proxy_1405DA880, nullptr),
        RecvProp("m_aiSettingsIndex", 0, 0x1a34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_subclass", 0, 0x1a38, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_aiSprinting", 0, 0x19ea, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_aiNetworkFlags", 0, 0x1a0c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_isHologram", 0, 0x1a10, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_localOrigin", 2, 0x4, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 2, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_hGroundEntity", 0, 0x3dc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422B77C0, props + 1, 16, "DT_AI_BaseNPC");
    return 1;
}


// @decomp va=0x14063d650 symbol=ClientClassInit_14063D650 status=cleaned name=ClientClassInit<DT_MovieDisplay> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14063D650()
{
    g_ClassSize_141F2AFDC = 0xb80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_MovieDisplay", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, Proxy_1405A8010),
        RecvProp("m_bEnabled", 0, 0xa00, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bLooping", 0, 0xa01, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_szMovieFilename", 4, 0xa03, 0x0, 0, 0, 0, 128, 1, 4294967295, 0, nullptr, Proxy_14063D4A0, nullptr),
        RecvProp("m_szGroupName", 4, 0xa83, 0x0, 0, 0, 0, 128, 1, 4294967295, 0, nullptr, Proxy_1405A7E30, nullptr),
        RecvProp("m_szExternalAudioFilename", 4, 0xb03, 0x0, 0, 0, 0, 64, 1, 4294967295, 0, nullptr, Proxy_14063D500, nullptr),
        RecvProp("m_bStretchToFill", 0, 0xb43, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bLetterbox", 0, 0xb44, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bPausesWithClient", 0, 0xb45, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bForcedSlave", 0, 0xb46, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bUseCustomUVs", 0, 0xb47, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_flUMin", 1, 0xb4c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flUMax", 1, 0xb50, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flVMin", 1, 0xb54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flVMax", 1, 0xb58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F2AB20, props + 1, 15, "DT_MovieDisplay");
    return 1;
}

// @decomp va=0x14063b110 symbol=ClientClassInit_14063B110 status=cleaned name=ClientClassInit<DT_FuncBrushLightweight> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14063B110()
{
    g_ClassSize_141F1E02C = 0xa80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("moveparent", 0, 0x1c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentIndex", 0, 0x7f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentHitbox", 0, 0x7f4, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_parentAttachmentModel", 0, 0x7f8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_visibilityFlags", 0, 0x3e8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_CollisionGroup", 0, 0x4d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Collision", 10, 0x458, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231EE70, nullptr, Proxy_1405A8010),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F1DB70, props + 1, 15, "DT_FuncBrushLightweight");
    return 1;
}

// @decomp va=0x14062ba50 symbol=ClientClassInit_14062BA50 status=cleaned name=ClientClassInit<DT_ColorCorrection> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14062BA50()
{
    g_ClassSize_141F1985C = 0xb80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_ColorCorrection", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, Proxy_1405A8010),
        RecvProp("m_localOrigin", 2, 0xa00, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_hOwnerEntity", 0, 0x43c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_MinFalloff", 1, 0xa0c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_MaxFalloff", 1, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flCurWeight", 1, 0xa20, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flMaxWeight", 1, 0xa1c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flFadeInDuration", 1, 0xa14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flFadeOutDuration", 1, 0xa18, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_netLookupFilename", 4, 0xa24, 0x0, 0, 0, 0, 260, 1, 4294967295, 0, nullptr, Proxy_1405A7E30, nullptr),
        RecvProp("m_bEnabled", 0, 0xb28, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bMaster", 0, 0xb29, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bClientSide", 0, 0xb2a, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bExclusive", 0, 0xb2b, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F193A0, props + 1, 14, "DT_ColorCorrection");
    return 1;
}

// @decomp va=0x1406cf310 symbol=ClientClassInit_1406CF310 status=cleaned name=ClientClassInit<DT_HardPointEntity> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406CF310()
{
    g_ClassSize_1422CFB8C = 0xa40;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_localOrigin", 2, 0x4, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iTeamNum", 0, 0x3f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_state", 0, 0xa04, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_estimatedCaptureTime", 1, 0xa08, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_140744900, nullptr),
        RecvProp("m_progressRefPoint", 1, 0xa0c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448E0, nullptr),
        RecvProp("m_teamMilitiaAICount", 0, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_teamIMCAICount", 0, 0xa14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_teamMilitiaPlayerCount", 0, 0xa18, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_teamIMCPlayerCount", 0, 0xa1c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_teamMilitiaPlayerTitanCount", 0, 0xa20, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_teamIMCPlayerTitanCount", 0, 0xa24, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1407448C0, nullptr),
        RecvProp("m_hardpointID", 0, 0xa28, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_terminal", 0, 0xa30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_minimapData", 10, 0x908, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231F350, nullptr, Proxy_1405A8010),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422CF6D0, props + 1, 14, "DT_HardPointEntity");
    return 1;
}



// @decomp va=0x1406d2a10 symbol=ClientClassInit_1406D2A10 status=cleaned name=ClientClassInit<DT_TEExplosion> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406D2A10()
{
    g_ClassSize_1422C5A4C = 0x88;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TEExplosion", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422C46F0, nullptr, Proxy_1405A8010),
        RecvProp("m_fScale", 1, 0x38, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nFrameRate", 0, 0x3c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nFlags", 0, 0x40, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecNormal", 2, 0x44, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_chMaterialType", 0, 0x50, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_nRadius", 0, 0x54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nInnerRadius", 0, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nMagnitude", 0, 0x5c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_impactEffectTableIndex", 0, 0x60, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_surfaceProp", 0, 0x64, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_owner", 0, 0x68, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_victim", 0, 0x6c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422C5590, props + 1, 13, "DT_TEExplosion");
    return 1;
}


// @decomp va=0x1406d1290 symbol=ClientClassInit_1406D1290 status=cleaned name=ClientClassInit<DT_TEBreakModel> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406D1290()
{
    g_ClassSize_1422D2D6C = 0x70;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TEBreakModel", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F1EAB0, nullptr, Proxy_1405A8010),
        RecvProp("m_vecOrigin", 2, 0x28, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.x", 1, 0x34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.y", 1, 0x38, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.z", 1, 0x3c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecSize", 2, 0x40, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecVelocity", 2, 0x4c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x5c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nRandomization", 0, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nCount", 0, 0x60, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fTime", 1, 0x64, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nFlags", 0, 0x68, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422D28B0, props + 1, 12, "DT_TEBreakModel");
    return 1;
}

// @decomp va=0x1405faec0 symbol=ClientClassInit_1405FAEC0 status=cleaned name=ClientClassInit<DT_BoneFollower> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1405FAEC0()
{
    g_ClassSize_141F13BBC = 0xa40;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin", 2, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localAngles", 2, 0x428, 0x0, 12, 0, 1, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_CollisionGroup", 0, 0x4d8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Collision", 10, 0x458, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_14231EE70, nullptr, Proxy_1405A8010),
        RecvProp("m_modelIndex", 0, 0xa00, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_boneIndex", 0, 0xa04, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_hOwnerEntity", 0, 0x43c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F13700, props + 1, 12, "DT_BoneFollower");
    return 1;
}

// @decomp va=0x140630b20 symbol=ClientClassInit_140630B20 status=cleaned name=ClientClassInit<DT_EnvWindShared> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140630B20()
{
    g_ClassSize_141F1FD6C = 0x178;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_iMinWind", 0, 0x10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iMaxWind", 0, 0x14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iMinGust", 0, 0x1c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iMaxGust", 0, 0x20, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flMinGustDelay", 1, 0x24, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flMaxGustDelay", 1, 0x28, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iGustDirChange", 0, 0x30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iWindSeed", 0, 0xc, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iInitialWindDir", 0, 0x70, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flInitialWindSpeed", 1, 0x74, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flStartTime", 9, 0x8, 0x0, 4, 0, 8, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7B90, nullptr),
        RecvProp("m_flGustDuration", 1, 0x2c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F1F8B0, props + 1, 12, "DT_EnvWindShared");
    return 1;
}

// @decomp va=0x140647ee0 symbol=ClientClassInit_140647EE0 status=cleaned name=ClientClassInit<DT_PhysicsProp> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140647EE0()
{
    g_ClassSize_141F2750C = 0x1380;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_PhysicsProp", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F278B0, nullptr, Proxy_1405A8010),
        RecvProp("m_bAwake", 0, 0x1308, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_ignoresCollisionWithPlayers", 0, 0x1309, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_isRolling", 0, 0x130a, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_networkTableRollSoundId", 0, 0x130c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_spawnflags", 0, 0x94, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_iPhysicsMode", 0, 0x1338, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fMass", 1, 0x133c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_collisionMins", 2, 0x1340, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_collisionMaxs", 2, 0x134c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F27050, props + 1, 10, "DT_PhysicsProp");
    return 1;
}

// @decomp va=0x1406d6830 symbol=ClientClassInit_1406D6830 status=cleaned name=ClientClassInit<DT_TEPhysicsProp> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406D6830()
{
    g_ClassSize_1422C508C = 0x60;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TEPhysicsProp", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F1EAB0, nullptr, Proxy_1405A8010),
        RecvProp("m_vecOrigin", 2, 0x28, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.x", 1, 0x34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.y", 1, 0x38, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_angRotation.z", 1, 0x3c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecVelocity", 2, 0x40, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nModelIndex", 0, 0x4c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nFlags", 0, 0x54, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nSkin", 0, 0x50, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nEffects", 0, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422C4BD0, props + 1, 10, "DT_TEPhysicsProp");
    return 1;
}


// @decomp va=0x1406d3210 symbol=ClientClassInit_1406D3210 status=cleaned name=ClientClassInit<DT_TEShatterSurface> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406D3210()
{
    g_ClassSize_1422D7ADC = 0x78;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TEShatterSurface", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F1EAB0, nullptr, Proxy_1405A8010),
        RecvProp("m_vecOrigin", 2, 0x28, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecAngles", 2, 0x34, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecForce", 2, 0x40, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecForcePos", 2, 0x4c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flWidth", 1, 0x58, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flHeight", 1, 0x5c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flShardSize", 1, 0x60, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nSurfaceType", 0, 0x70, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422D7620, props + 1, 9, "DT_TEShatterSurface");
    return 1;
}

// @decomp va=0x14062f400 symbol=ClientClassInit_14062F400 status=cleaned name=ClientClassInit<DT_DynamicLight> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14062F400()
{
    g_ClassSize_141F1AFFC = 0xa40;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_DynamicLight", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, Proxy_1405A8010),
        RecvProp("m_Flags", 0, 0xa00, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_LightStyle", 0, 0xa01, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_Radius", 1, 0xa04, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_Exponent", 0, 0xa08, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_InnerAngle", 1, 0xa0c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_OuterAngle", 1, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_SpotRadius", 1, 0xa14, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F1AB40, props + 1, 8, "DT_DynamicLight");
    return 1;
}

// @decomp va=0x1406e1780 symbol=ClientClassInit_1406E1780 status=cleaned name=ClientClassInit<DT_VGuiScreen> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406E1780()
{
    g_ClassSize_1422D3B0C = 0xb00;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_VGuiScreen", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, Proxy_1405A8010),
        RecvProp("m_flWidth", 1, 0xa00, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_flHeight", 1, 0xa04, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_fScreenFlags", 0, 0xa34, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nPanelName", 0, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nAttachmentIndex", 0, 0xa2c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744880, nullptr),
        RecvProp("m_nOverlayMaterial", 0, 0xa30, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_hPlayerOwner", 0, 0xab8, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422D3650, props + 1, 8, "DT_VGuiScreen");
    return 1;
}

// @decomp va=0x140652320 symbol=ClientClassInit_140652320 status=cleaned name=ClientClassInit<DT_PortalNonLocalPlayerExclusive> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140652320()
{
    g_ClassSize_141F2578C = 0x41c0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_localOrigin", 3, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin.z", 1, 0x5c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_pusher", 0, 0x24, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_originRelativeToPusher", 2, 0x28, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F252D0, props + 1, 7, "DT_PortalNonLocalPlayerExclusive");
    return 1;
}


// @decomp va=0x1405e0ec0 symbol=ClientClassInit_1405E0EC0 status=cleaned name=ClientClassInit<DT_AmbientGeneric> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1405E0EC0()
{
    g_ClassSize_141F131FC = 0xa80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_AmbientGeneric", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F303B0, nullptr, Proxy_1405A8010),
        RecvProp("m_networkTableSoundID", 0, 0xa10, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_networkedSegmentEndpointWorldSpace", 2, 0xa18, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_isEnabled", 0, 0xa04, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_hasPolylineSegments", 0, 0xa24, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_radius", 1, 0xa00, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F12D40, props + 1, 6, "DT_AmbientGeneric");
    return 1;
}

// @decomp va=0x1406487f0 symbol=ClientClassInit_1406487F0 status=cleaned name=ClientClassInit<DT_StatueProp> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406487F0()
{
    g_ClassSize_141F162BC = 0x13c0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_StatueProp", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F27050, nullptr, Proxy_1405A8010),
        RecvProp("m_hInitBaseAnimating", 0, 0x1380, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
        RecvProp("m_bShatter", 0, 0x1384, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_nShatterFlags", 0, 0x1388, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vShatterPosition", 2, 0x138c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vShatterForce", 2, 0x1398, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F15E00, props + 1, 6, "DT_StatueProp");
    return 1;
}

// @decomp va=0x140690e30 symbol=ClientClassInit_140690E30 status=cleaned name=ClientClassInit<DT_DynamicProp> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140690E30()
{
    g_ClassSize_141F33E0C = 0x1340;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_DynamicProp", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_141F278B0, nullptr, Proxy_1405A8010),
        RecvProp("m_bUseHitboxesForRenderBox", 0, 0x1301, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_bAnimateInStaticShadow", 0, 0x1302, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_wantsScopeHighlight", 0, 0x1303, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_lifeState", 0, 0x730, 0x0, 1, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_1405A7E00, nullptr),
        RecvProp("m_iTeamNum", 0, 0x3f0, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F33950, props + 1, 6, "DT_DynamicProp");
    return 1;
}

// @decomp va=0x14063fdf0 symbol=ClientClassInit_14063FDF0 status=cleaned name=ClientClassInit<DT_NPC_SentryTurret> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14063FDF0()
{
    g_ClassSize_141F1DAAC = 0x1a80;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_NPC_SentryTurret", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422B77C0, nullptr, Proxy_1405A8010),
        RecvProp("m_turretState", 0, 0x1a40, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_killCount", 0, 0x1a44, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_titanKillCount", 0, 0x1a48, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_eyeAttach", 0, 0x1a4c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_controlPanel", 0, 0x1a50, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, Proxy_140744890, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F1D5F0, props + 1, 6, "DT_NPC_SentryTurret");
    return 1;
}


// @decomp va=0x1406def30 symbol=ClientClassInit_1406DEF30 status=cleaned name=ClientClassInit<DT_VehicleNonDriverExclusive> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406DEF30()
{
    g_ClassSize_1422CD5EC = 0x13c0;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_localOrigin", 3, 0x54, 0x0, 12, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_localOrigin.z", 1, 0x5c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellX", 0, 0x48, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellY", 0, 0x4c, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_cellZ", 0, 0x50, 0x0, 4, 0, 16, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422CD130, props + 1, 5, "DT_VehicleNonDriverExclusive");
    return 1;
}

// @decomp va=0x1406d07d0 symbol=ClientClassInit_1406D07D0 status=cleaned name=ClientClassInit<DT_TEBeamEntPoint> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406D07D0()
{
    g_ClassSize_1422C382C = 0x88;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("DT_TEBeamEntPoint", 10, 0x0, 0x0, 0, 0, 0, 0, 1, 4294967295, 0, &g_RecvTable_1422CF170, nullptr, Proxy_1405A8010),
        RecvProp("m_nStartEntity", 0, 0x68, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_nEndEntity", 0, 0x6c, 0x0, 4, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecStartPoint", 2, 0x70, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
        RecvProp("m_vecEndPoint", 2, 0x7c, 0x0, 12, 0, 0, 0, 1, 4294967295, 0, nullptr, nullptr, nullptr),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422C3370, props + 1, 5, "DT_TEBeamEntPoint");
    return 1;
}
} // namespace ClientRecvTablesBatch
