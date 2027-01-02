// @decomp-flags /GA
// Client Entities: RecvTable initialization for DT_Player_AnimViewEntityData.

#include "tier0/platform.h"
#include <new>
#include <string.h>

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* Copy_1411BD6D0(void*, const void*, size_t);

namespace RecvAnimViewEntityData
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

    struct TIntElem {};
    FORCEINLINE RecvProp(TIntElem, const char* name, s32 offset)
    {
        memset(this, 0, sizeof(*this));
        m_nFlags = 0;
        m_Offset = offset;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_nBits = 0;
        m_ProxyFn = nullptr;
        m_nElements = 1;
        m_ElementStride = -1;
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

    static FORCEINLINE RecvProp MakeArr6(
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
extern "C" void Proxy_140744890();

extern "C" const char* g_ElemNames_141315840[];
} // namespace RecvAnimViewEntityData

using namespace RecvAnimViewEntityData;

extern "C" RecvTable g_DT_AnimViewEntityData_141F22F40;

static FORCEINLINE void SetClassSize(void**)
{
    g_DT_AnimViewEntityData_141F22F40.classSize = 248;
}

// @decomp va=0x14064b8b0 symbol=InitAnimViewData_14064B8B0 status=cleaned name=InitAnimViewData_14064B8B0 subsys=client_entities
extern "C" DECOMP_NOINLINE int InitAnimViewData_14064B8B0(void* instance)
{
    auto entry = instance;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::TInt(), "animViewEntityHandle", 0, Proxy_140744890),
        RecvProp(RecvProp::TFloat(), "animViewEntityAngleLerpInDuration", 4),
        RecvProp(RecvProp::TFloat(), "animViewEntityOriginLerpInDuration", 8),
        RecvProp(RecvProp::TFloat(), "animViewEntityLerpOutDuration", 12),
        RecvProp(RecvProp::TBool(), "animViewEntityStabilizePlayerEyeAngles", 16, Proxy_1405A7E00),
        RecvProp(RecvProp::TInt(), "animViewEntityThirdPersonCameraParity", 20),
        RecvProp::MakeArr6("animViewEntityThirdPersonCameraAttachment", 24, 42, RecvProp(RecvProp::TIntElem(), "animViewEntityThirdPersonCameraAttachment[0]", 24), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::TInt(), "animViewEntityNumThirdPersonCameraAttachments", 48),
        RecvProp(RecvProp::TBool(), "animViewEntityThirdPersonCameraVisibilityChecks", 52, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(), "animViewEntityDrawPlayer", 53, Proxy_1405A7E00),
        RecvProp(RecvProp::TFloat(), "fovTarget", 56),
        RecvProp(RecvProp::TFloat(), "fovSmoothTime", 60),
        RecvProp(RecvProp::TInt(), "animViewEntityParity", 72),
    };
    InitRecvTable_1405A7AA0(&g_DT_AnimViewEntityData_141F22F40, &props[1], 13, "DT_Player_AnimViewEntityData");
    return 1;
}
