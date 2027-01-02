#include "tier0/pointer_bits.h"
// @decomp-flags /GA
// Client RecvTable initialization for DT_BaseAnimating.
#include "tier0/memalloc.h"
#include <string.h>
#include <new>
#include <assert.h>

namespace Recv_DT_BaseAnimating {

extern "C" void* Clear_14119FFD0(void*, int, size_t);

static FORCEINLINE void* MemAlloc(size_t sz) {
    if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    void* memory = g_pMemAlloc_14D40B538->AllocImpl(sz);
#if defined(_DEBUG)
    assert(memory);
#endif
    return memory;
}

struct RecvTable {
    u8 reserved[0x4bc];
    s32 classSize;
    u8 reserved4c0[0x20];
};
static_assert(sizeof(RecvTable) == 0x4e0, "Receive table size");

struct RecvProp;
using RecvVarProxyFn = void (*)();

extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E10();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140744890();

extern "C" RecvTable g_RecvTable_141F13220;
extern "C" RecvTable g_RecvTable_141F21F60;
extern "C" RecvTable g_RecvTable_141F247B0;
extern "C" RecvTable g_RecvTable_141F303B0;
extern "C" RecvTable g_RecvTable_1422B56A0;
extern "C" RecvTable g_RecvTable_14232D000;
extern "C" const char* g_ElemNames_141315840[];

struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable;
    const char* m_pVarName;
    u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    s32 m_ElementStride, m_nElements;
    const char* m_pParentArrayPropName;

    FORCEINLINE void InitZero() {
        memset(this, 0, sizeof(*this));
        m_nElements = 1;
        m_ElementStride = -1;
    }

    FORCEINLINE RecvProp() { InitZero(); }

    // prop[0]: +5c, +58, +08, +0c(Q), +28, +00(Q), +14, +48
    struct TableSentinel {};
    FORCEINLINE RecvProp(TableSentinel, const char* name) {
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

    // prop[1]: +5c, +20, +58, +04(Q), +28, +00, +14, +50
    struct BaseTable {};
    FORCEINLINE RecvProp(BaseTable, s32 type, s32 off, s32 flags, s32 bits, RecvTable* tbl, const char* name, RecvVarProxyFn dtProxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pDataTable = tbl;
        m_ElementStride = -1;
        m_Offset = off;
        m_nFlags = flags;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
    }

    // prop[2,3]: +5c, +28, +58, +08, +0c(Q), +04, +00, +14, +48
    struct FlagsInt {};
    FORCEINLINE RecvProp(FlagsInt, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = 0;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    // prop[4,6,8,10,11,32]: +5c, +28, +58, +04(Q), +0c(Q), +00, +14, +48
    struct PlainInt {};
    FORCEINLINE RecvProp(PlainInt, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_Offset = off;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = 0;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = PointerOps::ThroughCarry(proxy);
    }

    // prop[5,7,12,19]: +5c, +28, +58, +08, +0c, +04, +00, +14, +48
    struct PlainFloat {};
    FORCEINLINE RecvProp(PlainFloat, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_nFlags = flags;
        m_nSize = sz;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = PointerOps::ThroughCarry(proxy);
    }

    // prop[9]: +5c, +28, +58, +48, +04(Q), +0c(Q), +00, +14
    struct ProxyFirstInt {};
    FORCEINLINE RecvProp(ProxyFirstInt, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_ProxyFn = proxy;
        m_Offset = off;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = 0;
        m_RecvType = type;
        m_nBits = bits;
    }

    // prop[14,18,20,21,26]: +5c, +58, +08, +28, +0c, +04, +00, +14, +48
    struct LateFloat {};
    FORCEINLINE RecvProp(LateFloat, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        InitZero();
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = sz;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = PointerOps::ThroughCarry(proxy);
    }

    // prop[15,16,22]: +5c, +58, +08, +0c(Q), +28, +04, +00, +14, +48
    struct LateFlagsInt {};
    FORCEINLINE RecvProp(LateFlagsInt, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        InitZero();
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    // prop[17,27,28,29,30]: +5c, +58, +04(Q), +0c(Q), +28, +00, +14, +48
    struct LatePlainInt {};
    FORCEINLINE RecvProp(LatePlainInt, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        InitZero();
        m_Offset = off;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    // prop[25]: +5c, +58, +04(Q), +0c(Q), +00, +28, +14, +48
    struct LatePlainIntTypeBeforeName {};
    FORCEINLINE RecvProp(LatePlainIntTypeBeforeName, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        InitZero();
        m_Offset = off;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = 0;
        m_RecvType = type;
        m_pVarName = name;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    // prop[23,24]: +5c, +58, +28, +04(Q), +00, +14, +50, +20
    struct LateTable {};
    FORCEINLINE RecvProp(LateTable, s32 type, s32 off, s32 flags, s32 bits, RecvTable* tbl, const char* name, RecvVarProxyFn dtProxy) {
        InitZero();
        m_pVarName = name;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
        m_pDataTable = tbl;
    }

    // prop[31]: +5c, +28, +58, +04(Q), +00, +14, +50, +20
    struct MidTable {};
    FORCEINLINE RecvProp(MidTable, s32 type, s32 off, s32 flags, s32 bits, RecvTable* tbl, const char* name, RecvVarProxyFn dtProxy) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = 1;
        m_pVarName = name;
        m_ElementStride = -1;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
        m_pDataTable = tbl;
    }

    // prop[33]: +5c, +28, +20, +58, +04(Q), +00, +14, +50
    struct NamedTable {};
    FORCEINLINE RecvProp(NamedTable, s32 type, s32 off, s32 flags, s32 bits, RecvTable* tbl, const char* name, RecvVarProxyFn dtProxy) {
        InitZero();
        const char* n = PointerOps::ThroughCarry(name);
        m_pDataTable = tbl;
        m_pVarName = n;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
    }

    struct NumericElement {};
    FORCEINLINE RecvProp(NumericElement, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = sz;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        m_nElements = nelem;
        m_ElementStride = stride;
    }

    template<s32 count>
    static FORCEINLINE RecvProp MakeArr(const char* name, s32 offset, s32 flags, s32 nameLen, s32 stride, const RecvProp& elemProp, RecvVarProxyFn dtProxy, const char* const* elemNames) {
        alignas(16) RecvProp copy = elemProp;
        RecvProp p;
        p.m_nElements = 1;
        p.m_ElementStride = -1;
        p.m_pVarName = name;
        p.m_Offset = offset;
        p.m_RecvType = 10;
        p.m_DataTableProxyFn = dtProxy;
        p.m_nFlags = flags;
        struct ArrayStorage { RecvProp props[count]; static void* operator new(size_t bytes) { return MemAlloc(bytes); } };
        static_assert(count == 24, "Pose parameter count");
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{
            RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp()
        }};
        RecvProp* arr = allocation.storage->props;
        char* nameCopy = static_cast<char*>(MemAlloc(nameLen));
        strncpy(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;
        for (s64 i = 0; i < count; ++i) {
            arr[i] = copy;
            arr[i].m_Offset = (arr[i].m_nBits & 0x10) ? (offset + (s32)i * stride) : (s32)i * stride;
            arr[i].m_pVarName = elemNames[i];
            arr[i].m_pParentArrayPropName = nameCopy;
        }
        RecvTable* tbl = static_cast<RecvTable*>(MemAlloc(sizeof(RecvTable)));
        if (tbl) InitRecvTable_1405A7AA0(tbl, arr, count, name); else tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};

static_assert(sizeof(RecvProp) == 0x68, "Receive property size");
static_assert(offsetof(RecvProp, m_pParentArrayPropName) == 0x60, "Receive array parent field");

} // namespace Recv_DT_BaseAnimating
using namespace Recv_DT_BaseAnimating;

static FORCEINLINE void SetClassSize(void**) { g_RecvTable_1422B56A0.classSize = 0x1300; }

// @decomp va=0x1405e5290 symbol=ClientClassInit_DT_BaseAnimating status=cleaned
extern "C" DECOMP_NOINLINE s32 ClientClassInit_DT_BaseAnimating(void* instance) {
    const char* tableName = "DT_BaseAnimating";
    auto entry = instance;
    SetClassSize(&entry);

    static RecvProp props[] = {
        RecvProp(RecvProp::TableSentinel(), "should_never_see_this"),
        RecvProp(RecvProp::BaseTable(), 10, 0, 0, 0, &g_RecvTable_141F303B0, tableName, Proxy_1405A8010),
        RecvProp(RecvProp::FlagsInt(), 0, 0x1c, 0x80, 4, 0x30, "m_animSequence", nullptr),
        RecvProp(RecvProp::FlagsInt(), 0, 0x18, 0x80, 4, 0x30, "m_animModelIndex", nullptr),
        RecvProp(RecvProp::PlainInt(), 0, 0xf00, 0, 1, 0, "m_bSequenceFinished", Proxy_1405A7E00),
        RecvProp(RecvProp::PlainFloat(), 1, 0xf04, 0, 4, 0, "m_lockedAnimDeltaYaw", nullptr),
        RecvProp(RecvProp::PlainInt(), 0, 0xe90, 0, 4, 0, "m_nForceBone", nullptr),
        RecvProp(RecvProp::PlainFloat(), 2, 0x88, 0x80, 12, 0x30, "m_vecForce", nullptr),
        RecvProp(RecvProp::PlainInt(), 0, 0xe48, 0, 4, 0, "m_nSkin", nullptr),
        RecvProp(RecvProp::ProxyFirstInt(), 0, 0xe4c, 0, 2, 0, "m_skinMod", Proxy_1405A7E10),
        RecvProp(RecvProp::PlainInt(), 0, 0xe50, 0, 4, 0, "m_nBody", nullptr),
        RecvProp(RecvProp::PlainInt(), 0, 0xe54, 0, 4, 0, "m_camoIndex", nullptr),
        RecvProp(RecvProp::PlainFloat(), 1, 0xf0c, 0, 4, 0, "m_flModelScale", nullptr),
        RecvProp::MakeArr<24>("m_flPoseParameter", 0x24, 0x80, sizeof("m_flPoseParameter"), 4, RecvProp(RecvProp::NumericElement(), 1, 0x24, 0x80, 4, 0x30, "m_flPoseParameter[0]", nullptr, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::LateFloat(), 1, 0x10, 0x80, 4, 0x30, "m_animPlaybackRate", nullptr),
        RecvProp(RecvProp::LateFlagsInt(), 0, 0x14, 0x80, 1, 0x30, "m_animFrozen", Proxy_1405A7E00),
        RecvProp(RecvProp::LateFlagsInt(), 0, 0x84, 0x80, 1, 0x30, "m_bClientSideRagdoll", Proxy_1405A7E00),
        RecvProp(RecvProp::LatePlainInt(), 0, 0xb94, 0, 4, 0, "m_nRagdollImpactFXTableId", nullptr),
        RecvProp(RecvProp::LateFloat(), 1, 0xb98, 0, 4, 0, "m_flSkyScaleStartValue", nullptr),
        RecvProp(RecvProp::PlainFloat(), 1, 0xb9c, 0, 4, 0, "m_flSkyScaleEndValue", nullptr),
        RecvProp(RecvProp::LateFloat(), 9, 0xba0, 0, 4, 8, "m_flSkyScaleStartTime", Proxy_1405A7B90),
        RecvProp(RecvProp::LateFloat(), 9, 0xba4, 0, 4, 8, "m_flSkyScaleEndTime", Proxy_1405A7B90),
        RecvProp(RecvProp::LateFlagsInt(), 0, 0x20, 0x80, 4, 0x30, "m_nNewSequenceParity", nullptr),
        RecvProp(RecvProp::LateTable(), 10, 0, 0, 0, &g_RecvTable_141F13220, "serveranimdata", Proxy_1405A8010),
        RecvProp(RecvProp::LateTable(), 10, 0xbc0, 0, 0, &g_RecvTable_14232D000, "m_SequenceTransitioner", Proxy_1405A8010),
        RecvProp(RecvProp::LatePlainIntTypeBeforeName(), 0, 0x75c, 0, 1, 0, "m_passDamageToParent", Proxy_1405A7E00),
        RecvProp(RecvProp::LateFloat(), 1, 0x94, 0x80, 4, 0x30, "m_flEstIkOffset", nullptr),
        RecvProp(RecvProp::LatePlainInt(), 0, 0xa2c, 0, 1, 0, "m_animActive", Proxy_1405A7E00),
        RecvProp(RecvProp::LatePlainInt(), 0, 0xa2f, 0, 1, 0, "m_animCollisionEnabled", Proxy_1405A7E00),
        RecvProp(RecvProp::LatePlainInt(), 0, 0xa30, 0, 1, 0, "m_animPlantingEnabled", Proxy_1405A7E00),
        RecvProp(RecvProp::LatePlainInt(), 0, 0xa28, 0, 4, 0, "m_animNetworkFlags", nullptr),
        RecvProp(RecvProp::MidTable(), 10, 0xa34, 0, 0, &g_RecvTable_141F21F60, "m_animRelativeData", Proxy_1405A8010),
        RecvProp(RecvProp::PlainInt(), 0, 0xb24, 0, 4, 0, "m_syncingWithEntity", Proxy_140744890),
        RecvProp(RecvProp::NamedTable(), 10, 0xb28, 0, 0, &g_RecvTable_141F247B0, "m_predictedAnimEventData", Proxy_1405A8010),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_1422B56A0, props + 1, 33, tableName);
    return 1;
}
