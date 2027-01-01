#include <cassert>
#include <new>
#include <intrin.h>
#include <string.h>
// @decomp-flags /GA
#include "tier0/memalloc.h"

extern "C" void* Clear_14119FFD0(void*, int, size_t);


namespace ClientWaypointTable {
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

struct RecvProp {
    s32 m_RecvType, m_Offset, m_nFlags, m_nSize, m_nExtra10, m_nBits, m_nStringBufSize, m_pad1c;
    RecvTable* m_pDataTable;
    const char* m_pVarName;
    u8 m_pad30[0x10];
    RecvVarProxyFn m_pArrayProp, m_ProxyFn, m_DataTableProxyFn;
    struct ArrayInfo { s32 stride, count; } array;
    const char* m_pParentArrayPropName;

    FORCEINLINE void InitZero() {
        memset(this, 0, 0x68);
        array.count = 1;
        array.stride = -1;
    }
    FORCEINLINE RecvProp() { InitZero(); }
    FORCEINLINE RecvProp(const char* name) {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.stride = -1;
        m_nFlags = 0; m_nSize = 4; m_nExtra10 = 0;
        m_pVarName = name; m_RecvType = 0; m_Offset = 0; m_nBits = 0; m_ProxyFn = nullptr;
    }

    struct Origin {};
    FORCEINLINE RecvProp(Origin, const char* name, int offset, int type, int size, int bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        m_pVarName = name;
        array.stride = -1;
        m_nFlags = 0;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct Team {};
    FORCEINLINE RecvProp(Team, const char* name, int offset, int type, int size, int bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.stride = -1;
        m_Offset = offset;
        m_nFlags = 0;
        m_pVarName = name;
        m_nSize = size;
        m_nExtra10 = 0;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct Signifier {};
    FORCEINLINE RecvProp(Signifier, const char* name, int offset, int length, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.stride = -1;
        m_Offset = offset;
        m_nFlags = 0;
        m_pVarName = name;
        m_RecvType = 4;
        m_ProxyFn = proxy;
        m_nBits = 0;
        m_nStringBufSize = length;
    }
    struct EntityElement {};
    FORCEINLINE RecvProp(EntityElement, const char* name, int offset, int type, int size, int bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        m_pVarName = name;
        array.stride = -1;
        m_Offset = offset;
        m_nFlags = 0;
        _WriteBarrier();
        m_nSize = size;
        m_nExtra10 = 0;
        _WriteBarrier();
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct NumericElement {};
    FORCEINLINE RecvProp(NumericElement, const char* name, int offset, int type, int size, int bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nFlags = 0;
        m_pVarName = name;
        m_nSize = size;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        array.count = 1;
        array.stride = -1;
    }
    struct TimeElement {};
    FORCEINLINE RecvProp(TimeElement, const char* name, int offset, int type, int size, int bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nFlags = 0;
        m_pVarName = name;
        m_nSize = size;
        m_ProxyFn = proxy;
        m_Offset = offset;
        m_RecvType = type;
        m_nBits = bits;
        array.count = 1;
        array.stride = -1;
    }
    struct IntegerElement {};
    FORCEINLINE RecvProp(IntegerElement, const char* name, int offset, int type, int size, int bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        m_nSize = size;
        m_pVarName = name;
        m_nExtra10 = 0;
        m_Offset = offset;
        m_nFlags = 0;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
        array.count = 1;
        array.stride = -1;
    }
    FORCEINLINE RecvProp(const char* name, int offset, int type, int size, int bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.stride = -1;
        m_pVarName = name;
        m_Offset = offset;
        m_nFlags = 0;
        m_nSize = size;
        if (type == 0 || type == 7)
            m_nExtra10 = 0;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    struct Index {};
    FORCEINLINE RecvProp(Index, const char* name, int offset, int type, int size, int bits, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.stride = -1;
        m_Offset = offset;
        m_nFlags = 0;
        m_nSize = size;
        if (type == 0 || type == 7)
            m_nExtra10 = 0;
        m_pVarName = name;
        m_RecvType = type;
        m_nBits = bits;
        m_ProxyFn = proxy;
    }
    FORCEINLINE RecvProp(const char* name, int offset, int length, RecvVarProxyFn proxy)
    {
        Clear_14119FFD0(this, 0, sizeof(*this));
        array.count = 1;
        array.stride = -1;
        m_Offset = offset;
        m_nFlags = 0;
        m_pVarName = name;
        m_RecvType = 4;
        m_nBits = 0;
        m_nStringBufSize = length;
        m_ProxyFn = proxy;
    }
    template<s32 count, s32 stride>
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
        static_assert(count == 8, "Waypoint size");
        static_assert(stride % sizeof(s32) == 0, "Waypoint elements use whole words");
        struct { ArrayStorage* storage; } allocation;
        allocation.storage = new ArrayStorage{{
            RecvProp(), RecvProp(), RecvProp(), RecvProp(),
            RecvProp(), RecvProp(), RecvProp(), RecvProp()
        }};
        RecvProp* arr = allocation.storage->props;
        auto* nameCopy = static_cast<char*>(MemAlloc(nameLen));
        strncpy(nameCopy, name, nameLen);
        nameCopy[nameLen - 1] = 0;
        for (s64 i = 0; i < count; ++i)
        {
            const s32 relative = static_cast<s32>(i) * stride;
            arr[i] = elemProp;
            s32 absolute = offset + relative;
            arr[i].m_Offset = !(arr[i].m_nBits & 0x10) ? relative : absolute;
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
            InitRecvTable_1405A7AA0(tbl, arr, count, name);
        }
        else
            tbl = nullptr;
        p.m_pDataTable = tbl;
        return p;
    }
};
static_assert(sizeof(RecvProp) == 0x68, "Property size");
extern "C" void Proxy_140744890();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_1405A7E90();
extern "C" void Proxy_1405A7E30();
extern "C" void Proxy_14087BD00();
extern "C" void Proxy_1405A7B90();
extern "C" const char* g_ElemNames_141315840[];
extern "C" RecvTable g_RecvTable_142324BE0;

struct PlayerWaypoint
{
    byte entity[0xa00];
    int type;
    int bitfield;
    u32 entities[8];
    float vectors[8][3];
    float gameTimes[8];
    s32 integers[8];
    float floats[8];
    int objectivePacked;
    char groupName[32];
    int groupFlags;
    char customType[32];
    char strings[2][64];
    byte padbb0[8];
    char assets[2][128];
    byte tail[0xd00 - 0xcb8];
};
static_assert(sizeof(PlayerWaypoint) == 0xd00, "Player waypoint size");
static_assert(offsetof(PlayerWaypoint, vectors) == 0xa28, "Waypoint vector offset");
static_assert(offsetof(PlayerWaypoint, assets) == 0xbb8, "Waypoint assets offset");
static FORCEINLINE void SetClassSize(PlayerWaypoint**)
{
    g_RecvTable_142324BE0.classSize = sizeof(PlayerWaypoint);
}

// @decomp va=0x14087bec0 symbol=ClientClassInit_14087BEC0 status=cleaned name=ClientClassInit<DT_PlayerWaypoint> subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientClassInit_14087BEC0(PlayerWaypoint* instance)
{
    auto entry = instance;
    SetClassSize(&entry);

    static RecvProp props[] = {
        RecvProp("should_never_see_this"),
        RecvProp("m_cellX", 0x48, 0, 0x4, 0x10, nullptr),
        RecvProp("m_cellY", 0x4c, 0, 0x4, 0x10, nullptr),
        RecvProp("m_cellZ", 0x50, 0, 0x4, 0x10, nullptr),
        RecvProp(RecvProp::Origin{}, "m_localOrigin", 0x54, 0x2, 0xc, 0x10, nullptr),
        RecvProp(RecvProp::Team{}, "m_iTeamNum", 0x3f0, 0, 0x4, 0, nullptr),
        RecvProp("m_teamMemberIndex", 0x3f4, 0, 0x4, 0, nullptr),
        RecvProp("m_hOwnerEntity", 0x43c, 0, 0x4, 0, Proxy_140744890),
        RecvProp("moveparent", 0x1c, 0, 0x4, 0x10, Proxy_140744890),
        RecvProp("m_parentAttachmentIndex", 0x7f0, 0, 0x4, 0, nullptr),
        RecvProp("m_parentAttachmentModel", 0x7f8, 0, 0x4, 0, nullptr),
        RecvProp(RecvProp::Signifier{}, "m_iSignifierName", 0x518, 0x8, Proxy_1405A7E90),
        RecvProp("m_visibilityFlags", 0x3e8, 0, 0x4, 0, nullptr),
        RecvProp("m_networkedFlags", 0x394, 0, 0x4, 0, nullptr),
        RecvProp("m_realmsBitMask", 0x9e8, 0x7, 0x8, 0, nullptr),
        RecvProp("m_waypointType", 0xa00, 0, 0x4, 0, nullptr),
        RecvProp("m_waypointBitfield", 0xa04, 0, 0x4, 0, nullptr),
        RecvProp::MakeArr<8, 4>("m_waypointEnts", 0xa08, 0, sizeof("m_waypointEnts"), RecvProp(RecvProp::EntityElement{}, "m_waypointEnts[0]", 0xa08, 0, 4, 0, Proxy_140744890), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<8, 12>("m_waypointVectors", 0xa28, 0, sizeof("m_waypointVectors"), RecvProp(RecvProp::NumericElement{}, "m_waypointVectors[0]", 0xa28, 2, 12, 0, nullptr), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<8, 4>("m_waypointGameTimes", 0xa88, 0, sizeof("m_waypointGameTimes"), RecvProp(RecvProp::TimeElement{}, "m_waypointGameTimes[0]", 0xa88, 9, 4, 8, Proxy_1405A7B90), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<8, 4>("m_waypointInts", 0xaa8, 0, sizeof("m_waypointInts"), RecvProp(RecvProp::IntegerElement{}, "m_waypointInts[0]", 0xaa8, 0, 4, 0, nullptr), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp::MakeArr<8, 4>("m_waypointFloats", 0xac8, 0, sizeof("m_waypointFloats"), RecvProp(RecvProp::NumericElement{}, "m_waypointFloats[0]", 0xac8, 1, 4, 0, nullptr), Proxy_1405A8010, g_ElemNames_141315840),
        RecvProp(RecvProp::Index{}, "m_objectivePackedInt", 0xae8, 0, 0x4, 0, nullptr),
        RecvProp("m_waypointGroupName", 0xaec, 0x20, Proxy_1405A7E30),
        RecvProp(RecvProp::Index{}, "m_waypointGroupFlags", 0xb0c, 0, 0x4, 0, nullptr),
        RecvProp("m_waypointCustomType", 0xb10, 0x20, Proxy_1405A7E30),
        RecvProp("m_waypointStringA", 0xb30, 0x40, Proxy_14087BD00),
        RecvProp("m_waypointStringB", 0xb70, 0x40, Proxy_14087BD00),
        RecvProp("m_waypointAssetA", 0xbb8, 0x80, Proxy_14087BD00),
        RecvProp("m_waypointAssetB", 0xc38, 0x80, Proxy_14087BD00),

    };
    static_assert(sizeof(props) / sizeof(props[0]) == 30, "One sentinel and 29 properties");
    InitRecvTable_1405A7AA0(&g_RecvTable_142324BE0, props + 1, 29, "DT_PlayerWaypoint");
    return 1;
}


}
