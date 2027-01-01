#include "tier0/pointer_bits.h"
// @decomp-ltcg
// @decomp-flags /GA /d2mtschedlimit16384
// Receive table initialization for DT_LocalPlayerExclusive, DT_BaseViewModel and DT_Player.
#include "tier0/memalloc.h"
#include <string.h>

#include <intrin.h>

#include <new>
#include <assert.h>
extern "C" void* Clear_14119FFD0(void*,int,size_t);

namespace PlayerAndViewModelRecv {

static FORCEINLINE void* MemAlloc(size_t sz) {
    if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
#ifdef _DEBUG
    assert(g_pMemAlloc_14D40B538);
#endif
    void* memory = g_pMemAlloc_14D40B538->AllocImpl(sz);
#if defined(_DEBUG)
    assert(memory);
#endif
    return memory;
}
struct RecvProp;
struct RecvTable
{
    int decoderIndex;
    int pad04;
    RecvProp** props;
    int count;
    byte pad14[1208 - 20];
    int flags;
    int classSize;
    void* decoder;
    const char* name;
    u16 state;
    byte pad4D2[6];
    void* next;
};
static_assert(sizeof(RecvTable) == 1248, "Receive table layout");
static_assert(offsetof(RecvTable, classSize) == 1212, "Receive table class size");



struct RecvProp;
using RecvVarProxyFn = void (*)();
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);
static DECOMP_NOINLINE RecvProp* RecvPropArray3_1405A7BC0(
    RecvProp*, const char*, s64, s64, s64, s64, s64, s64, RecvProp, RecvVarProxyFn);

enum RecvKind : int
{
    Integer = 0,
    Float = 1,
    Time = 9,
    Table = 10,
};

enum class ScalarOrder
{
    NameFirst,
    FlagsFirst,
    OffsetFirst,
    FlagsBeforeName,
};

extern "C" void Proxy_1405A8010();
extern "C" void Proxy_14060A300();
extern "C" RecvTable g_RecvTable_141F21820;
extern "C" RecvTable g_RecvTable_1422E58F0;
extern "C" const char* g_ElemNames_141315840[];

struct RecvProp {
    static void* operator new[](size_t n) {return MemAlloc(n);}
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable;
    const char* m_pVarName;
    u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    u32 m_ElementStride;
    s32 m_nElements;
    const char* m_pParentArrayPropName;

    FORCEINLINE void InitZero() { Clear_14119FFD0(this, 0, sizeof(*this)); m_nElements = 1; m_ElementStride = 4294967295u; }
    FORCEINLINE RecvProp() { memset(this, 0, sizeof(*this)); m_nElements = 1; m_ElementStride = 4294967295u; }
    // Receive properties use distinct field layouts for scalars, nested tables, and arrays.
    struct FieldLayout1 {};
    FORCEINLINE RecvProp(FieldLayout1, s32 count, u32 stride, s32 flags, const char* name, s32 size, s32 offset, s32 type, s32 bits, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct FieldLayout2 {};
    FORCEINLINE RecvProp(FieldLayout2, s32 count, u32 stride, s32 offset, s32 flags, s32 size, s32 extra, const char* name, s32 type, s32 bits, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct ElementLayout1 {};
    FORCEINLINE RecvProp(ElementLayout1, s32 flags, s32 size, s32 type, s32 offset, u32 stride, s32 count, const char* name, s32 bits, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nElements = count;
        m_ElementStride = stride;
        m_pVarName = name;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct FieldLayout3 {};
    FORCEINLINE RecvProp(FieldLayout3, s32 count, RecvTable* table, u32 stride, s32 offset, s32 flags, const char* name, s32 type, s32 bits, RecvVarProxyFn dtProxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_pDataTable = table;
        m_ElementStride = stride;
        m_Offset = offset;
        m_nFlags = flags;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
    }



    struct ArrayLayout1 {};
    FORCEINLINE RecvProp(ArrayLayout1, s32 count, u32 stride, const char* name, s32 offset, s32 type, RecvVarProxyFn dtProxy, s32 flags, s32 nameLen, s32 arrayCount, s32 elementStride, const RecvProp& element, const char* const* elementNames ) {
        alignas(16) RecvProp copy = element;
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = type;
        m_DataTableProxyFn = dtProxy;
        m_nFlags = flags;
        assert(arrayCount == 3 || arrayCount == 4);
        if (arrayCount == 3)
            InitArray<3>(name, offset, nameLen, elementStride, copy, elementNames);
        else
            InitArray<4>(name, offset, nameLen, elementStride, copy, elementNames);
    }

    struct ElementLayout2 {};
    FORCEINLINE RecvProp(ElementLayout2, s32 size, s32 extra, const char* name, s32 offset, s32 flags, s32 type, s32 bits, RecvVarProxyFn proxy, u32 stride, s32 count) {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nSize = size;
        m_nExtra10 = extra;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        m_nElements = count;
        m_ElementStride = stride;
    }

    struct FieldLayout4 {};
    FORCEINLINE RecvProp(FieldLayout4, s32 count, u32 stride, const char* name, s32 offset, s32 flags, s32 type, s32 bits, RecvVarProxyFn dtProxy, RecvTable* table) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
        m_pDataTable = table;
    }

    struct ElementLayout3 {};
    FORCEINLINE RecvProp(ElementLayout3, const char* name, RecvTable* table, s32 offset, s32 flags, s32 type, s32 bits, u32 stride, s32 count, RecvVarProxyFn dtProxy) {
        memset(this, 0, sizeof(*this));
        m_pVarName = name;
        m_pDataTable = table;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_nElements = count;
        m_ElementStride = stride;
        m_DataTableProxyFn = dtProxy;
    }

    struct FieldLayout5 {};
    FORCEINLINE RecvProp(FieldLayout5, s32 count, const char* name, u32 stride, RecvTable* table, s32 offset, s32 flags, s32 type, s32 bits, RecvVarProxyFn dtProxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_pVarName = name;
        m_ElementStride = stride;
        m_pDataTable = table;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
    }

    struct FieldLayout6 {};
    FORCEINLINE RecvProp(FieldLayout6, s32 count, const char* name, u32 stride, s32 offset, s32 flags, s32 size, s32 extra, s32 type, s32 bits, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_pVarName = name;
        m_ElementStride = stride;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct FieldLayout7 {};
    FORCEINLINE RecvProp(FieldLayout7, s32 count, u32 stride, s32 flags, s32 size, const char* name, s32 offset, s32 type, s32 bits, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = size;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct FieldLayout8 {};
    FORCEINLINE RecvProp(FieldLayout8, s32 type, const char* name, s32 count, u32 stride, s32 size, RecvVarProxyFn arrayProxy) {
        memset(this, 0, sizeof(*this));
        m_RecvType = type;
        m_pVarName = name;
        m_nElements = count;
        m_ElementStride = stride;
        m_nSize = size;
        m_pArrayProp = arrayProxy;
    }

    struct FieldLayout9 {};
    FORCEINLINE RecvProp(FieldLayout9, s32 count, u32 stride, s32 offset, s32 flags, const char* name, s32 type, s32 bits, s32 stringSize, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_Offset = offset;
        m_nFlags = flags;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_nStringBufSize = stringSize;
        m_ProxyFn = proxy;
    }

    struct ElementLayout4 {};
    FORCEINLINE RecvProp(ElementLayout4, const char* name, u32 stride, s32 count, s32 flags, s32 size, s32 type, s32 offset, s32 bits, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_pVarName = name;
        m_nElements = count;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct FieldLayout10 {};
    FORCEINLINE RecvProp(FieldLayout10, s32 count, u32 stride, const char* name, s32 offset, s32 flags, s32 size, s32 extra, s32 type, s32 bits, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct FieldLayout11 {};
    FORCEINLINE RecvProp(FieldLayout11, s32 count, u32 stride, s32 offset, s32 flags, s32 size, s32 extra, s32 type, const char* name, s32 bits, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra;
        m_RecvType = type;
        m_pVarName = name;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct ArrayLayout2 {};
    FORCEINLINE RecvProp(ArrayLayout2, const char* name, s32 count, u32 stride, s32 offset, s32 type, RecvVarProxyFn dtProxy, s32 flags, s32 nameLen, s32 arrayCount, s32 elementStride, const RecvProp& element, const char* const* elementNames ) {
        alignas(16) RecvProp copy = element;
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = type;
        m_DataTableProxyFn = dtProxy;
        m_nFlags = flags;
        assert(arrayCount == 3 || arrayCount == 4);
        if (arrayCount == 3)
            InitArray<3>(name, offset, nameLen, elementStride, copy, elementNames);
        else
            InitArray<4>(name, offset, nameLen, elementStride, copy, elementNames);
    }

    struct ElementLayout5 {};
    FORCEINLINE RecvProp(ElementLayout5, s32 flags, s32 size, const char* name, s32 type, s32 offset, s32 bits, RecvVarProxyFn proxy, u32 stride, s32 count) {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nFlags = flags;
        m_nSize = size;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        m_nElements = count;
        m_ElementStride = stride;
    }

    struct ElementLayout6 {};
    FORCEINLINE RecvProp(ElementLayout6, const char* name, s32 flags, s32 size, s32 type, s32 offset, s32 bits, RecvVarProxyFn proxy, u32 stride, s32 count) {
        memset(this, 0, sizeof(*this));
        m_pVarName = name;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        m_nElements = count;
        m_ElementStride = stride;
    }

    struct FieldLayout12 {};
    FORCEINLINE RecvProp(FieldLayout12, s32 count, const char* name, u32 stride, s32 flags, s32 size, s32 offset, s32 type, s32 bits, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_pVarName = name;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct ElementLayout7 {};
    FORCEINLINE RecvProp(ElementLayout7, u32 stride, s32 count, s32 size, s32 extra, const char* name, s32 offset, s32 flags, s32 type, s32 bits, RecvVarProxyFn proxy) {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_nSize = size;
        m_nExtra10 = extra;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct FieldLayout13 {};
    FORCEINLINE RecvProp(FieldLayout13, s32 count, u32 stride, s32 flags, s32 size, s32 extra, const char* name, s32 type, s32 offset, s32 bits, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra;
        m_pVarName = name;
        m_RecvType = type;
        m_Offset = offset;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct ElementLayout8 {};
    FORCEINLINE RecvProp(ElementLayout8, s32 offset, s32 flags, s32 type, s32 bits, const char* name, RecvTable* table, u32 stride, s32 count, RecvVarProxyFn dtProxy) {
        memset(this, 0, sizeof(*this));
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_pVarName = name;
        m_pDataTable = table;
        m_nElements = count;
        m_ElementStride = stride;
        m_DataTableProxyFn = dtProxy;
    }

    struct FieldLayout14 {};
    FORCEINLINE RecvProp(FieldLayout14, s32 count, u32 stride, s32 flags, s32 size, s32 extra, const char* name, s32 offset, s32 type, s32 bits, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct FieldLayout15 {};
    FORCEINLINE RecvProp(FieldLayout15, s32 count, u32 stride, s32 flags, s32 size, s32 offset, const char* name, s32 type, s32 bits, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct ElementLayout9 {};
    FORCEINLINE RecvProp(ElementLayout9, const char* name, s32 size, s32 extra, s32 offset, s32 flags, s32 type, s32 bits, RecvVarProxyFn proxy, u32 stride, s32 count) {
        memset(this, 0, sizeof(*this));
        m_pVarName = name;
        m_nSize = size;
        m_nExtra10 = extra;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        m_nElements = count;
        m_ElementStride = stride;
    }

    struct ElementLayout10 {};
    FORCEINLINE RecvProp(ElementLayout10, s32 flags, s32 size, s32 type, s32 offset, s32 bits, const char* name, u32 stride, s32 count, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_pVarName = name;
        m_nElements = count;
        m_ElementStride = stride;
        m_ProxyFn = proxy;
    }

    struct FieldLayout16 {};
    FORCEINLINE RecvProp(FieldLayout16, s32 count, u32 stride, const char* name, s32 offset, s32 flags, s32 type, s32 bits, s32 stringSize, RecvVarProxyFn proxy) {
        memset(this, 0, sizeof(*this));
        m_nElements = count;
        m_ElementStride = stride;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_nStringBufSize = stringSize;
        m_ProxyFn = proxy;
    }

    template<int Count>
    FORCEINLINE void InitArray(const char* name, s32 offset, s32 nameLen, s32 stride, const RecvProp& copy, const char* const* names)
    {
        struct Storage3 {
            RecvProp values[3];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        struct Storage4 {
            RecvProp values[4];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        static_assert(Count == 3 || Count == 4, "Player property array size");
        struct { RecvProp* elements; } allocation;
        if (Count == 3)
            allocation.elements = (new Storage3{{RecvProp(), RecvProp(), RecvProp()}})->values;
        else
            allocation.elements = (new Storage4{{RecvProp(), RecvProp(), RecvProp(), RecvProp()}})->values;
        RecvProp* arr = allocation.elements;
        assert(name && names && nameLen > 0 && strlen(name) + 1 == nameLen);
        char* parent = static_cast<char*>(MemAlloc(nameLen));
        strncpy(parent, name, nameLen);
        parent[nameLen - 1] = 0;
        for (s64 i = 0; i < Count; ++i) {
            arr[i] = copy;
            s32 distance = s32(i) * stride;
            arr[i].m_Offset = (arr[i].m_nBits & 0x10) ? offset + distance : distance;
            arr[i].m_pVarName = PointerOps::ThroughCarry(names)[i];
            arr[i].m_pParentArrayPropName = parent;
        }
        RecvTable* tbl = static_cast<RecvTable*>(MemAlloc(sizeof(RecvTable)));
        if (tbl)
            InitRecvTable_1405A7AA0(tbl, arr, Count, name);
        else
            tbl = nullptr;
        m_pDataTable = tbl;
    }
    struct PlayerArray {};
    FORCEINLINE RecvProp(PlayerArray, const char* name, s32 offset, s32 elementStride,
                         s64 flags, s32 count, const RecvProp& element, RecvVarProxyFn proxy) {
        RecvPropArray3_1405A7BC0(this, name, offset, elementStride, flags, 0, count, 0, element, proxy);
    }

    FORCEINLINE RecvProp(const char* name) {
        InitZero();
        m_nFlags = 0; m_nSize = 4; m_nExtra10 = 0; m_pVarName = name; m_RecvType = 0; m_Offset = 0; m_nBits = 0; m_ProxyFn = nullptr;
    }
    struct TDT {};
    FORCEINLINE RecvProp(TDT, const char* name, RecvTable* table, RecvVarProxyFn dtProxy) {
        InitZero();
        m_Offset = 0; m_nFlags = 0; m_pVarName = name; m_RecvType = 10; m_nBits = 0;
        m_DataTableProxyFn = dtProxy; m_pDataTable = table;
    }
    struct TElem {};
    FORCEINLINE RecvProp(TElem, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 bits, RecvTable* table, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) {
        Clear_14119FFD0(this,0,0x68);
        m_nSize = size; m_nExtra10 = 0; m_pVarName = name;
        m_Offset = offset; m_nFlags = flags; m_RecvType = type;
        m_nBits = bits; m_ProxyFn = proxy;
        m_nElements = 1; m_ElementStride = 4294967295u;
    }
    struct KnockBackElement {};
    FORCEINLINE RecvProp(KnockBackElement, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 bits, RecvTable* table, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) {
        memset(this,0,0x68);
        m_nElements = 1; m_ElementStride = 4294967295u;
        m_Offset = offset; m_nFlags = flags; m_pVarName = name;
        m_pDataTable = table; m_RecvType = type; m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
    }
    struct TimeElement {};
    FORCEINLINE RecvProp(TimeElement, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 bits, RecvTable* table, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) {
        memset(this,0,0x68);
        m_pVarName = name; m_nFlags = flags; m_nSize = size; m_Offset = offset; m_RecvType = type;
        m_nBits = bits; m_ProxyFn = proxy;
        m_nElements = 1; m_ElementStride = 4294967295u;
    }
    struct SmallElement {};
    FORCEINLINE RecvProp(SmallElement, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 bits, RecvTable* table, RecvVarProxyFn proxy, RecvVarProxyFn dtProxy) {
        memset(this,0,0x68);
        m_pVarName = name; m_nSize = size; m_nExtra10 = 0; m_Offset = offset; m_nFlags = flags; m_RecvType = type;
        m_nBits = bits; m_ProxyFn = proxy;
        m_nElements = 1; m_ElementStride = 4294967295u;
    }
    FORCEINLINE void InitElements(s32 count) {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nElements = count;
    }

    struct T0 {};
    FORCEINLINE RecvProp(T0, const char* name, s32 type, s32 offset, s32 flags, s32 bits, s32 nelem, u32 stride, RecvTable* table, RecvVarProxyFn dtProxy) {
        InitElements(nelem);
        m_pVarName = name;
        m_ElementStride = stride;
        m_pDataTable = table;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
    }
    struct T1 {};
    FORCEINLINE RecvProp(T1, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 bits, s32 nelem, u32 stride, RecvVarProxyFn proxy) {
        InitElements(nelem);
        m_pVarName = name;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct T2 {};
    FORCEINLINE RecvProp(T2, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 nelem, u32 stride, RecvVarProxyFn proxy) {
        InitElements(nelem);
        m_pVarName = name;
        m_ElementStride = stride;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct T3 {};
    FORCEINLINE RecvProp(T3, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 bits, s32 nelem, u32 stride, RecvVarProxyFn proxy) {
        InitElements(nelem);
        m_pVarName = name;
        m_ElementStride = stride;
        m_ProxyFn = proxy;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
    }
    struct T4 {};
    FORCEINLINE RecvProp(T4, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 bits, s32 nelem, u32 stride, RecvVarProxyFn proxy) {
        InitElements(nelem);
        m_pVarName = name;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_ProxyFn = proxy;
        m_nBits = bits;
    }
    struct T5 {};
    FORCEINLINE RecvProp(T5, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 nelem, u32 stride, RecvVarProxyFn proxy) {
        InitElements(nelem);
        m_ElementStride = stride;
        m_Offset = offset;
        m_nFlags = flags;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_RecvType = type;
        m_nBits = bits;
    }
    struct T6 {};
    FORCEINLINE RecvProp(T6, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 extra10, s32 bits, s32 nelem, u32 stride, RecvVarProxyFn proxy) {
        InitElements(nelem);
        m_ElementStride = stride;
        m_Offset = offset;
        m_nFlags = flags;
        m_nSize = size;
        m_nExtra10 = extra10;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct T7 {};
    FORCEINLINE RecvProp(T7, const char* name, s32 type, s32 offset, s32 flags, s32 bits, s32 nelem, u32 stride, RecvTable* table, RecvVarProxyFn dtProxy) {
        InitElements(nelem);
        m_ElementStride = stride;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
        m_pDataTable = table;
    }
    struct T8 {};
    FORCEINLINE RecvProp(T8, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 bits, s32 nelem, u32 stride, RecvVarProxyFn proxy) {
        InitElements(nelem);
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = size;
        m_pVarName = name;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct T9 {};
    FORCEINLINE RecvProp(T9, const char* name, s32 type, s32 offset, s32 flags, s32 size, s32 bits, s32 nelem, u32 stride, RecvVarProxyFn proxy) {
        InitElements(nelem);
        m_ElementStride = stride;
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    template<s32 count>
    static FORCEINLINE RecvProp MakeArr(const char* name, s32 offset, s32 nameLen, s32 stride, const RecvProp& elemProp, RecvVarProxyFn dtProxy, const char* const* elemNames) {
        alignas(16) RecvProp copy = elemProp;
        RecvProp p;
        p.m_nElements = 1;
        p.m_ElementStride = -1;
        p.m_pVarName = name;
        p.m_Offset = offset;
        p.m_RecvType = 10;
        p.m_DataTableProxyFn = dtProxy;
        p.m_nFlags = 0;
        struct ArrayStorage { RecvProp props[count]; static void* operator new(size_t bytes) { return MemAlloc(bytes); } };
        static_assert(count == 2, "Player pair");
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{ RecvProp(), RecvProp() }};
#ifdef _DEBUG
        assert(allocation.storage);
        assert(name && nameLen == strlen(name) + 1);
        assert(elemNames);
#endif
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
    struct TA3 {};
    FORCEINLINE RecvProp(TA3, const char* name, s32 offset, s32 elemSize, s32 flags, s32 nElements, const RecvProp& elemProp, RecvVarProxyFn dtProxy) {
        RecvPropArray3_1405A7BC0(this, name, offset, elemSize, flags, 0, nElements, 0, elemProp, dtProxy);
    }

    FORCEINLINE RecvProp(const char* name, RecvKind type, int offset, int size, int flags,
                         int bits, RecvVarProxyFn proxy, ScalarOrder order = ScalarOrder::NameFirst)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nElements = 1;
        switch (order)
        {
        case ScalarOrder::NameFirst:
            this->m_pVarName = name;
            m_ElementStride = -1;
            this->m_Offset = offset;
            this->m_nFlags = flags;
            this->m_nSize = size;
            m_nExtra10 = 0;
            break;
        case ScalarOrder::FlagsFirst:
            this->m_pVarName = name;
            m_ElementStride = -1;
            this->m_nFlags = flags;
            this->m_nSize = size;
            if (type == RecvKind::Integer) m_nExtra10 = 0;
            this->m_Offset = offset;
            break;
        case ScalarOrder::OffsetFirst:
            m_ElementStride = -1;
            this->m_Offset = offset;
            this->m_nFlags = flags;
            this->m_nSize = size;
            m_nExtra10 = 0;
            this->m_pVarName = name;
            break;
        case ScalarOrder::FlagsBeforeName:
            m_ElementStride = -1;
            this->m_nFlags = flags;
            this->m_nSize = size;
            m_nExtra10 = 0;
            this->m_pVarName = name;
            this->m_Offset = offset;
            break;
        }
        this->m_RecvType = type;
        this->m_nBits = bits;
        m_ProxyFn = proxy;
    }

    struct Element {};
    FORCEINLINE RecvProp(Element, const char* name, RecvKind kind, int off, int width, int mask, int precision, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        if (kind == RecvKind::Integer)
        {
            m_nSize = width;
            m_nExtra10 = 0;
            this->m_pVarName = name;
            m_nFlags = mask;
            m_Offset = off;
        }
        else
        {
            m_nFlags = mask;
            this->m_pVarName = name;
            m_nSize = width;
            m_Offset = off;
        }
        m_RecvType = kind;
        m_nBits = precision;
        m_ProxyFn = proxy;
        m_nElements = 1;
        m_ElementStride = -1;
    }
    FORCEINLINE RecvProp(const char* name, RecvTable* nested)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nElements = 1;
        this->m_pVarName = name;
        m_ElementStride = -1;
        m_Offset = 0;
        m_nFlags = 0;
        m_pDataTable = nested;
        m_RecvType = RecvKind::Table;
        m_nBits = 0;
        m_DataTableProxyFn = Proxy_1405A8010;
    }

    struct RuntimeElement {};
    FORCEINLINE RecvProp(RuntimeElement, const char* name, RecvKind kind, int off, int width, int mask, int precision, RecvVarProxyFn proxy)
    {
        memset(this, 0, sizeof(*this));
        if (kind == RecvKind::Integer)
        {
            this->m_pVarName = name;
            m_nSize = width;
            m_nExtra10 = 0;
            m_ProxyFn = proxy;
            m_nFlags = mask;
            m_Offset = off;
            m_RecvType = kind;
            m_nBits = precision;
            m_nElements = 1;
            m_ElementStride = -1;
        }
        else
        {
            this->m_pVarName = name;
            m_nFlags = mask;
            m_nSize = width;
            m_Offset = off;
            m_RecvType = kind;
            m_nBits = precision;
            m_ProxyFn = proxy;
            m_nElements = 1;
            m_ElementStride = -1;
        }
    }
    struct RuntimeArray {};

    FORCEINLINE RecvProp(RuntimeArray, const char* name, int offset, int stride, int flags,
                         int count, const RecvProp& source)
    {
        RecvPropArray3_1405A7BC0(this, name, offset, stride, flags, 0, count, 0, source, PointerOps::ThroughCarry(Proxy_1405A8010));
    }

    template<int Count, size_t Length>
    static FORCEINLINE RecvProp Array(const char (&name)[Length], int offset, int stride, int flags, const RecvProp& source)
    {
        alignas(16) RecvProp copy = source;
        RecvProp result;
        result.m_pVarName = name;
        result.m_Offset = offset;
        result.m_RecvType = RecvKind::Table;
        result.m_DataTableProxyFn = Proxy_1405A8010;
        result.m_nFlags = flags;

        struct Storage2 {
            RecvProp props[2];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        struct Storage9 {
            RecvProp props[9];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        static_assert(Count == 2 || Count == 9, "View model array count");
        struct { RecvProp* elements; } allocation;
        if (Count == 2)
            allocation.elements = (new Storage2{{RecvProp(), RecvProp()}})->props;
        else
            allocation.elements = (new Storage9{{
                RecvProp(), RecvProp(), RecvProp(),
                RecvProp(), RecvProp(), RecvProp(),
                RecvProp(), RecvProp(), RecvProp()
            }})->props;
#ifdef _DEBUG
        assert(allocation.elements);
        assert(Length == strlen(name) + 1);
#endif
        RecvProp* elements = allocation.elements;
        auto* parent = static_cast<char*>(MemAlloc(Length));
        strncpy(parent, name, Length);
        parent[Length - 1] = 0;
        for (s64 i = 0; i < Count; ++i)
        {
            elements[i] = copy;
            const int displacement = static_cast<int>(i) * stride;
            elements[i].m_Offset = (elements[i].m_nBits & 0x10) ? offset + displacement : displacement;
            elements[i].m_pVarName = PointerOps::ThroughCarry(g_ElemNames_141315840)[i];
            elements[i].m_pParentArrayPropName = parent;
        }

        auto* table = static_cast<RecvTable*>(MemAlloc(0x4e0));
        if (table)
            InitRecvTable_1405A7AA0(table, elements, Count, name);
        else
            table = nullptr;
        result.m_pDataTable = table;
        return result;
    }
};
static_assert(sizeof(RecvProp) == 0x68, "Receive property size");
static_assert(offsetof(RecvProp, m_pParentArrayPropName) == 0x60, "Array parent name offset");
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E10();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140678590();
extern "C" void Proxy_140678640();
extern "C" void Proxy_1406786F0();
extern "C" void Proxy_140744890();
extern "C" RecvTable g_RecvTable_141F167C0;
extern "C" RecvTable g_RecvTable_141F17180;
extern "C" RecvTable g_RecvTable_141F1C810;
extern "C" RecvTable g_RecvTable_141F20430;
extern "C" RecvTable g_RecvTable_141F2B290;
extern "C" RecvTable g_RecvTable_141F2F0B0;
extern "C" RecvTable g_RecvTable_1422B72E0;
extern "C" RecvTable g_RecvTable_14232D4E0;
extern "C" const char* g_ElemNames_141315840[];
static DECOMP_NOINLINE RecvProp* RecvPropArray3_1405A7BC0(
    RecvProp* pOut,
    const char* pVarName,
    s64 offset,
    s64 elementStride,
    s64 flags,
    s64 /*reserved*/,
    s64 nElements,
    s64 /*reserved*/,
    RecvProp elemProp,
    RecvVarProxyFn dtProxy)
{
#ifdef _DEBUG
    assert(pOut && pVarName);
#endif
    Clear_14119FFD0(pOut, 0, sizeof(*pOut));
    pOut->m_DataTableProxyFn = dtProxy;
    pOut->m_nFlags = flags;
    pOut->m_nElements = 1;
    pOut->m_ElementStride = -1;
    pOut->m_pVarName = pVarName;
    pOut->m_Offset = (s32)offset;
    pOut->m_RecvType = 10;

#ifdef _DEBUG
    assert(nElements > 0);
#endif
    RecvProp* arr = new RecvProp[(size_t)nElements];

    s64 len = (s64)strlen(pVarName) + 1;
    char* nameCopy = (char*)MemAlloc((size_t)len);
    strncpy(nameCopy, pVarName, (size_t)len);
    if (len > 0) nameCopy[len - 1] = 0;

    for (s64 i = 0; i < nElements; i++) {
        arr[i] = elemProp;
        s32 off = (s32)i * (s32)elementStride;
        if (arr[i].m_nBits & 0x10) off += (s32)offset;
        arr[i].m_Offset = off;
        arr[i].m_pVarName = g_ElemNames_141315840[i];
        arr[i].m_pParentArrayPropName = nameCopy;
    }

    RecvTable* tbl = (RecvTable*)MemAlloc(0x4e0);
    if (tbl) {
        InitRecvTable_1405A7AA0(tbl, arr, (s32)nElements, pVarName);
        pOut->m_pDataTable = tbl;
    } else {
        pOut->m_pDataTable = nullptr;
    }
    return pOut;
}

extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E10();
extern "C" void Proxy_1405A7E30();
extern "C" void Proxy_1405A8010();
struct ProxyData { byte pad[0x20]; int integer; };
extern "C" u32 g_ChangeCounter_14D4DCFC8;
// Each counted field uses the same integer update and change counter.
template<int Offset>
struct CountUpdatedField
{
    static void Proxy_14064A6A0(const ProxyData& data, void*, int* out)
    {
        const int value = data.integer;
        ++g_ChangeCounter_14D4DCFC8;
        *out = value;
    }

    static FORCEINLINE RecvProp Make(const char* name)
    {
        static_assert(Offset >= 0 && Offset + sizeof(int) <= 0x41c0, "Player integer field");
        return RecvProp(RecvProp::FieldLayout10(), 1, 4294967295u, name, Offset, 0, sizeof(int),
                        0, 0, 0, reinterpret_cast<RecvVarProxyFn>(&Proxy_14064A6A0));
    }
};

extern "C" void Proxy_14064A6B0();
extern "C" void Proxy_14064A6C0();
extern "C" void Proxy_1406787A0();
extern "C" void Proxy_1406787F0();
extern "C" void Proxy_140744890();
extern "C" RecvTable g_RecvTable_141F162E0;
extern "C" RecvTable g_RecvTable_141F17660;
extern "C" RecvTable g_RecvTable_141F19DE0;
extern "C" RecvTable g_RecvTable_141F1B820;
extern "C" RecvTable g_RecvTable_141F1E050;
extern "C" RecvTable g_RecvTable_141F20430;
extern "C" RecvTable g_RecvTable_141F22440;
extern "C" RecvTable g_RecvTable_141F22F40;
extern "C" RecvTable g_RecvTable_141F234A0;
extern "C" RecvTable g_RecvTable_141F252D0;
extern "C" RecvTable g_RecvTable_141F27F50;
extern "C" RecvTable g_RecvTable_14232D9C0;
extern "C" RecvTable g_RecvTable_14232DF40;
extern "C" RecvTable g_RecvTable_142342290;
extern "C" RecvTable g_RecvTable_142342810;
extern "C" const char* g_ElemNames_141315840[];

} // namespace PlayerAndViewModelRecv

using namespace PlayerAndViewModelRecv;

static FORCEINLINE void SetClassSize(void**) { g_RecvTable_141F20430.classSize = 0x41c0; }

// @decomp va=0x14064d810 symbol=ClientClassInit_14064D810 status=cleaned name=ClientClassInit<DT_LocalPlayerExclusive> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_14064D810(void* self) {
    auto entry = self;
    SetClassSize(&entry);

    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::T0(), "m_Local", 10, 0x1a30, 0, 0, 1, 4294967295u, &g_RecvTable_1422B72E0, Proxy_1405A8010),
        RecvProp(RecvProp::T1(), "m_vecAbsVelocity", 2, 0x140, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T2(), "m_lastUCmdSimulationTicks", 8, 0x1910, 0, 4, 0, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_lastUCmdSimulationRemainderTime", 1, 0x1914, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_localOrigin", 3, 0x4, 0x0, 12, 16, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_localOrigin.z", 1, 0xc, 0x0, 4, 16, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_flFriction", 1, 0x434, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T3(), "m_vecVelocity.x", 1, 0x41c, 0x0, 4, 0, 1, 4294967295u, Proxy_140678590),
        RecvProp(RecvProp::T3(), "m_vecVelocity.y", 1, 0x420, 0x0, 4, 0, 1, 4294967295u, Proxy_140678640),
        RecvProp(RecvProp::T4(), "m_vecVelocity.z", 1, 0x424, 0x0, 4, 0, 1, 4294967295u, Proxy_1406786F0),
        RecvProp(RecvProp::T1(), "m_vecBaseVelocity", 2, 0x3d0, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_upDirPredicted", 2, 0x2678, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_wallRunStartTime", 9, 0x307c, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T1(), "m_wallRunClearTime", 9, 0x3080, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T1(), "m_lastWallRunStartPos", 2, 0x2684, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T5(), "m_bIsStickySprinting", 0, 0x2824, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T1(), "m_fStickySprintMinTime", 1, 0x25f8, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_sprintStartedTime", 9, 0x2608, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T1(), "m_sprintStartedFrac", 1, 0x260c, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_sprintEndedTime", 9, 0x2610, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T1(), "m_sprintEndedFrac", 1, 0x2614, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_stickySprintStartTime", 9, 0x2618, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T2(), "m_dodging", 0, 0x3094, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T2(), "m_dodgingInAir", 0, 0x30ee, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T1(), "m_traversalBegin", 2, 0x26f0, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_traversalMid", 2, 0x26fc, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_traversalEnd", 2, 0x2708, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_traversalMidFrac", 1, 0x2714, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_traversalForwardDir", 2, 0x2718, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_traversalStartTime", 9, 0x2734, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T1(), "m_traversalHandAppearTime", 9, 0x2738, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T1(), "m_traversalProgress", 1, 0x2730, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_traversalReleaseTime", 9, 0x273c, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T1(), "m_traversalBlendOutStartTime", 9, 0x2740, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T1(), "m_traversalBlendOutStartOffset", 2, 0x2744, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_wallDangleJumpOffTime", 9, 0x275c, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T2(), "m_wallDangleMayHangHere", 0, 0x2760, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T2(), "m_wallDangleForceFallOff", 0, 0x2761, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T2(), "m_wallDangleLastPushedForward", 0, 0x2762, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T2(), "m_wallDangleDisableWeapon", 0, 0x2764, 0, 4, 0, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_sprintTiltVel", 1, 0x282c, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T2(), "m_sprintTiltPoseParameter", 0, 0x2830, 0, 4, 0, 2, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T2(), "m_sprintFracPoseParameter", 0, 0x2834, 0, 4, 0, 2, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_prevMoveYaw", 1, 0x2828, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp::MakeArr<2>("m_tethers", 0x1824, 10, 16, RecvProp(RecvProp::TDT(), "m_tethers", &g_RecvTable_141F1C810, Proxy_1405A8010), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::T6(), "m_slowMoEnabled", 0, 0x2814, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_sliding", 0, 0x2815, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_slideLongJumpAllowed", 0, 0x2816, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_ziplineAllowed", 0, 0x2994, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_lastZipline", 0, 0x299c, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::T1(), "m_lastZiplineDetachTime", 9, 0x29a0, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T7(), "m_zipline", 10, 0x29b0, 0, 0, 1, 4294967295u, &g_RecvTable_141F2B290, Proxy_1405A8010),
        RecvProp(RecvProp::T8(), "m_ziplineViewOffsetPosition", 2, 0x2a20, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T8(), "m_ziplineViewOffsetVelocity", 2, 0x2a2c, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_ziplineGrenadeEntity", 0, 0x2a38, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::T6(), "m_highSpeedViewmodelAnims", 0, 0x2a48, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T2(), "m_playAnimationType", 0, 0x2a4c, 0, 4, 0, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_detachGrappleOnPlayAnimationEnd", 0, 0x2a50, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp::MakeArr<2>("m_playAnimationNext", 0x2a54, 20, 4, RecvProp(RecvProp::TElem(), "m_playAnimationNext[0]", 0, 0x2a54, 0, 4, 0, nullptr, nullptr, nullptr), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::T6(), "m_playAnimationEntityBlocker", 0, 0x2a5c, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::T6(), "m_playAnimationEntityBlockerDucking", 0, 0x2a60, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_hConstraintEntity", 0, 0x2f5c, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::T8(), "m_vecConstraintCenter", 2, 0x2f60, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_flConstraintRadius", 1, 0x2f6c, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_flConstraintWidth", 1, 0x2f70, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_flConstraintSpeedFactor", 1, 0x2f74, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_bConstraintPastRadius", 0, 0x2f78, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T9(), "m_flLaggedMovementValue", 1, 0x358c, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_lastMoveInputTime", 9, 0x3590, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T6(), "m_ignoreEntityForMovementUntilNotTouching", 0, 0x3594, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::T2(), "m_viewConeActive", 0, 0x2c65, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_viewConeParented", 0, 0x2c66, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_viewConeParity", 0, 0x2c68, 0, 4, 0, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_viewConeLerpTime", 1, 0x32d4, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_firstPersonProxy", 0, 0x3138, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::T6(), "m_predictedFirstPersonProxy", 0, 0x313c, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::T2(), "m_petTitanMode", 0, 0x319c, 0, 4, 0, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_hardpointEntity", 0, 0x314c, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::T7(), "m_currentFrameLocalPlayer", 10, 0x1ee8, 0, 0, 1, 4294967295u, &g_RecvTable_141F2F0B0, Proxy_1405A8010),
        RecvProp(RecvProp::T6(), "m_hThirdPersonEnt", 0, 0x31a4, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::T6(), "m_thirdPersonShoulderView", 0, 0x31a8, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T7(), "m_thirdPerson", 10, 0x3204, 0, 0, 1, 4294967295u, &g_RecvTable_141F167C0, Proxy_1405A8010),
        RecvProp(RecvProp::T1(), "m_airSpeed", 1, 0x3108, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_airAcceleration", 1, 0x310c, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T8(), "m_observerModeStaticPosition", 2, 0x2fd4, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T8(), "m_observerModeStaticAngles", 2, 0x2fe0, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_observerModeStaticFOVOverride", 1, 0x2fec, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_lungeTargetEntity", 0, 0x3adc, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::T2(), "m_isLungingToPosition", 0, 0x3ae0, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T8(), "m_lungeTargetPosition", 2, 0x3ae4, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T8(), "m_lungeStartPositionOffset", 2, 0x3af0, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T8(), "m_lungeEndPositionOffset", 2, 0x3afc, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_lungeStartTime", 9, 0x3b08, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T9(), "m_lungeEndTime", 9, 0x3b0c, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T2(), "m_lungeCanFly", 0, 0x3b10, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_lungeLockPitch", 0, 0x3b11, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T9(), "m_lungeStartPitch", 1, 0x3b14, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_lungeSmoothTime", 1, 0x3b18, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_lungeMaxTime", 1, 0x3b1c, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_lungeMaxEndSpeed", 1, 0x3b20, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_boosting", 0, 0x2a68, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_activateBoost", 0, 0x2a69, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_repeatedBoost", 0, 0x2a6a, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T9(), "m_boostMeter", 1, 0x2a6c, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_jetpack", 0, 0x2a70, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_activateJetpack", 0, 0x2a71, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T2(), "m_jetpackAfterburner", 0, 0x2a72, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T6(), "m_gliding", 0, 0x2a73, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T9(), "m_glideMeter", 1, 0x2a74, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_glideRechargeDelayAccumulator", 1, 0x2a78, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_hovering", 0, 0x2a7c, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T9(), "m_lastJumpHeight", 1, 0x2a80, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_slipAirRestrictDirection", 2, 0x2ad0, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_slipAirRestrictTime", 9, 0x2adc, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T7(), "NearbyPushers", 10, 0x0, 0, 0, 1, 4294967295u, &g_RecvTable_141F17180, Proxy_1405A8010),
        RecvProp(RecvProp::T6(), "m_nearbyPusherCount", 0, 0x4014, 0, 4, 0, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T8(), "m_pushAwayFromTopAcceleration", 2, 0x4024, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_minimapTargetZoomScale", 1, 0x4034, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T1(), "m_minimapTargetLerpTime", 9, 0x4038, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T9(), "m_wallrunFrictionScale", 1, 0x26a8, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_groundFrictionScale", 1, 0x26ac, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_playerScriptNetDataExclusive", 0, 0x4040, 0, 4, 0, 0, 1, 4294967295u, Proxy_140744890),
        RecvProp(RecvProp::TA3(), "m_modInventory", 0x2264, 4, 0, 32, RecvProp(RecvProp::TElem(), "m_modInventory[0]", 0, 0x2264, 0x0, 4, 0, nullptr, nullptr, nullptr), Proxy_1405A8010),
        RecvProp(RecvProp::TA3(), "m_consumableInventory", 0x22e4, 2, 0, 32, RecvProp(RecvProp::SmallElement(), "m_consumableInventory[0]", 0, 0x22e4, 0x0, 2, 0, nullptr, Proxy_1405A7E10, nullptr), Proxy_1405A8010),
        RecvProp(RecvProp::T9(), "m_lastKillTime", 9, 0x3058, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T9(), "m_skydiveForwardPoseValueVelocity", 1, 0x4064, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T8(), "m_skydiveForwardPoseValueCurrent", 1, 0x406c, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_skydiveSidePoseValueCurrent", 1, 0x4078, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_skydiveSidePoseValueVelocity", 1, 0x4070, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_skydiveYawVelocity", 1, 0x407c, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T9(), "m_freefallStartTime", 9, 0x409c, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T9(), "m_freefallEndTime", 9, 0x40a0, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T1(), "m_freefallAnticipateStartTime", 9, 0x40a4, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T9(), "m_freefallAnticipateEndTime", 9, 0x40a8, 0x0, 4, 8, 1, 4294967295u, Proxy_1405A7B90),
        RecvProp(RecvProp::T9(), "m_freefallDistanceToLand", 1, 0x40ac, 0x0, 4, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_skydiveFreelookEnabled", 0, 0x40c0, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T8(), "m_skydiveFreelookLockedAngle", 2, 0x40c4, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_skydiveFollowing", 0, 0x40d8, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T8(), "m_skydiveUnfollowVelocity", 2, 0x40dc, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_skydiveIsNearLeviathan", 0, 0x40e9, 0, 1, 0, 0, 1, 4294967295u, Proxy_1405A7E00),
        RecvProp(RecvProp::T8(), "m_skydiveLeviathanHitPosition", 2, 0x40ec, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T8(), "m_skydiveLeviathanHitNormal", 2, 0x40f8, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T8(), "m_skydiveSlipVelocity", 2, 0x4104, 0x0, 12, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::T6(), "m_twitchRewardBits", 7, 0x4110, 0, 8, 0, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::TA3(), "m_playerKnockBacks", 0x4120, 32, 0, 4, RecvProp(RecvProp::KnockBackElement(), nullptr, 10, 0x0, 0x0, 0, 0, &g_RecvTable_14232D4E0, nullptr, Proxy_1405A8010), Proxy_1405A8010),
        RecvProp(RecvProp::T6(), "m_armsModelIndex", 0, 0x41a0, 0, 4, 0, 0, 1, 4294967295u, nullptr),
        RecvProp(RecvProp::TA3(), "m_replayImportantSounds_networkTableSoundID", 0x2c18, 4, 0, 4, RecvProp(RecvProp::SmallElement(), "m_replayImportantSounds_networkTableSoundID[0]", 0, 0x2c18, 0x0, 4, 0, nullptr, nullptr, nullptr), Proxy_1405A8010),
        RecvProp(RecvProp::TA3(), "m_replayImportantSounds_beginTime", 0x2c28, 4, 0, 4, RecvProp(RecvProp::TimeElement(), "m_replayImportantSounds_beginTime[0]", 9, 0x2c28, 0x0, 4, 8, nullptr, Proxy_1405A7B90, nullptr), Proxy_1405A8010),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F20430, props + 1, 148, "DT_LocalPlayerExclusive");
    return 1;
}



struct BaseViewModel;
static FORCEINLINE void SetViewModelClassSize(BaseViewModel**)
{
    g_RecvTable_1422E58F0.classSize = 0x4c40;
}

// Initialize the view model's receive table and its animation overlay properties.
// @decomp va=0x1407e38d0 symbol=Init_DT_BaseViewModel_1407E38D0 status=cleaned name=ClientClassInit<DT_BaseViewModel> subsys=animation
extern "C" DECOMP_NOINLINE int Init_DT_BaseViewModel_1407E38D0(BaseViewModel* instance)
{


    auto entry = instance;
    SetViewModelClassSize(&entry);
    static RecvProp props[] = {

        RecvProp("should_never_see_this"),
        RecvProp("m_flModelScale", RecvKind::Float, 0xf0c, 4, 0x0, 0, nullptr, ScalarOrder::FlagsFirst),
        RecvProp("m_nModelIndex", RecvKind::Integer, 0x60, 4, 0x0, 16, nullptr, ScalarOrder::NameFirst),
        RecvProp("m_hWeapon", RecvKind::Integer, 0x1ac4, 4, 0x0, 0, Proxy_140744890, ScalarOrder::NameFirst),
        RecvProp("m_nBody", RecvKind::Integer, 0xe50, 4, 0x0, 0, nullptr, ScalarOrder::NameFirst),
        RecvProp("m_animSequence", RecvKind::Integer, 0x1c, 4, 0x80, 48, nullptr, ScalarOrder::FlagsFirst),
        RecvProp("m_animModelIndex", RecvKind::Integer, 0x18, 4, 0x80, 48, nullptr, ScalarOrder::FlagsFirst),
        RecvProp("m_animStartTime", RecvKind::Time, 0x8, 4, 0x80, 56, Proxy_1405A7B90, ScalarOrder::FlagsFirst),
        RecvProp("m_animStartCycle", RecvKind::Float, 0xc, 4, 0x80, 48, nullptr, ScalarOrder::FlagsFirst),
        RecvProp("m_bSequenceFinished", RecvKind::Integer, 0xf00, 1, 0x0, 0, Proxy_1405A7E00, ScalarOrder::NameFirst),
        RecvProp("m_isAdsTransition", RecvKind::Integer, 0x1ac1, 1, 0x0, 0, Proxy_1405A7E00, ScalarOrder::NameFirst),
        RecvProp("m_animPlaybackRate", RecvKind::Float, 0x10, 4, 0x80, 48, nullptr, ScalarOrder::FlagsFirst),
        RecvProp("m_animFrozen", RecvKind::Integer, 0x14, 1, 0x80, 48, Proxy_1405A7E00, ScalarOrder::FlagsFirst),
        RecvProp("m_fEffects", RecvKind::Integer, 0x40, 4, 0x0, 16, nullptr, ScalarOrder::NameFirst),
        RecvProp("m_viewModelOwner", RecvKind::Integer, 0x16d8, 4, 0x0, 0, Proxy_140744890, ScalarOrder::NameFirst),
        RecvProp::Array<2>("m_tracerAttachments", 0x1ac8, 4, 0x0,
            RecvProp(RecvProp::Element{}, "m_tracerAttachments[0]", RecvKind::Integer, 0x1ac8, 4, 0x0, 0, nullptr)),
        RecvProp::Array<2>("m_tracerAttachmentsScoped", 0x1ad0, 4, 0x0,
            RecvProp(RecvProp::Element{}, "m_tracerAttachmentsScoped[0]", RecvKind::Integer, 0x1ad0, 4, 0x0, 0, nullptr)),
        RecvProp("m_nNewSequenceParity", RecvKind::Integer, 0x20, 4, 0x80, 48, nullptr, ScalarOrder::FlagsBeforeName),
        RecvProp("m_nResetEventsParity", RecvKind::Integer, 0xe5c, 4, 0x0, 0, nullptr, ScalarOrder::OffsetFirst),
        RecvProp("m_nRenderMode", RecvKind::Integer, 0x451, 1, 0x0, 0, Proxy_1405A7E00, ScalarOrder::OffsetFirst),
        RecvProp("m_clrRender", RecvKind::Integer, 0x50, 4, 0x0, 0, Proxy_14060A300, ScalarOrder::NameFirst),
        RecvProp("m_projectileIsVisible", RecvKind::Integer, 0x16dc, 1, 0x0, 0, Proxy_1405A7E00, ScalarOrder::OffsetFirst),
        RecvProp("m_bBlockEventLayer", RecvKind::Integer, 0x1ac0, 1, 0x0, 0, Proxy_1405A7E00, ScalarOrder::NameFirst),
        RecvProp::Array<9>("m_animOverlayIsActive", 0x8, 1, 0x88,
            RecvProp(RecvProp::Element{}, "m_animOverlayIsActive[0]", RecvKind::Integer, 0x8, 1, 0x88, 48, Proxy_1405A7E00)),
        RecvProp::Array<9>("m_animOverlayModelIndex", 0x80, 4, 0x88,
            RecvProp(RecvProp::Element{}, "m_animOverlayModelIndex[0]", RecvKind::Integer, 0x80, 4, 0x88, 48, nullptr)),
        RecvProp::Array<9>("m_animOverlaySequence", 0xa4, 4, 0x88,
            RecvProp(RecvProp::Element{}, "m_animOverlaySequence[0]", RecvKind::Integer, 0xa4, 4, 0x88, 48, nullptr)),
        RecvProp::Array<9>("m_animOverlayStartTime", 0x14, 4, 0x88,
            RecvProp(RecvProp::Element{}, "m_animOverlayStartTime[0]", RecvKind::Time, 0x14, 4, 0x88, 56, Proxy_1405A7B90)),
        RecvProp::Array<9>("m_animOverlayStartCycle", 0x38, 4, 0x88,
            RecvProp(RecvProp::Element{}, "m_animOverlayStartCycle[0]", RecvKind::Float, 0x38, 4, 0x88, 48, nullptr)),
        RecvProp::Array<9>("m_animOverlayPlaybackRate", 0x5c, 4, 0x88,
            RecvProp(RecvProp::Element{}, "m_animOverlayPlaybackRate[0]", RecvKind::Float, 0x5c, 4, 0x88, 48, nullptr)),
        RecvProp::Array<9>("m_animOverlayWeight", 0xc8, 4, 0x88,
            RecvProp(RecvProp::Element{}, "m_animOverlayWeight[0]", RecvKind::Float, 0xc8, 4, 0x88, 48, nullptr)),
        RecvProp::Array<9>("m_animOverlayOrder", 0xec, 4, 0x88,
            RecvProp(RecvProp::Element{}, "m_animOverlayOrder[0]", RecvKind::Integer, 0xec, 4, 0x88, 48, nullptr)),
        RecvProp::Array<9>("m_animOverlayAnimTime", 0x110, 4, 0x88,
            RecvProp(RecvProp::Element{}, "m_animOverlayAnimTime[0]", RecvKind::Time, 0x110, 4, 0x88, 56, Proxy_1405A7B90)),
        RecvProp(RecvProp::RuntimeArray{}, "m_animOverlayFadeInDuration", 0x134, 4, 0x88, 9,
            RecvProp(RecvProp::RuntimeElement{}, "m_animOverlayFadeInDuration[0]", RecvKind::Float, 0x134, 4, 0x88, 48, nullptr)),
        RecvProp(RecvProp::RuntimeArray{}, "m_animOverlayFadeOutDuration", 0x158, 4, 0x88, 9,
            RecvProp(RecvProp::RuntimeElement{}, "m_animOverlayFadeOutDuration[0]", RecvKind::Float, 0x158, 4, 0x88, 48, nullptr)),
        RecvProp(RecvProp::RuntimeArray{}, "m_overlayEventParity", 0x1411, 1, 0x0, 9,
            RecvProp(RecvProp::RuntimeElement{}, "m_overlayEventParity[0]", RecvKind::Integer, 0x1411, 1, 0x0, 0, Proxy_1405A7E00)),
        RecvProp("overlay_vars", &g_RecvTable_141F21820),
    };

    InitRecvTable_1405A7AA0(&g_RecvTable_1422E58F0, props + 1, int(sizeof(props) / sizeof(props[0]) - 1), "DT_BaseViewModel");
    return 1;
}

static FORCEINLINE void SetPlayerClassSize(void**) { g_RecvTable_141F17660.classSize = 0x41c0; }
// @decomp va=0x140652a80 symbol=ClientClassInit_140652A80 status=cleaned name=ClientClassInit<DT_Player> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_140652A80(void* instance) {
    const char* tableName = "DT_Player";
    auto entry = instance;
    SetPlayerClassSize(&entry);
    static RecvProp props[] = {
        RecvProp(RecvProp::FieldLayout13(), 1, 4294967295u, 0, 4, 0, "should_never_see_this", 0, 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout3(), 1, &g_RecvTable_141F1E050, 4294967295u, 0, 0, tableName, 10, 0, Proxy_1405A8010),
        RecvProp(RecvProp::FieldLayout5(), 1, "localdata", 4294967295u, &g_RecvTable_141F20430, 0, 0, 10, 0, Proxy_1405A8010),
        RecvProp(RecvProp::FieldLayout5(), 1, "teamshareddata", 4294967295u, &g_RecvTable_141F22440, 0, 0, 10, 0, Proxy_1405A8010),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_lastJumpPadTouched", 4294967295u, 11064, 0, 4, 0, 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_launchCount", 4294967295u, 11072, 0, 4, 0, 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout5(), 1, "pl", 4294967295u, &g_RecvTable_141F162E0, 8472, 0, 10, 0, Proxy_1405A8010),
        RecvProp(RecvProp::FieldLayout5(), 1, "m_inventory", 4294967295u, &g_RecvTable_141F19DE0, 5808, 0, 10, 0, Proxy_1405A8010),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_ammoPoolCapacity", 4294967295u, 8604, 0, 4, 0, 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout5(), 1, "m_melee", 4294967295u, &g_RecvTable_142342290, 11376, 0, 10, 0, Proxy_1405A8010),
        RecvProp(RecvProp::FieldLayout5(), 1, "m_grapple", 4294967295u, &g_RecvTable_142342810, 10096, 0, 10, 0, Proxy_1405A8010),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_grappleActive", 4294967295u, 10240, 0, 1, 0, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_platformUserId", 4294967295u, 8736, 0, 8, 0, 7, 0, nullptr),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_hardware", 4294967295u, 8729, 0, 1, 0, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_classModsActive", 4294967295u, 8752, 0, 8, 0, 7, 0, nullptr),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_passives[ 0 ]", 4294967295u, 9000, 0, 8, 0, 7, 0, nullptr),
        RecvProp(RecvProp::FieldLayout8(), 5, "m_passives", 2, 8u, 16, nullptr),
        RecvProp(RecvProp::ArrayLayout1(), 1, 4294967295u, "m_selectedOffhands", 5910, 10, Proxy_1405A8010, 0, 19, 3, 1, RecvProp(RecvProp::ElementLayout7(), 4294967295u, 1, 1, 0, "m_selectedOffhands[0]", 5910, 0, 0, 0, Proxy_1405A7E00), g_ElemNames_141315840),
        RecvProp(RecvProp::ArrayLayout1(), 1, 4294967295u, "m_selectedOffhandsPendingHybridAction", 5913, 10, Proxy_1405A8010, 0, 38, 3, 1, RecvProp(RecvProp::ElementLayout2(), 1, 0, "m_selectedOffhandsPendingHybridAction[0]", 5913, 0, 0, 0, Proxy_1405A7E00, 4294967295u, 1), g_ElemNames_141315840),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 11436, 0, 4, 0, "m_playerFlags", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_timeJetpackHeightActivateCheckPassed", 4, 12472, 9, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 988, 0, 4, 0, "m_hGroundEntity", 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 6024, 0, 4, 0, "m_titanSoul", 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 12612, 0, 4, 0, "m_petTitan", 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_lifeState", 4294967295u, 1840, 0, 1, 0, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 992, 0, 4, 0, "m_iHealth", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 1296, 0, 4, 0, "m_iMaxHealth", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9032, 0, 4, 0, "m_bleedoutState", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_damageComboLatestUpdateTime", 4, 9460, 9, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9464, 0, 4, 0, "m_damageComboStartHealth", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 152, 0, 4, 0, "m_fFlags", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout10(), 1, 4294967295u, "m_iObserverMode", 12236, 0, 4, 0, 0, 0, Proxy_1406787A0),
        RecvProp(RecvProp::FieldLayout10(), 1, 4294967295u, "m_hObserverTarget", 12240, 0, 4, 0, 0, 0, Proxy_1406787F0),
        RecvProp(RecvProp::ArrayLayout1(), 1, 4294967295u, "m_hViewModels", 10312, 10, Proxy_1405A8010, 0, 14, 3, 4, RecvProp(RecvProp::ElementLayout2(), 4, 0, "m_hViewModels[0]", 10312, 0, 0, 0, Proxy_140744890, 4294967295u, 1), g_ElemNames_141315840),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9768, 0, 4, 0, "m_playerVehicle", 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9832, 0, 4, 0, "m_entitySyncingWithMe", 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 14992, 0, 1, 0, "m_ubEFNoInterpParity", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 14996, 0, 4, 0, "m_hColorCorrectionCtrl", 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 12120, 0, 1, 0, "m_bShouldDrawPlayerWhileUsingViewEntity", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout12(), 1, "m_flMaxspeed", 4294967295u, 0, 4, 996, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout16(), 1, 4294967295u, "m_title", 15032, 0, 4, 0, 32, Proxy_14064A6C0),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 11432, 0, 1, 0, "m_useCredit", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_damageImpulseNoDecelEndTime", 4, 9756, 9, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 11440, 0, 1, 0, "m_hasMic", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 11441, 0, 1, 0, "m_inPartyChat", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout12(), 1, "m_playerMoveSpeedScale", 4294967295u, 0, 4, 11444, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_flDeathTime", 4, 12380, 9, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 12228, 0, 1, 0, "m_iSpawnParity", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout7(), 1, 4294967295u, 0, 12, "m_upDir", 9836, 2, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_lastDodgeTime", 4, 12440, 9, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 10092, 0, 1, 0, "m_wallClimbSetUp", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_wallHanging", 4294967295u, 10093, 0, 1, 0, 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9964, 0, 4, 0, "m_traversalType", 0, 2, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9960, 0, 4, 0, "m_traversalState", 0, 2, nullptr),
        RecvProp(RecvProp::FieldLayout7(), 1, 4294967295u, 0, 12, "m_traversalRefPos", 10020, 2, 2, nullptr),
        RecvProp(RecvProp::FieldLayout7(), 1, 4294967295u, 0, 12, "m_traversalForwardDir", 10008, 2, 2, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_traversalYawDelta", 4, 10064, 1, 2, nullptr),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_traversalYawPoseParameter", 4294967295u, 10068, 0, 4, 0, 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 12608, 0, 4, 0, "m_grappleHook", 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9728, 0, 4, 0, "m_autoSprintForced", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9732, 0, 1, 0, "m_fIsSprinting", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::ArrayLayout2(), "m_smartAmmoHighestLocksOnMeFractionValues", 1, 4294967295u, 15144, 10, Proxy_1405A8010, 0, 42, 4, 4, RecvProp(RecvProp::ElementLayout5(), 0, 4, "m_smartAmmoHighestLocksOnMeFractionValues[0]", 1, 15144, 0, nullptr, 4294967295u, 1), g_ElemNames_141315840),
        RecvProp(RecvProp::PlayerArray(), "m_smartAmmoHighestLocksOnMeEntities", 15160, 4, 0, 4, RecvProp(RecvProp::ElementLayout9(), "m_smartAmmoHighestLocksOnMeEntities[0]", 4, 0, 15160, 0, 0, 0, Proxy_140744890, 4294967295u, 1), PointerOps::ThroughCarry(Proxy_1405A8010)),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_smartAmmoPreviousHighestLockOnMeFractionValue", 4, 15176, 1, 0, nullptr),
        RecvProp(RecvProp::PlayerArray(), "m_statusEffectsTimedPlayerNV", 9040, 24, 0, 10, RecvProp(RecvProp::ElementLayout8(), 0, 0, 10, 0, "m_statusEffectsTimedPlayerNV", &g_RecvTable_14232DF40, 4294967295u, 1, Proxy_1405A8010), Proxy_1405A8010),
        RecvProp(RecvProp::PlayerArray(), "m_statusEffectsEndlessPlayerNV", 9280, 16, 0, 10, RecvProp(RecvProp::ElementLayout3(), "m_statusEffectsEndlessPlayerNV", &g_RecvTable_14232D9C0, 0, 0, 10, 0, 4294967295u, 1, Proxy_1405A8010), Proxy_1405A8010),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 10648, 0, 4, 0, "m_activeZipline", 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 10664, 0, 4, 0, "m_ziplineState", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_duckState", 4294967295u, 9772, 0, 4, 0, 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9776, 0, 4, 0, "m_leanState", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9781, 0, 1, 0, "m_canStand", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout7(), 1, 4294967295u, 0, 12, "m_StandHullMin", 9784, 2, 0, nullptr),
        RecvProp(RecvProp::FieldLayout7(), 1, 4294967295u, 0, 12, "m_StandHullMax", 9796, 2, 0, nullptr),
        RecvProp(RecvProp::FieldLayout7(), 1, 4294967295u, 0, 12, "m_DuckHullMin", 9808, 2, 0, nullptr),
        RecvProp(RecvProp::FieldLayout12(), 1, "m_DuckHullMax", 4294967295u, 0, 12, 9820, 2, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 12652, 0, 4, 0, "m_xp", 0, 0, nullptr),
        CountUpdatedField<12660>::Make("m_generation"),
        CountUpdatedField<12664>::Make("m_rank"),
        CountUpdatedField<12668>::Make("m_serverForceIncreasePlayerListGenerationParity"),
        RecvProp(RecvProp::FieldLayout10(), 1, 4294967295u, "m_isPlayingRanked", 12672, 0, 1, 0, 0, 0, Proxy_14064A6B0),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_skill_mu", 4, 12676, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_nextTitanRespawnAvailable", 4, 12680, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 8608, 0, 1, 0, "m_hasBadReputation", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout9(), 1, 4294967295u, 8617, 0, "m_communityName", 4, 0, 64, Proxy_1405A7E30),
        RecvProp(RecvProp::FieldLayout9(), 1, 4294967295u, 8681, 0, "m_communityClanTag", 4, 0, 16, Proxy_1405A7E30),
        RecvProp(RecvProp::FieldLayout9(), 1, 4294967295u, 8697, 0, "m_factionName", 4, 0, 16, Proxy_1405A7E30),
        RecvProp(RecvProp::FieldLayout9(), 1, 4294967295u, 8713, 0, "m_hardwareIcon", 4, 0, 16, Proxy_1405A7E30),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 8609, 0, 1, 0, "m_happyHourActive", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout4(), 1, 4294967295u, "portalnonlocaldata", 0, 0, 10, 0, Proxy_1405A8010, &g_RecvTable_141F252D0),
        RecvProp(RecvProp::PlayerArray(), "m_gestureSequences", 9468, 4, 0, 8, RecvProp(RecvProp::ElementLayout9(), "m_gestureSequences[0]", 4, 0, 9468, 0, 0, 0, nullptr, 4294967295u, 1), Proxy_1405A8010),
        RecvProp(RecvProp::PlayerArray(), "m_gestureStartTimes", 9500, 4, 0, 8, RecvProp(RecvProp::ElementLayout4(), "m_gestureStartTimes[0]", 4294967295u, 1, 0, 4, 9, 9500, 8, Proxy_1405A7B90), Proxy_1405A8010),
        RecvProp(RecvProp::PlayerArray(), "m_gestureBlendInDuration", 9532, 4, 0, 8, RecvProp(RecvProp::ElementLayout6(), "m_gestureBlendInDuration[0]", 0, 4, 1, 9532, 0, nullptr, 4294967295u, 1), Proxy_1405A8010),
        RecvProp(RecvProp::PlayerArray(), "m_gestureBlendOutDuration", 9564, 4, 0, 8, RecvProp(RecvProp::ElementLayout1(), 0, 4, 1, 9564, 4294967295u, 1, "m_gestureBlendOutDuration[0]", 0, nullptr), Proxy_1405A8010),
        RecvProp(RecvProp::PlayerArray(), "m_gestureFadeOutStartTime", 9596, 4, 0, 8, RecvProp(RecvProp::ElementLayout6(), "m_gestureFadeOutStartTime[0]", 0, 4, 9, 9596, 8, Proxy_1405A7B90, 4294967295u, 1), Proxy_1405A8010),
        RecvProp(RecvProp::PlayerArray(), "m_gestureFadeOutDuration", 9628, 4, 0, 8, RecvProp(RecvProp::ElementLayout10(), 0, 4, 1, 9628, 0, "m_gestureFadeOutDuration[0]", 4294967295u, 1, nullptr), Proxy_1405A8010),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 9660, 0, 4, 0, "m_gestureAutoKillBitfield", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout4(), 1, 4294967295u, "m_viewOffsetEntity", 10328, 0, 10, 0, Proxy_1405A8010, &g_RecvTable_141F234A0),
        RecvProp(RecvProp::FieldLayout4(), 1, 4294967295u, "m_animViewEntity", 10392, 0, 10, 0, Proxy_1405A8010, &g_RecvTable_141F22F40),
        CountUpdatedField<16056>::Make("m_pilotClassIndex"),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 16060, 0, 2, 0, "m_pilotClassActivityModifier", 0, 0, Proxy_1405A7E10),
        RecvProp(RecvProp::FieldLayout7(), 1, 4294967295u, 112, 12, "m_vecAbsOrigin", 4, 2, 48, nullptr),
        RecvProp(RecvProp::FieldLayout14(), 1, 4294967295u, 112, 1, 0, "isLocalOriginLocal", 16, 0, 48, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout4(), 1, 4294967295u, "m_currentFramePlayer", 7448, 0, 10, 0, Proxy_1405A8010, &g_RecvTable_141F27F50),
        RecvProp(RecvProp::FieldLayout4(), 1, 4294967295u, "m_Shared", 15984, 0, 10, 0, Proxy_1405A8010, &g_RecvTable_141F1B820),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 10877, 0, 1, 0, "m_isPerformingBoostAction", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout11(), 1, 4294967295u, 10660, 0, 1, 0, 0, "m_ziplineValid3pWeaponLayerAnim", 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 16444, 0, 4, 0, "m_playerScriptNetDataGlobal", 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 6273, 0, 1, 0, "m_bZooming", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_zoomToggleOnStartTime", 4, 6276, 9, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_zoomBaseFrac", 4, 6280, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_zoomBaseTime", 4, 6284, 9, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::FieldLayout15(), 1, 4294967295u, 0, 4, 6288, "m_zoomFullStartTime", 9, 8, Proxy_1405A7B90),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 3672, 0, 4, 0, "m_decalIndex", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 16456, 0, 4, 0, "m_armorType", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 16452, 0, 4, 0, "m_helmetType", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 16460, 0, 1, 0, "m_controllerModeActive", 0, 0, Proxy_1405A7E00),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 10812, 0, 4, 0, "m_ziplineGrenadeBeginStationEntity", 0, 0, Proxy_140744890),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 10816, 0, 4, 0, "m_ziplineGrenadeBeginStationAttachmentIndex", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_skydiveForwardPoseValueTarget", 4, 16488, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_skydiveSidePoseValueTarget", 4, 16500, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout2(), 1, 4294967295u, 16536, 0, 4, 0, "m_freefallState", 0, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_skydiveDiveAngle", 4, 16560, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_skydiveSpeed", 4, 16568, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_skydiveStrafeAngle", 4, 16572, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_skydivePlayerPitch", 4, 16592, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout1(), 1, 4294967295u, 0, "m_skydivePlayerYaw", 4, 16596, 1, 0, nullptr),
        RecvProp(RecvProp::FieldLayout6(), 1, "m_skydiveIsDiving", 4294967295u, 16564, 0, 1, 0, 0, 0, Proxy_1405A7E00),
    };
    static_assert(sizeof(props) / sizeof(props[0]) == 127, "Sentinel and 126 fields");
    InitRecvTable_1405A7AA0(&g_RecvTable_141F17660, props + 1, 126, tableName);
    return 1;
}
