// @decomp-flags /GA /favor:INTEL64
// Client RecvTable initialization for DT_PlayerTasklist.
#include "tier0/memalloc.h"
#include <assert.h>
#include <stddef.h>
#include <string.h>

struct CClientFloatOffset;

namespace Recv_DT_PlayerTasklist {
extern "C" void* Clear_14119FFD0(void*, int, size_t);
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
struct RecvTable
{
    byte reserved[0x4bc];
    s32 classSize;
    byte reserved4c0[0x20];
};
static_assert(sizeof(RecvTable) == 0x4e0, "Receive table size");
struct RecvProp;
using RecvVarProxyFn = void (*)();
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);
extern "C" void Client_AddCurTimeIfPositive(const CClientFloatOffset*, void*, f32*);
extern "C" void FieldOp_5A8010(void*, u64*, u64);
extern "C" void Proxy_140744890();
extern "C" void Client_CopyFieldString13(u8*, u8*, char*);
extern "C" RecvTable g_RecvTable_141F303B0;
extern "C" RecvTable g_RecvTable_142327350;
extern "C" const char* g_ElemNames_141315840[];

struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable; const char* m_pVarName; u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    s32 m_ElementStride, m_nElements; const char* m_pParentArrayPropName;
    FORCEINLINE void InitZero()
    {
        memset(this, 0, sizeof(*this));
        m_nElements = 1;
        m_ElementStride = -1;
    }

    FORCEINLINE RecvProp() { InitZero(); }

    struct TableSentinel {};
    FORCEINLINE RecvProp(TableSentinel, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem)
    {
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
    struct BaseTable {};
    FORCEINLINE RecvProp(BaseTable, s32 type, s32 off, s32 flags, s32 bits, RecvTable* tbl, const char* name, RecvVarProxyFn dtProxy, s32 stride, s32 nelem)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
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
    struct NotifyTime {};
    FORCEINLINE RecvProp(NotifyTime, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nElements = nelem;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = sz;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct CustomInteger {};
    FORCEINLINE RecvProp(CustomInteger, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nElements = nelem;
        m_pVarName = name;
        m_ElementStride = stride;
        m_Offset = off;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct StatusElement {};
    FORCEINLINE RecvProp(StatusElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_nElements = nelem;
        m_ElementStride = stride;
        m_pVarName = name;
        m_ProxyFn = proxy;
    }
    struct IntegerElement {};
    FORCEINLINE RecvProp(IntegerElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nSize = sz;
        m_pVarName = name;
        m_nExtra10 = ex10;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        m_nElements = nelem;
        m_ElementStride = stride;
    }
    struct NumericElement {};
    FORCEINLINE RecvProp(NumericElement, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem)
    {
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
    struct EntityElement {};
    FORCEINLINE RecvProp(EntityElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_pVarName = name;
        m_Offset = off;
        m_nFlags = flags;
        m_ProxyFn = proxy;
        m_RecvType = type;
        m_nBits = bits;
        m_nElements = nelem;
        m_ElementStride = stride;
    }
    struct StringProperty {};
    FORCEINLINE RecvProp(StringProperty, s32 type, s32 off, s32 flags, s32 bits, s32 strbuf, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nElements = nelem;
        m_ElementStride = stride;
        m_Offset = off;
        m_nFlags = flags;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_nStringBufSize = strbuf;
        m_ProxyFn = proxy;
    }
    struct StringPropertyNameFirst {};
    FORCEINLINE RecvProp(StringPropertyNameFirst, s32 type, s32 off, s32 flags, s32 bits, s32 strbuf, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nElements = nelem;
        m_pVarName = name;
        m_ElementStride = stride;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_nStringBufSize = strbuf;
        m_ProxyFn = proxy;
    }
    template<s32 count>
    static FORCEINLINE RecvProp MakeArr(const char* name, s32 offset, s32 flags, s32 nameLen, const RecvProp& input, RecvVarProxyFn dtProxy, const char* const* elemNames)
    {
        alignas(16) RecvProp elemProp = input;
        RecvProp p;
        p.m_pVarName = name;
        p.m_Offset = offset;
        p.m_RecvType = 10;
        p.m_DataTableProxyFn = dtProxy;
        p.m_nFlags = flags;
        struct ArrayStorage {
            RecvProp props[count];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        static_assert(count == 13, "Task list size");
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{
            RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(), RecvProp()
        }};
#ifdef _DEBUG
        assert(allocation.storage);
        assert(name && nameLen == strlen(name) + 1);
        assert(elemNames);
#endif
        RecvProp* arr = allocation.storage->props;
        auto* nameCopy = static_cast<char*>(MemAlloc(nameLen));
        strncpy(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;
        for (s64 i = 0; i < count; ++i)
        {
            const s32 elementOffset = static_cast<s32>(i) * static_cast<s32>(sizeof(s32));
            arr[i] = elemProp;
            arr[i].m_Offset = (arr[i].m_nBits & 0x10) ? (offset + elementOffset) : elementOffset;
            arr[i].m_pVarName = elemNames[i];
            arr[i].m_pParentArrayPropName = nameCopy;
        }
        IMemAlloc* m = g_pMemAlloc_14D40B538;
        if (!m)
        {
            m = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538 = m;
        }
#ifdef _DEBUG
        assert(m);
#endif
        auto* tbl = static_cast<RecvTable*>(m->AllocImpl(sizeof(RecvTable)));
#ifdef _DEBUG
        assert(tbl);
#endif
        if (tbl)
            InitRecvTable_1405A7AA0(tbl, arr, count, name);
        else
            tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};
static_assert(sizeof(RecvProp) == 0x68, "Receive property size");
static_assert(offsetof(RecvProp, m_pParentArrayPropName) == 0x60, "Receive array parent field");

} // namespace Recv_DT_PlayerTasklist
using namespace Recv_DT_PlayerTasklist;

struct PlayerTasklist {
    byte base[0xa00];
    float notifyTime;
    s32 customInt;
    s32 taskStatus[13];
    s32 taskType[13];
    s32 taskCountGoal[13];
    s32 taskCountNow[13];
    s32 taskFlags[13];
    float taskGameTimes[13];
    s32 taskInts[13];
    float taskFloats[13];
    u32 taskEnts[13];
    char taskStrings[13][0x40];
    byte reservedF1C[0x64];
};
static_assert(sizeof(PlayerTasklist) == 0xf80, "Task list class size");
static_assert(offsetof(PlayerTasklist, taskStrings) == 0xbdc, "Task string offset");

static FORCEINLINE void SetClassSize(PlayerTasklist** entry) {
    g_RecvTable_142327350.classSize = sizeof(**entry);
}

// @decomp va=0x140876170 symbol=ClientClassInit_DT_PlayerTasklist status=cleaned name=ClientClassInit<DT_PlayerTasklist> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_DT_PlayerTasklist(PlayerTasklist* instance) {
    const char* tableName = "DT_PlayerTasklist";
    auto entry = instance;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp(RecvProp::TableSentinel{}, 0, 0, 0, 4, 0, 0, "should_never_see_this", 0, -1, 1),
        RecvProp(RecvProp::BaseTable{}, 10, 0, 0, 0, &g_RecvTable_141F303B0, tableName, reinterpret_cast<RecvVarProxyFn>(FieldOp_5A8010), -1, 1),
        RecvProp(RecvProp::NotifyTime{}, 9, 0xa00, 0, 4, 8, "m_notifyTime", reinterpret_cast<RecvVarProxyFn>(Client_AddCurTimeIfPositive), -1, 1),
        RecvProp(RecvProp::CustomInteger{}, 0, 0xa04, 0, 4, 0, 0, "m_customInt", 0, -1, 1),
        RecvProp::MakeArr<13>("m_taskStatus", offsetof(PlayerTasklist, taskStatus), 0, sizeof("m_taskStatus"),
            RecvProp(RecvProp::StatusElement{}, 0, offsetof(PlayerTasklist, taskStatus), 0, 4, 0, 0, "m_taskStatus[0]", 0, -1, 1),
            reinterpret_cast<RecvVarProxyFn>(FieldOp_5A8010), g_ElemNames_141315840),
        RecvProp::MakeArr<13>("m_taskType", offsetof(PlayerTasklist, taskType), 0, sizeof("m_taskType"),
            RecvProp(RecvProp::IntegerElement{}, 0, offsetof(PlayerTasklist, taskType), 0, 4, 0, 0, "m_taskType[0]", 0, -1, 1),
            reinterpret_cast<RecvVarProxyFn>(FieldOp_5A8010), g_ElemNames_141315840),
        RecvProp::MakeArr<13>("m_taskCountGoal", offsetof(PlayerTasklist, taskCountGoal), 0, sizeof("m_taskCountGoal"),
            RecvProp(RecvProp::IntegerElement{}, 0, offsetof(PlayerTasklist, taskCountGoal), 0, 4, 0, 0, "m_taskCountGoal[0]", 0, -1, 1),
            reinterpret_cast<RecvVarProxyFn>(FieldOp_5A8010), g_ElemNames_141315840),
        RecvProp::MakeArr<13>("m_taskCountNow", offsetof(PlayerTasklist, taskCountNow), 0, sizeof("m_taskCountNow"),
            RecvProp(RecvProp::IntegerElement{}, 0, offsetof(PlayerTasklist, taskCountNow), 0, 4, 0, 0, "m_taskCountNow[0]", 0, -1, 1),
            reinterpret_cast<RecvVarProxyFn>(FieldOp_5A8010), g_ElemNames_141315840),
        RecvProp::MakeArr<13>("m_taskFlags", offsetof(PlayerTasklist, taskFlags), 0, sizeof("m_taskFlags"),
            RecvProp(RecvProp::IntegerElement{}, 0, offsetof(PlayerTasklist, taskFlags), 0, 4, 0, 0, "m_taskFlags[0]", 0, -1, 1),
            reinterpret_cast<RecvVarProxyFn>(FieldOp_5A8010), g_ElemNames_141315840),
        RecvProp::MakeArr<13>("m_taskGameTimes", offsetof(PlayerTasklist, taskGameTimes), 0, sizeof("m_taskGameTimes"),
            RecvProp(RecvProp::NumericElement{}, 9, offsetof(PlayerTasklist, taskGameTimes), 0, 4, 8, "m_taskGameTimes[0]", reinterpret_cast<RecvVarProxyFn>(Client_AddCurTimeIfPositive), -1, 1),
            reinterpret_cast<RecvVarProxyFn>(FieldOp_5A8010), g_ElemNames_141315840),
        RecvProp::MakeArr<13>("m_taskInts", offsetof(PlayerTasklist, taskInts), 0, sizeof("m_taskInts"),
            RecvProp(RecvProp::IntegerElement{}, 0, offsetof(PlayerTasklist, taskInts), 0, 4, 0, 0, "m_taskInts[0]", 0, -1, 1),
            reinterpret_cast<RecvVarProxyFn>(FieldOp_5A8010), g_ElemNames_141315840),
        RecvProp::MakeArr<13>("m_taskFloats", offsetof(PlayerTasklist, taskFloats), 0, sizeof("m_taskFloats"),
            RecvProp(RecvProp::NumericElement{}, 1, offsetof(PlayerTasklist, taskFloats), 0, 4, 0, "m_taskFloats[0]", 0, -1, 1),
            reinterpret_cast<RecvVarProxyFn>(FieldOp_5A8010), g_ElemNames_141315840),
        RecvProp::MakeArr<13>("m_taskEnts", offsetof(PlayerTasklist, taskEnts), 0, sizeof("m_taskEnts"),
            RecvProp(RecvProp::EntityElement{}, 0, offsetof(PlayerTasklist, taskEnts), 0, 4, 0, 0, "m_taskEnts[0]", Proxy_140744890, -1, 1),
            reinterpret_cast<RecvVarProxyFn>(FieldOp_5A8010), g_ElemNames_141315840),
        RecvProp(RecvProp::StringProperty{}, 4, 0xbdc, 0, 0, 0x40, "m_taskStringA", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringProperty{}, 4, 0xc1c, 0, 0, 0x40, "m_taskStringB", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringProperty{}, 4, 0xc5c, 0, 0, 0x40, "m_taskStringC", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringProperty{}, 4, 0xc9c, 0, 0, 0x40, "m_taskStringD", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringProperty{}, 4, 0xcdc, 0, 0, 0x40, "m_taskStringE", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringPropertyNameFirst{}, 4, 0xd1c, 0, 0, 0x40, "m_taskStringF", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringProperty{}, 4, 0xd5c, 0, 0, 0x40, "m_taskStringG", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringProperty{}, 4, 0xd9c, 0, 0, 0x40, "m_taskStringH", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringProperty{}, 4, 0xddc, 0, 0, 0x40, "m_taskStringI", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringProperty{}, 4, 0xe1c, 0, 0, 0x40, "m_taskStringJ", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringProperty{}, 4, 0xe5c, 0, 0, 0x40, "m_taskStringK", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringProperty{}, 4, 0xe9c, 0, 0, 0x40, "m_taskStringL", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
        RecvProp(RecvProp::StringPropertyNameFirst{}, 4, 0xedc, 0, 0, 0x40, "m_taskStringM", reinterpret_cast<RecvVarProxyFn>(Client_CopyFieldString13), -1, 1),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_142327350, props + 1, 25, tableName);
    return 1;
}
