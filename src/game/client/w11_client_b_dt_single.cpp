// @decomp-flags /GA
#include "tier0/platform.h"

extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace ClientRecvTables {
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
} using namespace ClientRecvTables;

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
