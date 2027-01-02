// @decomp-flags /GA
// Weapons & Combat: RecvTable initialization for DT_Zipline.

#include "tier0/platform.h"
#include <new>
#include <string.h>

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* Copy_1411BD6D0(void*, const void*, size_t);

namespace RecvZipline
{
struct IMemAlloc
{
    virtual void* v0();
    virtual void* Alloc(size_t nSize);
};
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE void* MemAlloc(size_t sz)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538->Alloc(sz);
}

struct RecvTable;
struct RecvProp;
using RecvVarProxyFn = void (*)();
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);

struct RecvProp
{
    s32 m_RecvType;
    s32 m_Offset;
    s32 m_nFlags;
    s32 m_nSize;
    s32 m_nExtra10;
    s32 m_nBits;
    s32 m_nStringBufSize;
    s32 m_pad1c;
    RecvTable* m_pDataTable;
    const char* m_pVarName;
    u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp;
    RecvVarProxyFn m_ProxyFn;
    RecvVarProxyFn m_DataTableProxyFn;
    s32 m_ElementStride;
    s32 m_nElements;
    const char* m_pParentArrayPropName;

    FORCEINLINE void InitZero()
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
    }

    FORCEINLINE RecvProp() { InitZero(); }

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
    FORCEINLINE RecvProp(TInt, const char* name, s32 offset, RecvVarProxyFn proxy = nullptr)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_ElementStride = -1;
        m_nFlags = 0;
        m_Offset = offset;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_nBits = 0;
        m_ProxyFn = proxy;
    }

    struct TBool {};
    FORCEINLINE RecvProp(TBool, const char* name, s32 offset, RecvVarProxyFn proxy)
    {
        InitZero();
        m_nFlags = 0;
        m_Offset = offset;
        m_nSize = 1;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_nBits = 0;
        m_ProxyFn = proxy;
    }

    struct TFloat {};
    FORCEINLINE RecvProp(TFloat, const char* name, s32 offset)
    {
        InitZero();
        m_nFlags = 0;
        m_pVarName = name;
        m_nSize = 4;
        m_Offset = offset;
        m_RecvType = 1;
        m_nBits = 0;
        m_ProxyFn = nullptr;
    }

    struct TVector {};
    FORCEINLINE RecvProp(TVector, const char* name, int offset)
    {
        memset(this, 0, sizeof(*this));
        m_nFlags = 0;
        m_pVarName = name;
        m_nSize = 12;
        m_Offset = offset;
        m_RecvType = 2;
        m_nBits = 0;
        m_ProxyFn = nullptr;
        m_nElements = 1;
        m_ElementStride = -1;
    }

    struct TTable {};
    FORCEINLINE RecvProp(TTable, const char* name, int offset, RecvTable* table, RecvVarProxyFn proxy)
    {
        InitZero();
        m_nFlags = 0;
        m_Offset = offset;
        m_pVarName = name;
        m_RecvType = 10;
        m_nBits = 0;
        m_pDataTable = table;
        m_DataTableProxyFn = proxy;
    }

    struct TExternal {};
    FORCEINLINE RecvProp(TExternal, const char* name, int offset, int type, int size)
    {
        InitZero();
        m_nFlags = 0xa0;
        m_nSize = size;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = 0x30;
        m_ProxyFn = nullptr;
    }

    struct TExternalVec {};
    FORCEINLINE RecvProp(TExternalVec, const char* name, int offset, int type, int size)
    {
        memset(this, 0, sizeof(*this));
        m_nFlags = 0xa0;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = 0x30;
        m_pVarName = name;
        m_ProxyFn = nullptr;
        m_nElements = 1;
        m_ElementStride = -1;
    }

    static FORCEINLINE RecvProp MakeArr16(
        const char* name,
        s32 offset,
        s32 nameLen,
        const RecvProp& elemProp,
        RecvVarProxyFn dtProxy,
        const char* const* elemNames,
        int flags = 0)
    {
        alignas(16) RecvProp elemCopy = elemProp;
        RecvProp p;
        p.m_nElements = 1;
        p.m_ElementStride = -1;
        p.m_pVarName = name;
        p.m_Offset = offset;
        p.m_RecvType = 10;
        p.m_DataTableProxyFn = dtProxy;
        p.m_nFlags = flags;

        struct ArrayStorage
        {
            RecvProp props[16];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{
            RecvProp(), RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(), RecvProp(),
        }};
        RecvProp* arr = allocation.storage->props;

        char* nameCopy = (char*)MemAlloc(nameLen);
        Copy_1411BD6D0(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;

        for (s64 i = 0; i < 16; ++i)
        {
            arr[i] = elemCopy;
            if (arr[i].m_nBits & 0x10)
                arr[i].m_Offset = offset + static_cast<s32>(i) * 12;
            else
                arr[i].m_Offset = static_cast<s32>(i) * 12;
            arr[i].m_pVarName = elemNames[i];
            arr[i].m_pParentArrayPropName = nameCopy;
        }

        RecvTable* tbl = (RecvTable*)MemAlloc(0x4e0);
        if (tbl)
            InitRecvTable_1405A7AA0(tbl, arr, 16, name);
        else
            tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};
static_assert(sizeof(RecvProp) == 0x68, "RecvProp layout");

struct RecvTable { u8 pad[0x4bc]; int classSize; u8 tail[0x20]; };

extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140744890();

extern "C" const char* g_ElemNames_141315840[];
extern "C" RecvTable g_DT_ZiplinePhysics_142340650;
} // namespace RecvZipline

using namespace RecvZipline;

extern "C" RecvTable g_Base_141F303B0;
extern "C" RecvTable g_Zipline_142340DD0;

static FORCEINLINE void SetClassSize(void**)
{
    g_Zipline_142340DD0.classSize = 0x1040;
}

// @decomp va=0x140a0abf0 symbol=RecvInit_DT_Zipline status=cleaned name=RecvInit_DT_Zipline subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int RecvInit_DT_Zipline(void* instance)
{
    auto entry = instance;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::TTable(), "DT_Zipline", 0, &g_Base_141F303B0, Proxy_1405A8010),
        RecvProp(RecvProp::TTable(), "m_ziplinePhysics", 0xa00, &g_DT_ZiplinePhysics_142340650, Proxy_1405A8010),
        RecvProp(RecvProp::TInt(), "m_ziplineMaterialIndex", 0xd48),
        RecvProp(RecvProp::TInt(), "m_prevZipline", 0xd4c, Proxy_140744890),
        RecvProp(RecvProp::TInt(), "m_nextZipline", 0xd50, Proxy_140744890),
        RecvProp(RecvProp::TBool(), "m_detachEndOnUse", 0xd54, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(), "m_dropToBottom", 0xd55, Proxy_1405A7E00),
        RecvProp(RecvProp::TFloat(), "m_ziplineAutoDetachDistance", 0xd58),
        RecvProp(RecvProp::TBool(), "m_ziplineVerticalPushOffInDirectionX", 0xd5c, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(), "m_ziplineVerticalPreserveVelocity", 0xd5d, Proxy_1405A7E00),
        RecvProp(RecvProp::TFloat(), "m_ziplineWidth", 0xd60),
        RecvProp(RecvProp::TBool(), "m_ziplineEnabled", 0xd64, Proxy_1405A7E00),
        RecvProp::MakeArr16("m_ziplineRestPositions", 0xd68, 23, RecvProp(RecvProp::TVector(), "m_ziplineRestPositions[0]", 0xd68), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::TInt(), "m_numZiplineRestPositions", 0xe28),
        RecvProp(RecvProp::TFloat(), "m_ziplineFadeDist", 0xe2c),
        RecvProp(RecvProp::TFloat(), "m_ziplineSpeedScale", 0xe30),
        RecvProp(RecvProp::TExternal(), "m_numZiplinePoints", 8, 0, 4),
        RecvProp::MakeArr16("m_ziplinePositions", 12, 19, RecvProp(RecvProp::TExternalVec(), "m_ziplinePositions[0]", 12, 2, 12), Proxy_1405A8010, g_ElemNames_141315840, 0xa0),
    };
    InitRecvTable_1405A7AA0(&g_Zipline_142340DD0, &props[1], 18, "DT_Zipline");
    return 1;
}
