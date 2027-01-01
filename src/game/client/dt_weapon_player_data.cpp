#include "tier0/pointer_bits.h"
#include "tier0/memalloc.h"
#include <cassert>
#include <new>
// @decomp-flags /GA
#include "tier0/platform.h"
#include <string.h>

extern "C" void* Clear_14119FFD0(void*, int, size_t);

namespace RecvWeaponPlayerData
{
// During registration the engine allocator either returns memory or enters
// fatal allocation reporting. Recursive calls during fatal reporting are excluded.
static FORCEINLINE void* MemAlloc(size_t sz)
{
    IMemAlloc* allocator = MemAlloc_Get();
    assert(allocator);
    void* memory = allocator->AllocImpl(sz);
    assert(memory);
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
    struct ArrayInfo { s32 step, count; } array;
    const char* m_pParentArrayPropName;

    FORCEINLINE void InitZero()
    {
        Clear_14119FFD0(this, 0, 0x68);
        array.count = 1;
        array.step = -1;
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
        array.count = 1;
        array.step = -1;
        m_nFlags = 0;
        m_Offset = offset;
        m_nSize = 4;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = 0;
        m_nBits = 0;
        m_ProxyFn = proxy;
    }

    struct TBoolElement {};
    FORCEINLINE RecvProp(TBoolElement, const char* name, s32 offset, RecvVarProxyFn proxy)
    {
        memset(this, 0, sizeof(*this));
        m_nSize = 1;
        m_nExtra10 = 0;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = 0;
        m_RecvType = 0;
        m_nBits = 0;
        m_ProxyFn = proxy;
        array.count = 1;
        array.step = -1;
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

    template <int N, int Stride>
    static FORCEINLINE RecvProp MakeArr(const char* name, s32 offset, s32 nameLen, const RecvProp& elemProp, RecvVarProxyFn dtProxy, const char* const* elemNames) {
        alignas(16) RecvProp tmp = elemProp;
        RecvProp p;
        p.array.count = 1;
        p.array.step = -1;
        p.m_pVarName = name;
        p.m_Offset = offset;
        p.m_RecvType = 10;
        p.m_DataTableProxyFn = dtProxy;
        p.m_nFlags = 0;
        struct ArrayStorage
        {
            RecvProp props[N];
            static void* operator new(size_t bytes) { return MemAlloc(bytes); }
        };
        static_assert(N == 8, "Realtime command array size");
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{ RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp(), RecvProp() }};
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
        if (!m)
        {
            m = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538 = m;
        }
        assert(m);
        auto* tbl = static_cast<RecvTable*>(m->AllocImpl(sizeof(RecvTable)));
        assert(tbl);
        if (tbl)
        {
            new (tbl) RecvTable;
            InitRecvTable_1405A7AA0(tbl, arr, N, name);
        }
        else
            tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};

static_assert(sizeof(RecvProp) == 0x68, "Receive property size");

extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140744890();
extern "C" const char* g_ElemNames_141315840[];
extern "C" RecvTable g_RecvTable_142346160;
} // namespace RecvWeaponPlayerData

using namespace RecvWeaponPlayerData;

struct WeaponPlayerData
{
    byte initialFields[0x4b];
    byte realtimeModCmds[8];
    byte realtimeModCmdHead;
    byte realtimeModCmdCount;
    byte remainingFields[0xe0 - 0x55];
};
static_assert(sizeof(WeaponPlayerData) == 0xe0, "Weapon player data layout");

static FORCEINLINE void SetClassSize(WeaponPlayerData**)
{
    g_RecvTable_142346160.classSize = sizeof(WeaponPlayerData);
}

// @decomp va=0x140a26650 symbol=RecvTableInit_DT_WeaponPlayerData status=cleaned name=RecvTableInit_DT_WeaponPlayerData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 RecvTableInit_DT_WeaponPlayerData(WeaponPlayerData* instance)
{
    auto entry = instance;
    SetClassSize(&entry);
    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp(RecvProp::TFloat(), "m_moveSpread", 0x08),
        RecvProp(RecvProp::TTime(),  "m_spreadStartTime", 0x0c, Proxy_1405A7B90),
        RecvProp(RecvProp::TFloat(), "m_spreadStartFracHip", 0x10),
        RecvProp(RecvProp::TFloat(), "m_spreadStartFracADS", 0x14),
        RecvProp(RecvProp::TFloat(), "m_kickSpreadHipfire", 0x18),
        RecvProp(RecvProp::TFloat(), "m_kickSpreadADS", 0x1c),
        RecvProp(RecvProp::TTime(),  "m_kickTime", 0x20, Proxy_1405A7B90),
        RecvProp(RecvProp::TFloat(), "m_kickScaleBasePitch", 0x24),
        RecvProp(RecvProp::TFloat(), "m_kickScaleBaseYaw", 0x28),
        RecvProp(RecvProp::TFloat(), "m_kickPatternScaleBase", 0x2c),
        RecvProp(RecvProp::TTime(),  "m_kickSpringHeatBaseTime", 0x30, Proxy_1405A7B90),
        RecvProp(RecvProp::TFloat(), "m_kickSpringHeatBaseValue", 0x34),
        RecvProp(RecvProp::TTime(),  "m_semiAutoTriggerHoldTime", 0x38, Proxy_1405A7B90),
        RecvProp(RecvProp::TBool(),  "m_semiAutoTriggerDown", 0x3c, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_pendingTriggerPull", 0x3d, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_semiAutoNeedsRechamber", 0x3e, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_pendingReloadAttempt", 0x3f, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_offhandHybridNormalMode", 0x40, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_pendingoffhandHybridToss", 0x41, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_fastHolster", 0x42, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_didFirstDeploy", 0x43, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_shouldCatch", 0x44, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_clipModelIsHidden", 0x45, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_segmentedReloadEndSeqRequired", 0x46, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_reloadStartedEmpty", 0x47, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_segmentedAnimStartedOneHanded", 0x48, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_segmentedReloadCanRestartLoop", 0x49, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_segmentedReloadLoopFireLocked", 0x4a, Proxy_1405A7E00),
        RecvProp::MakeArr<8, 1>("m_realtimeModCmds", 0x4b, sizeof("m_realtimeModCmds"), RecvProp(RecvProp::TBoolElement(), "m_realtimeModCmds[0]", 0x4b, Proxy_1405A7E00), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::TBool(),  "m_realtimeModCmdHead", 0x53, Proxy_1405A7E00),
        RecvProp(RecvProp::TBool(),  "m_realtimeModCmdCount", 0x54, Proxy_1405A7E00),
        RecvProp(RecvProp::TInt(),   "m_customActivityAttachedModelIndex", 0x58),
        RecvProp(RecvProp::TInt(),   "m_customActivityAttachedModelAttachmentIndex", 0x5c),
        RecvProp(RecvProp::TTime(),  "m_fireRateLerp_startTime", 0x60, Proxy_1405A7B90),
        RecvProp(RecvProp::TFloat(), "m_fireRateLerp_startFraction", 0x64),
        RecvProp(RecvProp::TTime(),  "m_fireRateLerp_stopTime", 0x68, Proxy_1405A7B90),
        RecvProp(RecvProp::TFloat(), "m_fireRateLerp_stopFraction", 0x6c),
        RecvProp(RecvProp::TInt(),   "m_chargeAnimIndex", 0x70),
        RecvProp(RecvProp::TInt(),   "m_chargeAnimIndexOld", 0x74),
        RecvProp(RecvProp::TInt(),   "m_proScreen_owner", 0x78, Proxy_140744890),
        RecvProp(RecvProp::TInt(),   "m_proScreen_int0", 0x7c),
        RecvProp(RecvProp::TInt(),   "m_proScreen_int1", 0x80),
        RecvProp(RecvProp::TInt(),   "m_proScreen_int2", 0x84),
        RecvProp(RecvProp::TFloat(), "m_proScreen_float0", 0x88),
        RecvProp(RecvProp::TFloat(), "m_proScreen_float1", 0x8c),
        RecvProp(RecvProp::TFloat(), "m_proScreen_float2", 0x90),
        RecvProp(RecvProp::TInt(),   "m_reloadMilestone", 0x94),
        RecvProp(RecvProp::TInt(),   "m_rechamberMilestone", 0x98),
        RecvProp(RecvProp::TInt(),   "m_cooldownMilestone", 0x9c),
        RecvProp(RecvProp::TTime(),  "m_fullReloadStartTime", 0xa0, Proxy_1405A7B90),
        RecvProp(RecvProp::TTime(),  "m_scriptTime0", 0xa4, Proxy_1405A7B90),
        RecvProp(RecvProp::TInt(),   "m_scriptFlags0", 0xa8),
        RecvProp(RecvProp::TInt(),   "m_scriptInt0", 0xac),
        RecvProp(RecvProp::TFloat(), "m_curZoomFOV", 0xb0),
        RecvProp(RecvProp::TFloat(), "m_targetZoomFOV", 0xb4),
        RecvProp(RecvProp::TFloat(), "m_zoomFOVLerpTime", 0xb8),
        RecvProp(RecvProp::TTime(),  "m_zoomFOVLerpEndTime", 0xbc, Proxy_1405A7B90),
        RecvProp(RecvProp::TTime(),  "m_latestDryfireTime", 0xc0, Proxy_1405A7B90),
        RecvProp(RecvProp::TTime(),  "m_requestedAttackEndTime", 0xc4, Proxy_1405A7B90),
        RecvProp(RecvProp::TInt(),   "m_currentAltFireAnimIndex", 0xc8),
        RecvProp(RecvProp::TInt(),   "m_legendaryModelIndex", 0xcc),
        RecvProp(RecvProp::TInt(),   "m_charmModelIndex", 0xd0),
        RecvProp(RecvProp::TInt(),   "m_charmAttachment", 0xd4),
        RecvProp(RecvProp::TInt(),   "m_charmScriptIndex", 0xd8),
    };
    static_assert(sizeof(props) / sizeof(props[0]) == 65, "One sentinel and 64 properties");
    InitRecvTable_1405A7AA0(&g_RecvTable_142346160, props + 1, 64, PointerOps::ThroughCarry(static_cast<const char*>("DT_WeaponPlayerData")));
    return 1;
}
