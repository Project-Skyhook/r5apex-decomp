// @decomp-flags /GA
#include "tier0/platform.h"

extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace RecvTeam_W14CA2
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
} // namespace RecvTeam_W14CA2

using namespace RecvTeam_W14CA2;

// @decomp va=0x1406cd310 symbol=ClientClassInit_1406CD310 status=matched name=ClientClassInit<DT_Team> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_1406CD310()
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
