// @decomp-flags /GA
#include "tier0/platform.h"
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
} using namespace ClientEntityRecvTables;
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
