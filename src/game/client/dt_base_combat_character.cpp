#include <new>
// @decomp-flags /GA
// Client RecvTable initialization for DT_BaseCombatCharacter.
#include "tier0/memalloc.h"
#include <string.h>
#include <assert.h>

namespace Recv_DT_BaseCombatCharacter {
extern "C" void* Clear_14119FFD0(void*, int, size_t);
// Registration runs before any fatal allocation reporting.
static FORCEINLINE void* MemAlloc(size_t sz) {
    if (!g_pMemAlloc_14D40B538) g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    void* memory = g_pMemAlloc_14D40B538->AllocImpl(sz);
#if defined(_DEBUG)
    assert(memory);
#endif
    return memory;
}
struct RecvTable { byte pad[0x4bc]; s32 classSize; byte tail[0x20]; };
struct RecvProp;
using RecvVarProxyFn = void (*)();
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, RecvProp*, s32, const char*);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E30();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_14060A370();
extern "C" void Proxy_140744890();
extern "C" RecvTable g_RecvTable_141F13BE0;
extern "C" RecvTable g_RecvTable_141F140C0;
extern "C" RecvTable g_RecvTable_141F1E050;
extern "C" RecvTable g_RecvTable_14231F350;
extern "C" const char* g_ElemNames_141315840[];

struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable; const char* m_pVarName; u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    s32 m_ElementStride, m_nElements; const char* m_pParentArrayPropName;
    FORCEINLINE RecvProp() {
        memset(this, 0, sizeof(*this));
        m_nElements = 1;
        m_ElementStride = -1;
    }

    struct TableSentinel {};
    FORCEINLINE RecvProp(TableSentinel, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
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
        Clear_14119FFD0(this, 0, 0x68);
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
    struct LocalDataTable {};
    FORCEINLINE RecvProp(LocalDataTable, s32 type, s32 off, s32 flags, s32 bits, RecvTable* tbl, const char* name, RecvVarProxyFn dtProxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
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
    struct SelectedWeaponElement {};
    FORCEINLINE RecvProp(SelectedWeaponElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_nElements = nelem;
        m_ElementStride = stride;
    }

    struct PrimaryWeaponElement {};
    FORCEINLINE RecvProp(PrimaryWeaponElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_nElements = nelem;
        m_ElementStride = stride;
    }

    struct OffhandElement {};
    FORCEINLINE RecvProp(OffhandElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_nElements = nelem;
        m_ElementStride = stride;
    }

    struct IntegerProperty {};
    FORCEINLINE RecvProp(IntegerProperty, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = nelem;
        m_ElementStride = stride;
        m_Offset = off;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct SwitchedWeaponElement {};
    FORCEINLINE RecvProp(SwitchedWeaponElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_nFlags = flags;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_nElements = nelem;
        m_ElementStride = stride;
    }

    struct VisibilityElement {};
    FORCEINLINE RecvProp(VisibilityElement, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_pVarName = name;
        m_ProxyFn = proxy;
        m_nFlags = flags;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_nElements = nelem;
        m_ElementStride = stride;
    }

    struct NumericProperty {};
    FORCEINLINE RecvProp(NumericProperty, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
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
    struct NamedInteger {};
    FORCEINLINE RecvProp(NamedInteger, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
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
    struct WeaponHandle {};
    FORCEINLINE RecvProp(WeaponHandle, s32 type, s32 off, s32 flags, s32 sz, s32 ex10, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = nelem;
        m_ElementStride = stride;
        m_pVarName = name;
        m_Offset = off;
        m_nFlags = flags;
        m_nSize = sz;
        m_nExtra10 = ex10;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct NamedNumeric {};
    FORCEINLINE RecvProp(NamedNumeric, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = nelem;
        m_pVarName = name;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = sz;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct MinimapTable {};
    FORCEINLINE RecvProp(MinimapTable, s32 type, s32 off, s32 flags, s32 bits, RecvTable* tbl, const char* name, RecvVarProxyFn dtProxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = nelem;
        m_ElementStride = stride;
        m_pVarName = name;
        m_Offset = off;
        m_nFlags = flags;
        m_RecvType = type;
        m_nBits = bits;
        m_DataTableProxyFn = dtProxy;
        m_pDataTable = tbl;
    }
    struct VectorComponent {};
    FORCEINLINE RecvProp(VectorComponent, s32 type, s32 off, s32 flags, s32 sz, s32 bits, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = nelem;
        m_ElementStride = stride;
        m_nFlags = flags;
        m_nSize = sz;
        m_pVarName = name;
        m_Offset = off;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct StringProperty {};
    FORCEINLINE RecvProp(StringProperty, s32 type, s32 off, s32 flags, s32 bits, s32 strbuf, const char* name, RecvVarProxyFn proxy, s32 stride, s32 nelem) {
        Clear_14119FFD0(this, 0, 0x68);
        m_nElements = nelem;
        m_pVarName = name;
        m_ElementStride = stride;
        m_Offset = off;
        m_nFlags = flags;
        m_ProxyFn = proxy;
        m_RecvType = type;
        m_nBits = bits;
        m_nStringBufSize = strbuf;
    }
    template<s32 count, s32 stride>
    static FORCEINLINE RecvProp MakeArray(const char* name, s32 offset, s32 flags, s32 nameLen, const RecvProp& elemProp, RecvVarProxyFn dtProxy, const char* const* elemNames) {
        alignas(16) RecvProp element = elemProp;
        RecvProp p;

        p.m_pVarName = name;
        p.m_Offset = offset;
        p.m_RecvType = 10;
        p.m_DataTableProxyFn = dtProxy;
        p.m_nFlags = flags;
        static_assert(count == 2, "Two weapon entries per array");
        struct ArrayStorage {
            RecvProp props[count];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        struct Allocation { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{ RecvProp(), RecvProp() }};
        RecvProp* arr = allocation.storage->props;
        char* nameCopy = static_cast<char*>(MemAlloc(nameLen));
        strncpy(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;
        for (s64 i = 0; i < count; ++i) {
            arr[i] = element;
            arr[i].m_Offset = (arr[i].m_nBits & 0x10) ? (offset + (s32)i * stride) : (s32)i * stride;
            arr[i].m_pVarName = elemNames[i];
            arr[i].m_pParentArrayPropName = nameCopy;
        }
        IMemAlloc* m = g_pMemAlloc_14D40B538;
        if (!m) { m = CreateGlobalMemAlloc_140462930(); g_pMemAlloc_14D40B538 = m; }
        RecvTable* tbl = static_cast<RecvTable*>(m->AllocImpl(sizeof(RecvTable)));
        if (tbl) InitRecvTable_1405A7AA0(tbl, arr, count, name); else tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};
static_assert(sizeof(RecvProp) == 0x68, "Receive property size");
static_assert(offsetof(RecvProp, m_pParentArrayPropName) == 0x60, "Parent array name offset");
static_assert(sizeof(RecvTable) == 0x4e0, "Receive table size");
} // namespace Recv_DT_BaseCombatCharacter
using namespace Recv_DT_BaseCombatCharacter;

struct BaseCombatCharacter;
static FORCEINLINE void SetClassSize(BaseCombatCharacter**)
{
    g_RecvTable_141F1E050.classSize = 0x1880;
}

// @decomp va=0x140602b00 symbol=ClientClassInit_DT_BaseCombatCharacter status=cleaned name=ClientClassInit<DT_BaseCombatCharacter> subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ClientClassInit_DT_BaseCombatCharacter(BaseCombatCharacter* instance)
{
    auto entry = instance;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp(RecvProp::TableSentinel(), 0, 0, 0, 4, 0, 0, "should_never_see_this", 0, -1, 1),
        RecvProp(RecvProp::BaseTable(), 10, 0, 0, 0, &g_RecvTable_141F13BE0, "DT_BaseCombatCharacter", Proxy_1405A8010, -1, 1),
        RecvProp(RecvProp::LocalDataTable(), 10, 0, 0, 0, &g_RecvTable_141F140C0, "bcc_localdata", Proxy_1405A8010, -1, 1),
        RecvProp::MakeArray<2, 1>("m_selectedWeapons", 0x1700, 0, sizeof("m_selectedWeapons"), RecvProp(RecvProp::SelectedWeaponElement(), 0, 0x1700, 0, 1, 0, 0, "m_selectedWeapons[0]", Proxy_1405A7E00, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArray<2, 4>("m_latestPrimaryWeapons", 0x1704, 0, sizeof("m_latestPrimaryWeapons"), RecvProp(RecvProp::PrimaryWeaponElement(), 0, 0x1704, 0, 4, 0, 0, "m_latestPrimaryWeapons[0]", Proxy_140744890, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArray<2, 4>("m_latestPrimaryWeaponsIndexZeroOrOne", 0x170c, 0, sizeof("m_latestPrimaryWeaponsIndexZeroOrOne"), RecvProp(RecvProp::PrimaryWeaponElement(), 0, 0x170c, 0, 4, 0, 0, "m_latestPrimaryWeaponsIndexZeroOrOne[0]", Proxy_140744890, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArray<2, 1>("m_latestNonOffhandWeapons", 0x1714, 0, sizeof("m_latestNonOffhandWeapons"), RecvProp(RecvProp::OffhandElement(), 0, 0x1714, 0, 1, 0, 0, "m_latestNonOffhandWeapons[0]", Proxy_1405A7E00, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::IntegerProperty(), 0, 0x171c, 0, 1, 0, 0, "m_lastCycleSlot", Proxy_1405A7E00, -1, 1),
        RecvProp::MakeArray<2, 4>("m_weaponGettingSwitchedOut", 8, 0x90, sizeof("m_weaponGettingSwitchedOut"), RecvProp(RecvProp::SwitchedWeaponElement(), 0, 8, 0x90, 4, 0, 0x30, "m_weaponGettingSwitchedOut[0]", Proxy_140744890, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArray<2, 1>("m_showActiveWeapon3p", 0x10, 0x90, sizeof("m_showActiveWeapon3p"), RecvProp(RecvProp::VisibilityElement(), 0, 0x10, 0x90, 1, 0, 0x30, "m_showActiveWeapon3p[0]", Proxy_1405A7E00, -1, 1), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::IntegerProperty(), 0, 0x1764, 0, 4, 0, 0, "m_contextAction", 0, -1, 1),
        RecvProp(RecvProp::IntegerProperty(), 0, 0x1724, 0, 4, 0, 0, "m_weaponPermission", 0, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 9, 0x1728, 0, 4, 8, "m_weaponDelayEnableTime", Proxy_1405A7B90, -1, 1),
        RecvProp(RecvProp::IntegerProperty(), 0, 0x172c, 0, 1, 0, 0, "m_weaponDisabledInScript", Proxy_1405A7E00, -1, 1),
        RecvProp(RecvProp::IntegerProperty(), 0, 0x1751, 0, 1, 0, 0, "m_weaponDisabledFlags", Proxy_1405A7E00, -1, 1),
        RecvProp(RecvProp::NamedInteger(), 0, 0x1752, 0, 1, 0, 0, "m_hudInfo_visibilityTestAlwaysPasses", Proxy_1405A7E00, -1, 1),
        RecvProp(RecvProp::IntegerProperty(), 0, 0x394, 0, 4, 0, 0, "m_networkedFlags", 0, -1, 1),
        RecvProp(RecvProp::IntegerProperty(), 0, 0x958, 0, 4, 0, 0, "m_nameVisibilityFlags", 0, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 9, 0x1684, 0, 4, 8, "m_lastFiredTime", Proxy_1405A7B90, -1, 1),
        RecvProp(RecvProp::WeaponHandle(), 0, 0x1688, 0, 4, 0, 0, "m_lastFiredWeapon", Proxy_140744890, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 9, 0x168c, 0, 4, 8, "m_raiseFromMeleeEndTime", Proxy_1405A7B90, -1, 1),
        RecvProp(RecvProp::NamedInteger(), 0, 0x1690, 0, 4, 0, 0, "m_sharedEnergyCount", 0, -1, 1),
        RecvProp(RecvProp::IntegerProperty(), 0, 0x1694, 0, 4, 0, 0, "m_sharedEnergyTotal", 0, -1, 1),
        RecvProp(RecvProp::IntegerProperty(), 0, 0x1698, 0, 4, 0, 0, "m_sharedEnergyLockoutThreshold", 0, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 9, 0x169c, 0, 4, 8, "m_lastSharedEnergyRegenTime", Proxy_1405A7B90, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 9, 0x16a0, 0, 4, 8, "m_sharedEnergyRegenRate", Proxy_1405A7B90, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 1, 0x16a4, 0, 4, 0, "m_sharedEnergyRegenDelay", 0, -1, 1),
        RecvProp(RecvProp::NamedNumeric(), 9, 0x16a8, 0, 4, 8, "m_lastSharedEnergyTakeTime", Proxy_1405A7B90, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 9, 0x1790, 0, 4, 8, "m_phaseShiftTimeStart", Proxy_1405A7B90, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 9, 0x1794, 0, 4, 8, "m_phaseShiftTimeEnd", Proxy_1405A7B90, -1, 1),
        RecvProp(RecvProp::MinimapTable(), 10, 0x908, 0, 0, &g_RecvTable_14231F350, "m_minimapData", Proxy_1405A8010, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 1, 0x19c, 0, 4, 8, "m_cloakEndTime", Proxy_14060A370, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 9, 0x1a0, 0, 4, 8, "m_cloakFadeInEndTime", Proxy_1405A7B90, -1, 1),
        RecvProp(RecvProp::NamedNumeric(), 1, 0x1a4, 0, 4, 8, "m_cloakFadeOutStartTime", Proxy_14060A370, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 1, 0x1a8, 0, 4, 0, "m_cloakFadeInDuration", 0, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 1, 0x1ac, 0, 4, 0, "m_cloakFlickerAmount", 0, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 9, 0x1b0, 0, 4, 8, "m_cloakFlickerEndTime", Proxy_1405A7B90, -1, 1),
        RecvProp(RecvProp::VectorComponent(), 2, 0x410, 0, 12, 0, "m_deathVelocity", 0, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 1, 0x34, 0, 4, 0x10, "m_vecViewOffset.x", 0, -1, 1),
        RecvProp(RecvProp::VectorComponent(), 1, 0x38, 0, 4, 0x10, "m_vecViewOffset.y", 0, -1, 1),
        RecvProp(RecvProp::NumericProperty(), 1, 0x3c, 0, 4, 0x10, "m_vecViewOffset.z", 0, -1, 1),
        RecvProp(RecvProp::StringProperty(), 4, 0x17e4, 0, 0, 0x40, "m_targetInfoIconName", Proxy_1405A7E30, -1, 1),
    };
    InitRecvTable_1405A7AA0(&g_RecvTable_141F1E050, props + 1, 41, "DT_BaseCombatCharacter");
    return 1;
}
