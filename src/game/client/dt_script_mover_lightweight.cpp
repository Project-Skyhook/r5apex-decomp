// @decomp-flags /GA
// Client entity network RecvTable initialization for DT_ScriptMoverLightweight.
#include "tier0/memalloc.h"
#include <string.h>
#include <assert.h>

extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace Recv_DT_ScriptMoverLightweight {
// Registration requires a functioning engine allocator.
static FORCEINLINE void* MemAlloc(size_t sz) {
    if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
#ifdef _DEBUG
    assert(g_pMemAlloc_14D40B538);
#endif
    void* memory = g_pMemAlloc_14D40B538->AllocImpl(sz);
#ifdef _DEBUG
    assert(memory);
#endif
    return memory;
}
struct RecvTable;
struct RecvProp;
using RecvVarProxyFn = void (*)();
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);

struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable; const char* m_pVarName; u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    struct ArrayInfo { s32 step, count; } array;
    const char* m_pParentArrayPropName;
    FORCEINLINE RecvProp()
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.step = -1;
    }

    struct Sentinel {};
    FORCEINLINE RecvProp(Sentinel, const char* name, s32 type, s32 offset, s32 flags, s32 size,
        s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.step = -1;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_pVarName = name;
        m_RecvType = type;
        m_Offset = offset;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct Integer {};
    FORCEINLINE RecvProp(Integer, const char* name, s32 type, s32 offset, s32 flags, s32 size,
        s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        m_pVarName = name;
        array.step = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct Scalar {};
    FORCEINLINE RecvProp(Scalar, const char* name, s32 type, s32 offset, s32 flags, s32 size,
        s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        m_pVarName = name;
        array.step = -1;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct PackedInteger {};
    FORCEINLINE RecvProp(PackedInteger, const char* name, s32 type, s32 offset, s32 flags, s32 size,
        s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.step = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct MotionScalar {};
    FORCEINLINE RecvProp(MotionScalar, const char* name, s32 type, s32 offset, s32 flags, s32 size,
        s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.step = -1;
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct VectorField {};
    FORCEINLINE RecvProp(VectorField, const char* name, s32 type, s32 offset, s32 flags, s32 size,
        s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.step = -1;
        m_nFlags = flags;
        m_nSize = size;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct ParentHandle {};
    FORCEINLINE RecvProp(ParentHandle, const char* name, s32 type, s32 offset, s32 flags, s32 size,
        s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.step = -1;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
        m_pVarName = name;
        m_ProxyFn = proxy;
    }

    struct BreadcrumbElement {};
    FORCEINLINE RecvProp(BreadcrumbElement, const char* name, s32 type, s32 offset, s32 flags, s32 size,
        s32 extra10, s32 bits, RecvVarProxyFn proxy)
    {
        memset(this, 0, sizeof(*this));
        m_nSize = size;
        m_nExtra10 = extra10;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        array.count = 1;
        array.step = -1;
    }

    template <int N, int Stride>
    static FORCEINLINE RecvProp MakeArr(const char* name, s32 offset, s32 nameLen, const RecvProp& elemProp, RecvVarProxyFn dtProxy, const char* const* elemNames) {
        alignas(16) RecvProp tmp = elemProp;
        RecvProp p;
        p.array.count = 1; p.array.step = -1;
        p.m_pVarName = name; p.m_Offset = offset; p.m_RecvType = 10; p.m_DataTableProxyFn = dtProxy; p.m_nFlags = 0;
        struct ArrayStorage {
            RecvProp props[N];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        static_assert(N == 8, "Breadcrumb array size");
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{
            RecvProp(), RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(), RecvProp()
        }};
#ifdef _DEBUG
        assert(allocation.storage);
        assert(name && nameLen == strlen(name) + 1);
        assert(elemNames);
#endif
        RecvProp* arr = allocation.storage->props;
        char* nameCopy = (char*)MemAlloc(nameLen);
        strncpy(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;

        for (s64 i = 0; i < N; ++i) {
            arr[i] = tmp;
            if (arr[i].m_nBits & 0x10)
                arr[i].m_Offset = offset + static_cast<s32>(i) * Stride;
            else
                arr[i].m_Offset = static_cast<s32>(i) * Stride;
            arr[i].m_pVarName = elemNames[i];
            arr[i].m_pParentArrayPropName = nameCopy;
        }
        IMemAlloc* m = g_pMemAlloc_14D40B538;
        if (!m) { m = CreateGlobalMemAlloc_140462930(); g_pMemAlloc_14D40B538 = m; }
#ifdef _DEBUG
        assert(m);
#endif
        RecvTable* tbl = (RecvTable*)m->AllocImpl(0x4e0);
#ifdef _DEBUG
        assert(tbl);
#endif
        if (tbl) InitRecvTable_1405A7AA0(tbl, arr, N, name); else tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};
static_assert(sizeof(RecvProp) == 0x68, "Receive property size");
struct RecvTable { u8 pad[0x4bc]; s32 classSize; u8 reserved[0x20]; };
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_14060A180();
extern "C" void Proxy_140744890();
extern "C" const char* g_ElemNames_141315840[];
extern "C" RecvTable g_RecvTable_142321470;
static_assert(sizeof(RecvTable) == 0x4e0, "Receive table size");
}

using namespace Recv_DT_ScriptMoverLightweight;

struct ScriptMoverLightweight;

static FORCEINLINE void SetClassSize(ScriptMoverLightweight**)
{
    g_RecvTable_142321470.classSize = 0x1580;
}
// @decomp va=0x140893fb0 symbol=ClientClassInit_DT_ScriptMoverLightweight status=cleaned name=ClientClassInit<DT_ScriptMoverLightweight> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_DT_ScriptMoverLightweight(ScriptMoverLightweight* instance)
{
    auto entry = instance;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp(RecvProp::Sentinel(), "should_never_see_this", 0, 0x0, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Integer(), "m_useNonPhysicsMoveInterpolation", 0, 0x1544, 0x0, 1, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::Integer(), "m_moveModeNonPhysics", 0, 0x1444, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Integer(), "m_moveModeIsLocal", 0, 0x1448, 0x0, 1, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::Scalar(), "m_moveToStartPos", 2, 0x144c, 0x0, 12, 0, 0, 0),
        RecvProp(RecvProp::Scalar(), "m_moveToEndPos", 2, 0x1458, 0x0, 12, 0, 0, 0),
        RecvProp(RecvProp::Scalar(), "m_moveToTimeStart", 9, 0x1464, 0x0, 4, 0, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::Scalar(), "m_moveToTimeEnd", 9, 0x1468, 0x0, 4, 0, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::Scalar(), "m_moveToTimeEaseIn", 1, 0x146c, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Scalar(), "m_moveToTimeEaseOut", 1, 0x1470, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Scalar(), "m_moveVelocity", 2, 0x1474, 0x0, 12, 0, 0, 0),
        RecvProp(RecvProp::Scalar(), "m_moveGravity", 2, 0x1480, 0x0, 12, 0, 0, 0),
        RecvProp(RecvProp::Scalar(), "m_trainStartTime", 9, 0x148c, 0x0, 4, 0, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::Scalar(), "m_trainStopTime", 9, 0x1490, 0x0, 4, 0, 9, Proxy_1405A7B90),
        RecvProp(RecvProp::Scalar(), "m_trainStartDistance", 1, 0x1494, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Integer(), "m_trainCurrentNode", 0, 0x1498, 0x0, 4, 0, 0, Proxy_140744890),
        RecvProp(RecvProp::Integer(), "m_trainStopNode", 0, 0x149c, 0x0, 4, 0, 0, Proxy_140744890),
        RecvProp(RecvProp::Scalar(), "m_trainInitialSpeed", 1, 0x14a0, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Scalar(), "m_trainGoalSpeed", 1, 0x14a4, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Scalar(), "m_trainAcceleration", 1, 0x14a8, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Integer(), "m_trainLastNode", 0, 0x14ac, 0x0, 4, 0, 0, Proxy_140744890),
        RecvProp(RecvProp::Scalar(), "m_trainLastDistance", 1, 0x14b0, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Scalar(), "m_trainLastSpeed", 1, 0x14b4, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Integer(), "m_trainFollowMover", 0, 0x14b8, 0x0, 4, 0, 0, Proxy_140744890),
        RecvProp(RecvProp::Scalar(), "m_trainFollowDistance", 1, 0x14bc, 0x0, 4, 0, 0, 0),
        RecvProp::MakeArr<8, 4>("m_trainBreadcrumb", 0x14c0, sizeof("m_trainBreadcrumb"),
            RecvProp(RecvProp::BreadcrumbElement(), "m_trainBreadcrumb[0]", 0, 0x14c0, 0x0, 4, 0, 0, Proxy_140744890),
            Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::PackedInteger(), "m_trainBreadcrumbBegin", 0, 0x14e0, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::PackedInteger(), "m_trainBreadcrumbCount", 0, 0x14e4, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::MotionScalar(), "m_trainAutoRollStrength", 1, 0x14e8, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::MotionScalar(), "m_trainAutoRollLookAheadDistance", 1, 0x14ec, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::MotionScalar(), "m_trainAutoRollMax", 1, 0x14f0, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Integer(), "m_moverNetworkCellX", 0, 0x48, 0x0, 4, 0, 16, 0),
        RecvProp(RecvProp::PackedInteger(), "m_moverNetworkCellY", 0, 0x4c, 0x0, 4, 0, 16, 0),
        RecvProp(RecvProp::PackedInteger(), "m_moverNetworkCellZ", 0, 0x50, 0x0, 4, 0, 16, 0),
        RecvProp(RecvProp::VectorField(), "m_moverNetworkLocalOrigin", 2, 0x54, 0x0, 12, 0, 16, 0),
        RecvProp(RecvProp::VectorField(), "m_moverNetworkLinearVelocity", 2, 0x41c, 0x0, 12, 0, 0, 0),
        RecvProp(RecvProp::PackedInteger(), "m_rotateModeNonPhysics", 0, 0x14f4, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::Integer(), "m_scriptNameIndex", 0, 0x628, 0x0, 4, 0, 0, Proxy_14060A180),
        RecvProp(RecvProp::PackedInteger(), "m_rotateModeIsLocal", 0, 0x14f8, 0x0, 1, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::VectorField(), "m_RotateToAnglesStart", 2, 0x14fc, 0x0, 12, 0, 0, 0),
        RecvProp(RecvProp::VectorField(), "m_RotateToAnglesEnd", 2, 0x1508, 0x0, 12, 0, 0, 0),
        RecvProp(RecvProp::MotionScalar(), "m_rotateToTimeStart", 9, 0x1514, 0x0, 4, 0, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::MotionScalar(), "m_rotateToTimeEnd", 9, 0x1518, 0x0, 4, 0, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::Scalar(), "m_rotateToTimeEaseIn", 1, 0x151c, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::MotionScalar(), "m_rotateToTimeEaseOut", 1, 0x1520, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::VectorField(), "m_rotateAxis", 2, 0x1524, 0x0, 12, 0, 0, 0),
        RecvProp(RecvProp::MotionScalar(), "m_rotateSpeed", 1, 0x1530, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::VectorField(), "m_moverNetworkLocalAngles", 2, 0x428, 0x0, 12, 0, 1, 0),
        RecvProp(RecvProp::VectorField(), "m_moverNetworkAngularVelocity", 2, 0x128, 0x0, 12, 0, 0, 0),
        RecvProp(RecvProp::ParentHandle(), "moveparent", 0, 0x1c, 0x0, 4, 0, 16, Proxy_140744890),
        RecvProp(RecvProp::PackedInteger(), "m_parentAttachmentType", 0, 0x20, 0x0, 4, 0, 16, 0),
        RecvProp(RecvProp::PackedInteger(), "m_parentAttachmentIndex", 0, 0x7f0, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::PackedInteger(), "m_parentAttachmentHitbox", 0, 0x7f4, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::PackedInteger(), "m_parentAttachmentModel", 0, 0x7f8, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::PackedInteger(), "m_nModelIndex", 0, 0x60, 0x0, 4, 0, 16, 0),
        RecvProp(RecvProp::Scalar(), "m_fadeDist", 1, 0x804, 0x0, 4, 0, 0, 0),
        RecvProp(RecvProp::PackedInteger(), "m_fEffects", 0, 0x40, 0x0, 4, 0, 16, 0),
        RecvProp(RecvProp::Integer(), "m_networkedFlags", 0, 0x394, 0x0, 4, 0, 0, 0),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142321470, props + 1, 57, "DT_ScriptMoverLightweight");
    return 1;
}
