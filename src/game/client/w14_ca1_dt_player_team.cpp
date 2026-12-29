// @decomp-flags /GA
#include "tier0/platform.h"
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
extern "C" RecvTable g_RecvTable_16A28F198;
extern "C" s32 g_ClassSize_141F228FC;
} using namespace RecvPlayerTeamShared;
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
    InitRecvTable_1405A7AA0(&g_RecvTable_16A28F198, props + 1, 5, "DT_PlayerTeamShared");
    return 1;
}
