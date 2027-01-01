#include <intrin.h>
// @decomp-flags /GA
// Client RecvTable initialization for DT_BaseAnimatingOverlay.
#include "tier0/memalloc.h"
#include <string.h>

#include <new>
#include <assert.h>

namespace Recv_DT_BaseAnimatingOverlay {
extern "C" void* Clear_14119FFD0(void*,int,size_t);
static FORCEINLINE void* MemAlloc(size_t sz) {
    if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    // Normal startup excludes recursive or concurrent fatal allocation handling.
    void* memory = g_pMemAlloc_14D40B538->AllocImpl(sz);
#if defined(_DEBUG)
    assert(memory);
#endif
    return memory;
}
struct RecvTable
{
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
extern "C" void Proxy_1405A8010();
extern "C" RecvTable g_RecvTable_141F13BE0;
extern "C" RecvTable g_RecvTable_141F21820;
extern "C" RecvTable g_RecvTable_1422B56A0;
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
    struct TableSentinel {};
    FORCEINLINE RecvProp(TableSentinel, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this,0,0x68);
        m_nElements = nelem;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_pVarName = name;
        m_RecvType = type;
        m_Offset = off;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct BaseTable {};
    FORCEINLINE RecvProp(BaseTable, s32 type, s32 off, s32 flags, s32 bits, RecvTable* tbl, const char* name, RecvVarProxyFn dtProxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this,0,0x68);
        m_nElements = nelem;
        m_pDataTable = tbl;
        m_ElementStride = stride;
        m_Offset = off;
        m_nFlags = flags;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
    }
    struct NamedTable {};
    FORCEINLINE RecvProp(NamedTable, s32 type, s32 off, s32 flags, s32 bits, RecvTable* tbl, const char* name, RecvVarProxyFn dtProxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this,0,0x68);
        m_nElements = nelem;
        m_pVarName = name;
        m_ElementStride = stride;
        m_pDataTable = tbl;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
    }
    struct IntegerElement {};
    FORCEINLINE RecvProp(IntegerElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this,0,0x68);
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_pVarName = name;
        m_nFlags = flags;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        m_nElements = nelem;
        m_ElementStride = stride;
    }
    struct NumericElement {};
    FORCEINLINE RecvProp(NumericElement, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this,0,0x68);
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
        static_assert(count == 9, "Overlay count");
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{ RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp() }};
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

} // namespace Recv_DT_BaseAnimatingOverlay
using namespace Recv_DT_BaseAnimatingOverlay;

static FORCEINLINE void SetClassSize(void**) { g_RecvTable_141F13BE0.classSize = 0x1680; }

// @decomp va=0x1405fd580 symbol=ClientClassInit_DT_BaseAnimatingOverlay status=cleaned name=ClientClassInit<DT_BaseAnimatingOverlay> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_DT_BaseAnimatingOverlay(void* instance) {
    const char* tableName = "DT_BaseAnimatingOverlay";
    auto entry = instance;
    SetClassSize(&entry);

    static RecvProp props[] = {
        RecvProp(RecvProp::TableSentinel(), 0, 0, 0, 4, 0, 0, "should_never_see_this", 0, -1, 1),
        RecvProp(RecvProp::BaseTable(), 10, 0, 0, 0, &g_RecvTable_1422B56A0, tableName, Proxy_1405A8010, -1, 1),
        RecvProp(RecvProp::NamedTable(), 10, 0, 0, 0, &g_RecvTable_141F21820, "overlay_vars", Proxy_1405A8010, -1, 1),
        RecvProp::MakeArr<9>("m_animOverlayIsActive", 8, 0x88, sizeof("m_animOverlayIsActive"), 1, RecvProp(RecvProp::IntegerElement(), 0, 8, 0x88, 1, 0, 0x30, "m_animOverlayIsActive[0]", Proxy_1405A7E00, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<9>("m_animOverlayModelIndex", 0x80, 0x88, sizeof("m_animOverlayModelIndex"), 4, RecvProp(RecvProp::IntegerElement(), 0, 0x80, 0x88, 4, 0, 0x30, "m_animOverlayModelIndex[0]", 0, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<9>("m_animOverlaySequence", 0xa4, 0x88, sizeof("m_animOverlaySequence"), 4, RecvProp(RecvProp::IntegerElement(), 0, 0xa4, 0x88, 4, 0, 0x30, "m_animOverlaySequence[0]", 0, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<9>("m_animOverlayStartTime", 0x14, 0x88, sizeof("m_animOverlayStartTime"), 4, RecvProp(RecvProp::NumericElement(), 9, 0x14, 0x88, 4, 0x38, "m_animOverlayStartTime[0]", Proxy_1405A7B90, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<9>("m_animOverlayStartCycle", 0x38, 0x88, sizeof("m_animOverlayStartCycle"), 4, RecvProp(RecvProp::NumericElement(), 1, 0x38, 0x88, 4, 0x30, "m_animOverlayStartCycle[0]", 0, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<9>("m_animOverlayPlaybackRate", 0x5c, 0x88, sizeof("m_animOverlayPlaybackRate"), 4, RecvProp(RecvProp::NumericElement(), 1, 0x5c, 0x88, 4, 0x30, "m_animOverlayPlaybackRate[0]", 0, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<9>("m_animOverlayWeight", 0xc8, 0x88, sizeof("m_animOverlayWeight"), 4, RecvProp(RecvProp::NumericElement(), 1, 0xc8, 0x88, 4, 0x30, "m_animOverlayWeight[0]", 0, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<9>("m_animOverlayOrder", 0xec, 0x88, sizeof("m_animOverlayOrder"), 4, RecvProp(RecvProp::IntegerElement(), 0, 0xec, 0x88, 4, 0, 0x30, "m_animOverlayOrder[0]", 0, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<9>("m_animOverlayAnimTime", 0x110, 0x88, sizeof("m_animOverlayAnimTime"), 4, RecvProp(RecvProp::NumericElement(), 9, 0x110, 0x88, 4, 0x38, "m_animOverlayAnimTime[0]", Proxy_1405A7B90, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<9>("m_animOverlayFadeInDuration", 0x134, 0x88, sizeof("m_animOverlayFadeInDuration"), 4, RecvProp(RecvProp::NumericElement(), 1, 0x134, 0x88, 4, 0x30, "m_animOverlayFadeInDuration[0]", 0, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<9>("m_animOverlayFadeOutDuration", 0x158, 0x88, sizeof("m_animOverlayFadeOutDuration"), 4, RecvProp(RecvProp::NumericElement(), 1, 0x158, 0x88, 4, 0x30, "m_animOverlayFadeOutDuration[0]", 0, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F13BE0, props + 1, 13, tableName);
    return 1;
}
