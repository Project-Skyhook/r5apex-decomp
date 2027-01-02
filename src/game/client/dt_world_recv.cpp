// @decomp-flags /GA
// Client Entities: RecvTable initialization for DT_World.

#include "tier0/platform.h"
#include <new>
#include <string.h>

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* Copy_1411BD6D0(void*, const void*, size_t);

namespace RecvWorld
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
        memset(this, 0, 0x68);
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
    FORCEINLINE RecvProp(TVector, const char* name, s32 offset)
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

    struct TTime {};
    FORCEINLINE RecvProp(TTime, const char* name, s32 offset, RecvVarProxyFn proxy)
    {
        InitZero();
        m_nFlags = 0;
        m_pVarName = name;
        m_nSize = 4;
        m_Offset = offset;
        m_RecvType = 9;
        m_nBits = 8;
        m_ProxyFn = proxy;
    }

    struct TTable {};
    FORCEINLINE RecvProp(TTable, const char* name, s32 offset, RecvTable* table, RecvVarProxyFn proxy)
    {
        InitZero();
        m_nFlags = 0;
        m_Offset = offset;
        m_pVarName = name;
        m_RecvType = 10;
        m_nBits = 0;
        m_DataTableProxyFn = proxy;
        m_pDataTable = table;
    }

    struct TUInt64Elem {};
    FORCEINLINE RecvProp(TUInt64Elem, const char* name, s32 offset)
    {
        memset(this, 0, sizeof(*this));
        m_nElements = 1;
        m_ElementStride = -1;
        m_nFlags = 0;
        m_nSize = 8;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 7;
        m_Offset = offset;
        m_nBits = 0;
        m_ProxyFn = nullptr;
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

extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_1406E5850();
extern "C" void Proxy_1406E5870();
extern "C" const char* g_ElemNames_141315840[];
extern "C" RecvTable g_DT_BaseEntity_141F303B0;
} // namespace RecvWorld

using namespace RecvWorld;

extern "C" RecvTable g_DT_World_1422D6E00;

static FORCEINLINE void SetClassSize(void**)
{
    g_DT_World_1422D6E00.classSize = 3008;
}

// @decomp va=0x1406e6230 symbol=RecvInit_DT_World status=cleaned name=RecvInit_DT_World subsys=client_entities
extern "C" DECOMP_NOINLINE int RecvInit_DT_World(void* instance)
{
    auto entry = instance;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::TTable(), "DT_World", 0, &g_DT_BaseEntity_141F303B0, Proxy_1405A8010),
        RecvProp(RecvProp::TVector(), "m_WorldMins", 2560),
        RecvProp(RecvProp::TVector(), "m_WorldMaxs", 2572),
        RecvProp(RecvProp::TBool(), "m_bStartDark", 2584, Proxy_1405A7E00),
        RecvProp(RecvProp::TInt(), "m_statusEffectsGenerationNV", 2604),
        RecvProp(RecvProp::TInt(), "m_worldFlags", 2612),
        RecvProp(RecvProp::TInt(), "m_timeshiftArmDeviceSkin", 2616),
        RecvProp(RecvProp::TInt(), "m_spTitanLoadoutUnlocks", 2620),
        RecvProp(RecvProp::TBool(), "m_deathFieldIsActive", 2624, Proxy_1405A7E00),
        RecvProp(RecvProp::TVector(), "m_deathFieldOrigin", 2628),
        RecvProp(RecvProp::TFloat(), "m_deathFieldRadiusStart", 2640),
        RecvProp(RecvProp::TFloat(), "m_deathFieldRadiusEnd", 2644),
        RecvProp(RecvProp::TTime(), "m_deathFieldTimeStart", 2648, Proxy_1405A7B90),
        RecvProp(RecvProp::TTime(), "m_deathFieldTimeEnd", 2652, Proxy_1405A7B90),
        RecvProp(RecvProp::TBool(), "m_teamRelationRulesForPVE", 2656, Proxy_1405A7E00),
        RecvProp::MakeArr<2, 8>("m_civilTeamsMask", 2664, 17, RecvProp(RecvProp::TUInt64Elem(), "m_civilTeamsMask[0]", 2664), Proxy_1406E5850, g_ElemNames_141315840),
        RecvProp::MakeArr<2, 8>("m_rabidTeamsMask", 2688, 17, RecvProp(RecvProp::TUInt64Elem(), "m_rabidTeamsMask[0]", 2688), Proxy_1406E5870, g_ElemNames_141315840),
    };
    InitRecvTable_1405A7AA0(&g_DT_World_1422D6E00, &props[1], 17, "DT_World");
    return 1;
}
