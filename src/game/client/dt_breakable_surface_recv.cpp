// @decomp-flags /GA
// Client Entities: RecvTable initialization for DT_BreakableSurface.

#include "tier0/platform.h"
#include <new>
#include <string.h>

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* Copy_1411BD6D0(void*, const void*, size_t);

namespace RecvBreakableSurface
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
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_Offset = offset;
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

    struct TBoolElem {};
    FORCEINLINE RecvProp(TBoolElem, const char* name, s32 offset, RecvVarProxyFn proxy)
    {
        memset(this, 0, sizeof(*this));
        m_nElements = 1;
        m_ElementStride = -1;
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
        InitZero();
        m_nFlags = 0;
        m_pVarName = name;
        m_nSize = 12;
        m_Offset = offset;
        m_RecvType = 2;
        m_nBits = 0;
        m_ProxyFn = nullptr;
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

    template <s32 N, s32 Stride>
    static FORCEINLINE RecvProp MakeArr(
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
            RecvProp props[N];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        ArrayStorage* storage = new ArrayStorage;
        RecvProp* arr = storage ? storage->props : nullptr;

        char* nameCopy = (char*)MemAlloc(nameLen);
        Copy_1411BD6D0(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;

        for (s64 i = 0; i < N; ++i)
        {
            arr[i] = elemCopy;
            if (arr[i].m_nBits & 0x10)
                arr[i].m_Offset = offset + static_cast<s32>(i) * Stride;
            else
                arr[i].m_Offset = static_cast<s32>(i) * Stride;
            arr[i].m_pVarName = elemNames[i];
            arr[i].m_pParentArrayPropName = nameCopy;
        }

        RecvTable* tbl = (RecvTable*)MemAlloc(0x4e0);
        if (tbl)
            InitRecvTable_1405A7AA0(tbl, arr, N, name);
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
extern "C" const char* g_ElemNames_141315840[];
extern "C" RecvTable g_DT_BaseEntity_141F303B0;
} // namespace RecvBreakableSurface

using namespace RecvBreakableSurface;

extern "C" RecvTable g_DT_BreakableSurface_141F14F60;

static FORCEINLINE void SetClassSize(void**)
{
    g_DT_BreakableSurface_141F14F60.classSize = 3840;
}

// @decomp va=0x140638640 symbol=RecvInit_DT_BreakableSurface status=cleaned name=RecvInit_DT_BreakableSurface subsys=client_entities
extern "C" DECOMP_NOINLINE int RecvInit_DT_BreakableSurface(void* instance)
{
    auto entry = instance;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::TTable(), "DT_BreakableSurface", 0, &g_DT_BaseEntity_141F303B0, Proxy_1405A8010),
        RecvProp(RecvProp::TInt(), "m_nNumWide", 2568),
        RecvProp(RecvProp::TInt(), "m_nNumHigh", 2572),
        RecvProp(RecvProp::TFloat(), "m_flPanelWidth", 2576),
        RecvProp(RecvProp::TFloat(), "m_flPanelHeight", 2580),
        RecvProp(RecvProp::TVector(), "m_vNormal", 2584),
        RecvProp(RecvProp::TVector(), "m_vUp", 2596),
        RecvProp(RecvProp::TVector(), "m_vCorner", 2620),
        RecvProp(RecvProp::TBool(), "m_bIsBroken", 2632, Proxy_1405A7E00),
        RecvProp(RecvProp::TInt(), "m_nSurfaceType", 2636),
        RecvProp::MakeArr<256, 1>("m_RawPanelBitVec", 2696, 17, RecvProp(RecvProp::TBoolElem(), "m_RawPanelBitVec[ 0 ]", 2696, Proxy_1405A7E00), Proxy_1405A8010, g_ElemNames_141315840),
    };
    InitRecvTable_1405A7AA0(&g_DT_BreakableSurface_141F14F60, &props[1], 11, "DT_BreakableSurface");
    return 1;
}
