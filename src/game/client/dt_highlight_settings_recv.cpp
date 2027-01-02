#include "tier0/index_bits.h"
// @decomp-flags /GA
// Client RecvTable initialization for DT_HighlightSettings.
#include "tier0/memalloc.h"
#include <string.h>

#include <new>
#include <assert.h>

namespace Recv_DT_HighlightSettings {
extern "C" void* Clear_14119FFD0(void*,int,size_t);
static FORCEINLINE void* MemAlloc(size_t sz) {
    if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    // Array construction requires the normal startup allocator contract (non-null or fatal error).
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
extern "C" void Proxy_1405A8010();
extern "C" RecvTable g_RecvTable_141F22920;
extern "C" const char* g_ElemNames_141315840[];

struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable;
    const char* m_pVarName;
    u8 m_pad30[0x10];
    RecvProp* m_pArrayProp;
    RecvVarProxyFn m_ProxyFn, m_DataTableProxyFn;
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
        Clear_14119FFD0(this, 0, sizeof(*this));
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
    struct ContextID {};
    FORCEINLINE RecvProp(ContextID, const char* name, s32 offset) {
        InitZero();
        m_Offset = offset;
        m_nFlags = 0;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_nBits = 0;
        m_ProxyFn = nullptr;
    }
    struct TeamMask {};
    FORCEINLINE RecvProp(TeamMask, const char* name, s32 offset) {
        InitZero();
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = 0;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_RecvType = 0;
        m_nBits = 0;
        m_ProxyFn = nullptr;
    }
    struct IntegerElement {};
    FORCEINLINE RecvProp(IntegerElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, sizeof(*this));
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
        Clear_14119FFD0(this, 0, sizeof(*this));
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
        static_assert(count > 0, "Receive arrays must have elements");
        alignas(16) RecvProp copy = elemProp;
        RecvProp p;
        p.m_nElements = 1;
        p.m_ElementStride = -1;
        p.m_pVarName = name;
        p.m_Offset = offset;
        p.m_RecvType = 10;
        p.m_DataTableProxyFn = dtProxy;
        p.m_nFlags = flags;
        struct ArrayStorage {
            RecvProp props[count];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        ArrayStorage* storage = new ArrayStorage;
        RecvProp* arr = storage->props;
        char* nameCopy = static_cast<char*>(MemAlloc(nameLen));
        strncpy(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;
        for (s64 i = 0; i < count; ++i) {
            arr[i] = copy;
            const s32 displacement = IndexOps::ThroughCarry(static_cast<s32>(i) * stride);
            arr[i].m_Offset = (arr[i].m_nBits & 0x10) ? (offset + displacement) : displacement;
            arr[i].m_pVarName = elemNames[i];
            arr[i].m_pParentArrayPropName = nameCopy;
        }
        RecvTable* tbl = static_cast<RecvTable*>(MemAlloc(sizeof(RecvTable)));
        if (tbl) {
            new (tbl) RecvTable;
            InitRecvTable_1405A7AA0(tbl, arr, count, name);
        }
        else
            tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};

static_assert(sizeof(RecvProp) == 0x68, "Receive property size");
static_assert(offsetof(RecvProp, m_pParentArrayPropName) == 0x60, "Receive array parent field");

} // namespace Recv_DT_HighlightSettings
using namespace Recv_DT_HighlightSettings;

static FORCEINLINE void SetClassSize(void**) { g_RecvTable_141F22920.classSize = 0xa00; }

// @decomp va=0x140611e10 symbol=ClientClassInit_DT_HighlightSettings status=cleaned name=ClientClassInit<DT_HighlightSettings> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_DT_HighlightSettings(void* instance) {
    const char* tableName = "DT_HighlightSettings";
    auto entry = instance;
    SetClassSize(&entry);

    static RecvProp props[] = {
        RecvProp(RecvProp::TableSentinel(), 0, 0, 0, 4, 0, 0, "should_never_see_this", 0, -1, 1),
        RecvProp::MakeArr<16>("m_highlightParams", 0x1b8, 0, sizeof("m_highlightParams"), 12, RecvProp(RecvProp::NumericElement(), 2, 0x1b8, 0, 12, 0, "m_highlightParams[0]", nullptr, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<8>("m_highlightFunctionBits", 0x278, 0, sizeof("m_highlightFunctionBits"), 4, RecvProp(RecvProp::IntegerElement(), 0, 0x278, 0, 4, 0, 0, "m_highlightFunctionBits[0]", nullptr, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<2>("m_highlightServerFadeBases", 0x2b8, 0, sizeof("m_highlightServerFadeBases"), 4, RecvProp(RecvProp::NumericElement(), 1, 0x2b8, 0, 4, 0, "m_highlightServerFadeBases[0]", nullptr, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<2>("m_highlightServerFadeStartTimes", 0x2c0, 0, sizeof("m_highlightServerFadeStartTimes"), 4, RecvProp(RecvProp::NumericElement(), 9, 0x2c0, 0, 4, 8, "m_highlightServerFadeStartTimes[0]", Proxy_1405A7B90, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<2>("m_highlightServerFadeEndTimes", 0x2c8, 0, sizeof("m_highlightServerFadeEndTimes"), 4, RecvProp(RecvProp::NumericElement(), 9, 0x2c8, 0, 4, 8, "m_highlightServerFadeEndTimes[0]", Proxy_1405A7B90, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::ContextID(), "m_highlightServerContextID", 0x308),
        RecvProp(RecvProp::TeamMask(), "m_highlightTeamBits", 0x314),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F22920, props + 1, 7, tableName);
    return 1;
}
