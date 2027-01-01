// @decomp-ltcg
// @decomp-flags /favor:INTEL64
// @decomp-flags /GA
// Client RecvTable initialization for DT_SmartAmmo_WeaponData.
#include "tier0/memalloc.h"
#include <string.h>

#include <new>
#include <assert.h>

namespace Recv_DT_SmartAmmo_WeaponData {
extern "C" void* Clear_14119FFD0(void*, int, size_t);
static FORCEINLINE void* MemAlloc(size_t sz) {
    if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    assert(g_pMemAlloc_14D40B538);
    void* memory = g_pMemAlloc_14D40B538->AllocImpl(sz);
    assert(memory);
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
using TableProxyFn = void (*)(void*, void**, void*);
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);
extern "C" void Proxy_1405A7B90();

extern "C" void Proxy_140744890();
extern "C" RecvTable g_RecvTable_14233FF30;
extern "C" const char* g_ElemNames_141315840[];

struct RecvProp
{
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable; const char* m_pVarName; u8 m_pad30[0x10];
    RecvProp* m_pArrayProp;
    RecvVarProxyFn m_ProxyFn;
    TableProxyFn m_DataTableProxyFn;
    s32 m_ElementStride, m_nElements; const char* m_pParentArrayPropName;
    FORCEINLINE void InitZero() { Clear_14119FFD0(this, 0, sizeof(*this)); m_nElements = 1; m_ElementStride = -1; }
    FORCEINLINE RecvProp() { memset(this,0,sizeof(*this)); m_nElements=1; m_ElementStride=-1; }

    FORCEINLINE RecvProp(const char* name, int off, int type, int flags, int bits, RecvVarProxyFn proxy) {
        InitZero();
        m_nFlags = flags;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = type;
        m_Offset = off;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct NumericElement {};
    FORCEINLINE RecvProp(NumericElement, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy) {
        InitZero();
        m_nFlags = flags;
        m_pVarName = name;
        m_nSize = sz;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    template<s32 count>
    static FORCEINLINE RecvProp MakeArr(const char* name, s32 offset, s32 flags, s32 nameLen, const RecvProp& elemProp, TableProxyFn dtProxy, const char* const* elemNames) {
        alignas(16) RecvProp copy = elemProp;
        RecvProp p;
        p.m_nElements = 1;
        p.m_ElementStride = -1;
        p.m_pVarName = name;
        p.m_Offset = offset;
        p.m_RecvType = 10;
        p.m_DataTableProxyFn = dtProxy;
        p.m_nFlags = flags;
        assert(name && elemNames && nameLen == strlen(name) + 1);
        struct ArrayStorage { RecvProp props[count]; static void* operator new(size_t bytes) { return MemAlloc(bytes); } };
        static_assert(count == 8, "Target count");
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{ RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp() }};
        RecvProp* arr = allocation.storage->props;
        {
            char* nameCopy = static_cast<char*>(MemAlloc(nameLen));
            strncpy(nameCopy, name, nameLen);
            nameCopy[nameLen - 1] = 0;
            for (s64 i = 0; i < count; ++i) {
                arr[i] = copy;
                arr[i].m_Offset = (arr[i].m_nBits & 0x10) ? (offset + (s32)i * 4) : (s32)i * 4;
                arr[i].m_pVarName = elemNames[i];
                arr[i].m_pParentArrayPropName = nameCopy;
            }
        }
        IMemAlloc* m = g_pMemAlloc_14D40B538;
        if (!m) {
            m = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538 = m;
        }
        assert(m);
        auto* tbl = static_cast<RecvTable*>(m->AllocImpl(sizeof(RecvTable)));
        if (tbl) {
            new (tbl) RecvTable;
            InitRecvTable_1405A7AA0(tbl, arr, count, name);
        } else {
            tbl = nullptr;
        }
        p.m_pDataTable = tbl;
        return p;
    }
};
static_assert(sizeof(RecvProp) == 0x68, "Receive property size");
static_assert(offsetof(RecvProp, m_pParentArrayPropName) == 0x60, "Receive property parent offset");

} // namespace Recv_DT_SmartAmmo_WeaponData
using namespace Recv_DT_SmartAmmo_WeaponData;


struct SmartAmmoWeaponData
{
    u8 dataHeader[8];
    s32 numTargetEntities;
    u32 targetEntities[8];
    u8 targetExtra[0x60];
    u8 visiblePoints[0x20];
    float lastVisibleTimes[8];
    float lastFullLockTimes[8];
    u32 storedTargets[8];
    float lastNewTargetTime;
    s32 trackerCount;
    u32 trackerEntities[8];
    u8 trackerLocks[0x20];
    float trackerTimes[8];
    u8 trailing[0x7c];
};
static_assert(sizeof(SmartAmmoWeaponData) == 0x1f0, "SmartAmmoWeaponData size");
static_assert(offsetof(SmartAmmoWeaponData, trackerEntities) == 0x114, "Tracker array offset");
static FORCEINLINE void SetClassSize(SmartAmmoWeaponData** entry) {
    g_RecvTable_14233FF30.classSize = sizeof(**entry);
}

// The visibility and lock timestamps belong to separate arrays of target times.
template<int TimeField = 0>
static void StoreArrayBase(void*, void** out, void* value)
{
    static_assert(TimeField == 0 || TimeField == offsetof(SmartAmmoWeaponData, lastVisibleTimes)
                  || TimeField == offsetof(SmartAmmoWeaponData, lastFullLockTimes), "Target time field");
    *out = value;
}

// @decomp va=0x1409efff0 symbol=InitSmartAmmoTable status=cleaned name=ClientClassInit<DT_SmartAmmo_WeaponData> subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 InitSmartAmmoTable(SmartAmmoWeaponData* context)
{
    auto entry = context;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp("should_never_see_this", 0x0, 0, 0, 0, nullptr),
        RecvProp("numTargetEntities", 0x8, 0, 0, 0, nullptr),
        RecvProp::MakeArr<8>("targetEntities", 0xc, 0, sizeof("targetEntities"), RecvProp("targetEntities[0]", 0xc, 0, 0, 0, Proxy_140744890), &StoreArrayBase<>, g_ElemNames_141315840),
        RecvProp::MakeArr<8>("fractions", 0x8, 152, sizeof("fractions"), RecvProp(RecvProp::NumericElement{}, 1, 8, 152, 4, 48, "fractions[0]", nullptr), &StoreArrayBase<>, g_ElemNames_141315840),
        RecvProp::MakeArr<8>("visiblePoints", 0x8c, 0, sizeof("visiblePoints"), RecvProp("visiblePoints[0]", 0x8c, 0, 0, 0, nullptr), &StoreArrayBase<>, g_ElemNames_141315840),
        RecvProp::MakeArr<8>("lastVisibleTimes", 0xac, 0, sizeof("lastVisibleTimes"), RecvProp(RecvProp::NumericElement(), 9, 0xac, 0, 4, 8, "lastVisibleTimes[0]", Proxy_1405A7B90), &StoreArrayBase<offsetof(SmartAmmoWeaponData, lastVisibleTimes)>, g_ElemNames_141315840),
        RecvProp::MakeArr<8>("lastFullLockTimes", 0xcc, 0, sizeof("lastFullLockTimes"), RecvProp(RecvProp::NumericElement(), 9, 0xcc, 0, 4, 8, "lastFullLockTimes[0]", Proxy_1405A7B90), &StoreArrayBase<offsetof(SmartAmmoWeaponData, lastFullLockTimes)>, g_ElemNames_141315840),
        RecvProp::MakeArr<8>("storedTargets", 0xec, 0, sizeof("storedTargets"), RecvProp("storedTargets[0]", 0xec, 0, 0, 0, Proxy_140744890), &StoreArrayBase<>, g_ElemNames_141315840),
        RecvProp(RecvProp::NumericElement{}, 9, 0x10c, 0, 4, 8, "lastNewTargetTime", Proxy_1405A7B90),
        RecvProp("trackerCount", 0x110, 0, 0, 0, nullptr),
        RecvProp::MakeArr<8>("trackerEntities", 0x114, 0, sizeof("trackerEntities"), RecvProp("trackerEntities[0]", 0x114, 0, 0, 0, Proxy_140744890), &StoreArrayBase<>, g_ElemNames_141315840),
        RecvProp::MakeArr<8>("trackerLocks", 0x134, 0, sizeof("trackerLocks"), RecvProp("trackerLocks[0]", 0x134, 0, 0, 0, nullptr), &StoreArrayBase<>, g_ElemNames_141315840),
        RecvProp::MakeArr<8>("trackerTimes", 0x154, 0, sizeof("trackerTimes"), RecvProp(RecvProp::NumericElement(), 9, 0x154, 0, 4, 8, "trackerTimes[0]", Proxy_1405A7B90), &StoreArrayBase<>, g_ElemNames_141315840),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_14233FF30, props + 1, 12, "DT_SmartAmmo_WeaponData");
    return 1;
}
