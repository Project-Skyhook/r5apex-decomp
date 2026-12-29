// @decomp-flags /GA
#include "tier0/platform.h"

extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace W11PropDoor
{

struct RecvTable;
using RecvVarProxyFn = void (*)();

struct RecvProp
{
    s32            m_RecvType;         // +0x00
    s32            m_Offset;           // +0x04
    s32            m_nFlags;           // +0x08
    s32            m_nSize;            // +0x0c
    s32            m_nExtra10;         // +0x10
    s32            m_nBits;            // +0x14
    s32            m_nStringBufSize;   // +0x18
    s32            m_pad1c;            // +0x1c
    RecvTable*     m_pDataTable;       // +0x20
    const char*    m_pVarName;         // +0x28
    u8             m_pad30[0x10];      // +0x30
    RecvProp*      m_pArrayProp;       // +0x40
    RecvVarProxyFn m_ProxyFn;          // +0x48
    RecvVarProxyFn m_DataTableProxyFn; // +0x50
    s32            m_ElementStride;    // +0x58
    s32            m_nElements;        // +0x5c
    const char*    m_pParentArrayName; // +0x60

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
    FORCEINLINE RecvProp(TInt, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct TVecFlt {};
    FORCEINLINE RecvProp(TVecFlt, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct TTime {};
    FORCEINLINE RecvProp(TTime, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_ProxyFn = proxy;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
    }

    struct TBool {};
    FORCEINLINE RecvProp(TBool, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_RecvType = type;
        m_nBits = bits;
    }

    struct TFlags {};
    FORCEINLINE RecvProp(TFlags, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_pVarName = name;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct TSkinMod {};
    FORCEINLINE RecvProp(TSkinMod, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_ProxyFn = proxy;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
    }

    struct TDataTable {};
    FORCEINLINE RecvProp(TDataTable, const char* name, s32 type, s32 offset, s32 flags, s32 bits, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_pDataTable = table;
        m_DataTableProxyFn = dtProxy;
    }
};

extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E10();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140744890();
extern "C" RecvTable g_RecvTable_141F22920;
extern "C" RecvTable g_RecvTable_14231A670;
extern "C" s32 g_ClassSize_14231AB2C;

} // namespace W11PropDoor
using namespace W11PropDoor;

// Initializes the DT_CPropDoor RecvTable (class size 0x1400, 21 networked props including HighlightSettings).
// Tag-dispatch RecvProp constructors preserve the exact field initialization order in the binary.
// @decomp va=0x1407f3780 symbol=ClientClassInit_DT_CPropDoor status=cleaned name=ClientClassInit<DT_CPropDoor> subsys=animation
extern "C" DECOMP_NOINLINE s32 ClientClassInit_DT_CPropDoor()
{
    g_ClassSize_14231AB2C = 0x1400;
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::TInt(), "m_cellX", 0, 0x48, 0, 4, 0, 0x10, nullptr),
        RecvProp(RecvProp::TInt(), "m_cellY", 0, 0x4c, 0, 4, 0, 0x10, nullptr),
        RecvProp(RecvProp::TInt(), "m_cellZ", 0, 0x50, 0, 4, 0, 0x10, nullptr),
        RecvProp(RecvProp::TVecFlt(), "m_localOrigin", 2, 0x54, 0, 0xc, 0, 0x10, nullptr),
        RecvProp(RecvProp::TVecFlt(), "m_localAngles", 2, 0x428, 0, 0xc, 0, 0x1, nullptr),
        RecvProp(RecvProp::TVecFlt(), "m_closedAngle", 1, 0x1370, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt(), "m_angle", 1, 0x1374, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt(), "m_startAngle", 1, 0x1378, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TVecFlt(), "m_startAngleVel", 1, 0x137c, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TTime(), "m_startMoveTime", 9, 0x1380, 0, 4, 0, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::TBool(), "m_isLocked", 0, 0x1384, 0, 1, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::TInt(), "m_oppositeDoor", 0, 0x1388, 0, 4, 0, 0, Proxy_140744890),
        RecvProp(RecvProp::TInt(), "m_interactingPlayer", 0, 0x13d8, 0, 4, 0, 0, Proxy_140744890),
        RecvProp(RecvProp::TInt(), "m_interactingPlayerWantsOpen", 0, 0x13dc, 0, 1, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::TInt(), "m_nModelIndex", 0, 0x60, 0, 4, 0, 0x10, nullptr),
        RecvProp(RecvProp::TInt(), "m_fEffects", 0, 0x40, 0, 4, 0, 0x10, nullptr),
        RecvProp(RecvProp::TFlags(), "m_networkedFlags", 0, 0x394, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TInt(), "m_usableType", 0, 0x44, 0, 4, 0, 0x10, nullptr),
        RecvProp(RecvProp::TInt(), "m_nSkin", 0, 0xe48, 0, 4, 0, 0, nullptr),
        RecvProp(RecvProp::TSkinMod(), "m_skinMod", 0, 0xe4c, 0, 2, 0, 0, Proxy_1405A7E10),
        RecvProp(RecvProp::TDataTable(), "HighlightSettings", 0xa, 0, 0, 0, &g_RecvTable_141F22920, Proxy_1405A8010),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_14231A670, &props[1], 0x15, "DT_CPropDoor");
    return 1;
}
