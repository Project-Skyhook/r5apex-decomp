// @decomp-flags /GA
// Client RecvTable initialization for DT_MinimapBaseEntityData.

#include "tier0/platform.h"
#include <new>
#include <string.h>

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* Copy_1411BD6D0(void*, const void*, size_t);

namespace RecvMinimapBaseEntityData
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

// Only the first four names from the client element table are used here.
static const char* const g_ElemNames_141315840[] = {"0000", "0001", "0002", "0003"};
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

    FORCEINLINE RecvProp(const char* name, s32 offset = 0)
    {
        InitZero();
        m_nFlags = 0;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_Offset = offset;
        m_nBits = 0;
        m_ProxyFn = nullptr;
    }

    struct TFlagFloat {};
    FORCEINLINE RecvProp(TFlagFloat, const char* name, s32 offset, s32 flags, s32 bits)
    {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_nFlags = flags;
        m_nSize = 4;
        m_Offset = offset;
        m_RecvType = 1;
        m_nBits = bits;
        m_ProxyFn = nullptr;
    }

    struct TInt64Elem {};
    FORCEINLINE RecvProp(TInt64Elem, const char* name, s32 offset, s32 flags, s32 bits)
    {
        memset(this, 0, sizeof(*this));
        m_nFlags = flags;
        m_nSize = 8;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = 7;
        m_nBits = bits;
        m_ProxyFn = nullptr;
        m_nElements = 1;
        m_ElementStride = -1;
    }

    static FORCEINLINE RecvProp MakeVisibilityArray(
        const char* name,
        s32 offset,
        s32 nameLen,
        const RecvProp& elemProp,
        RecvVarProxyFn dtProxy,
        s32 flags)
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
            RecvProp props[4];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{
            RecvProp(), RecvProp(), RecvProp(), RecvProp(),
        }};
        RecvProp* arr = allocation.storage->props;

        auto* nameCopy = static_cast<char*>(MemAlloc(nameLen));
        Copy_1411BD6D0(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;

        for (s64 i = 0; i < 4; ++i)
        {
            arr[i] = elemCopy;
            if (arr[i].m_nBits & 0x10)
                arr[i].m_Offset = static_cast<s32>(offset + i * 8);
            else
                arr[i].m_Offset = static_cast<s32>(i * 8);
            arr[i].m_pVarName = g_ElemNames_141315840[i];
            arr[i].m_pParentArrayPropName = nameCopy;
        }

        auto* tbl = static_cast<RecvTable*>(MemAlloc(0x4e0));
        if (tbl)
            InitRecvTable_1405A7AA0(tbl, arr, 4, name);
        else
            tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};
static_assert(sizeof(RecvProp) == 0x68, "RecvProp layout");

struct RecvTable { u8 pad[0x4bc]; int classSize; u8 tail[0x20]; };

extern "C" void Proxy_1405A8010();

} // namespace RecvMinimapBaseEntityData

using namespace RecvMinimapBaseEntityData;

extern "C" RecvTable g_MinimapBaseEntityData_14231F350;

static FORCEINLINE void SetClassSize(void**)
{
    g_MinimapBaseEntityData_14231F350.classSize = 80;
}

// @decomp va=0x1407dad00 size=2078 symbol=RecvInit_DT_MinimapBaseEntityData status=cleaned name=RecvInit_DT_MinimapBaseEntityData subsys=client_entities
extern "C" DECOMP_NOINLINE int RecvInit_DT_MinimapBaseEntityData(void* instance)
{
    auto entry = instance;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp::MakeVisibilityArray(
            "visibilityDefaultFlag", 0, sizeof("visibilityDefaultFlag"),
            RecvProp(RecvProp::TInt64Elem(), "visibilityDefaultFlag[0]", 0, 0, 0),
            Proxy_1405A8010, 0),
        RecvProp::MakeVisibilityArray(
            "visibilityShowFlag", 32, sizeof("visibilityShowFlag"),
            RecvProp(RecvProp::TInt64Elem(), "visibilityShowFlag[0]", 32, 0, 0),
            Proxy_1405A8010, 0),
        RecvProp("flags", 64),
        RecvProp("zOrder", 68),
        RecvProp("customState", 72),
        RecvProp(RecvProp::TFlagFloat(), "objectScale", 76, 0, 0),
    };
    InitRecvTable_1405A7AA0(&g_MinimapBaseEntityData_14231F350, &props[1], 6, "DT_MinimapBaseEntityData");
    return 1;
}
