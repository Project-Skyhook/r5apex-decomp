// @decomp-flags /GA
// Client RecvTable initialization for DT_PostProcessController.

#include "tier0/platform.h"
#include <new>
#include <string.h>

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* Copy_1411BD6D0(void*, const void*, size_t);

namespace RecvPostProcessController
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

    struct TTable {};
    FORCEINLINE RecvProp(TTable, const char* name, s32 offset, RecvTable* table, RecvVarProxyFn dtProxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pDataTable = table;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = 0;
        m_pVarName = name;
        m_RecvType = 10;
        m_nBits = 0;
        m_DataTableProxyFn = dtProxy;
    }

    struct TBool {};
    FORCEINLINE RecvProp(TBool, const char* name, s32 offset, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_Offset = offset;
        m_nFlags = 0;
        m_nSize = 1;
        m_nExtra10 = 0;
        m_RecvType = 0;
        m_nBits = 0;
        m_ProxyFn = proxy;
    }

    struct TFloatElem {};
    FORCEINLINE RecvProp(TFloatElem, const char* name, s32 offset)
    {
        memset(this, 0, sizeof(*this));
        m_nFlags = 0;
        m_nSize = 4;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = 1;
        m_nBits = 0;
        m_ProxyFn = nullptr;
        m_nElements = 1;
        m_ElementStride = -1;
    }

    static FORCEINLINE RecvProp MakeArr6(
        const char* name,
        s32 offset,
        s32 nameLen,
        const RecvProp& elemProp,
        RecvVarProxyFn dtProxy,
        const char* const* elemNames)
    {
        alignas(16) RecvProp elemCopy = elemProp;
        RecvProp p;
        p.m_nElements = 1;
        p.m_ElementStride = -1;
        p.m_pVarName = name;
        p.m_Offset = offset;
        p.m_RecvType = 10;
        p.m_DataTableProxyFn = dtProxy;
        p.m_nFlags = 0;

        struct ArrayStorage
        {
            RecvProp props[6];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{
            RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(),
        }};
        RecvProp* arr = allocation.storage->props;

        char* nameCopy = (char*)MemAlloc(nameLen);
        Copy_1411BD6D0(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;

        for (s64 i = 0; i < 6; ++i)
        {
            arr[i] = elemCopy;
            if (arr[i].m_nBits & 0x10)
                arr[i].m_Offset = offset + static_cast<s32>(i) * 4;
            else
                arr[i].m_Offset = static_cast<s32>(i) * 4;
            arr[i].m_pVarName = elemNames[i];
            arr[i].m_pParentArrayPropName = nameCopy;
        }

        RecvTable* tbl = (RecvTable*)MemAlloc(0x4e0);
        if (tbl)
            InitRecvTable_1405A7AA0(tbl, arr, 6, name);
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
extern "C" RecvTable g_Base_141F303B0;
} // namespace RecvPostProcessController

using namespace RecvPostProcessController;

extern "C" RecvTable g_PostProcess_141F18020;

static FORCEINLINE void SetClassSize(void**)
{
    g_PostProcess_141F18020.classSize = 2624;
}

// @decomp va=0x1406906b0 symbol=InitPostProcess_1406906B0 status=cleaned name=InitPostProcess_1406906B0 subsys=client_entities
extern "C" DECOMP_NOINLINE int InitPostProcess_1406906B0(void* instance)
{
    auto entry = instance;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::TTable(), "DT_PostProcessController", 0, &g_Base_141F303B0, Proxy_1405A8010),
        RecvProp::MakeArr6("m_flPostProcessParameters", 2560, 26, RecvProp(RecvProp::TFloatElem(), "m_flPostProcessParameters[0]", 2560), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::TBool(), "m_bMaster", 2584, Proxy_1405A7E00),
    };
    InitRecvTable_1405A7AA0(&g_PostProcess_141F18020, &props[1], 3, "DT_PostProcessController");
    return 1;
}
