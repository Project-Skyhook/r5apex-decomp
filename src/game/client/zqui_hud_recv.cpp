// Client network: RecvTable initialization for DT_PortalPointPush and DT_InfoPlacementHelper.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace HudRecv
{
struct RecvTable
{
    byte pad[0x4bc];
    int m_nClassSize;
};

using RecvVarProxyFn = void (*)();

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void InitRecvTable_1405A7AA0(RecvTable*, struct RecvProp*, int, const char*);

extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_140744890();
extern "C" RecvTable Base_141F303B0;
extern "C" RecvTable Recv_142334260;
extern "C" RecvTable Recv_142333D40;

struct RecvProp
{
    int type, offset, flags, size, extra, bits;
    int length, pad;
    RecvTable* table;
    const char* name;
    byte reserved[24];
    RecvVarProxyFn proxy, tableProxy;
    int stride, count;
    void* owner;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, sizeof(RecvProp));
        count = 1;
        stride = -1;
    }

    FORCEINLINE RecvProp(const char* label, int kind, int at, int width, RecvVarProxyFn fn = nullptr, int options = 0)
    {
        Reset();
        if (kind == 4)
        {
            flags = 0;
            offset = at;
            type = kind;
            name = label;
            bits = 0;
            length = options;
            proxy = fn;
            return;
        }
        if (!at)
        {
            flags = 0;
            size = width;
            name = label;
            type = kind;
            offset = at;
            extra = 0;
            bits = 0;
            proxy = fn;
            return;
        }
        name = label;
        if (!kind || kind == 7)
        {
            flags = 0;
            extra = 0;
            size = width;
            name = label;
            offset = at;
            type = kind;
        }
        else
        {
            flags = 0;
            size = width;
            name = label;
            offset = at;
            type = kind;
        }
        bits = options;
        proxy = fn;
    }

    FORCEINLINE RecvProp(const char* label, RecvTable* base, int at, bool isBase = false, RecvVarProxyFn fn = Proxy_1405A8010)
    {
        Reset();
        if (!isBase)
        {
            tableProxy = fn;
            table = base;
            offset = at;
            flags = 0;
            name = label;
            type = 10;
            bits = 0;
            return;
        }
        table = base;
        offset = at;
        flags = 0;
        name = label;
        type = 10;
        bits = 0;
        tableProxy = fn;
    }
};
}
using namespace HudRecv;


// @decomp va=0x140951950 symbol=Init_DT_PortalPointPush status=cleaned name=ClientClassInit<DT_PortalPointPush> subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Init_DT_PortalPointPush()
{
    Recv_142334260.m_nClassSize = 0xa40;
    static RecvProp props[] = {
        { "should_never_see_this", 0, 0, 4 },
        { "DT_PortalPointPush", &Base_141F303B0, 0, true },
        { "m_bEnabled", 0, 0xa00, 1, Proxy_1405A7E00 },
        { "m_flMagnitude", 1, 0xa04, 4 },
        { "m_flRadius", 1, 0xa08, 4 },
        { "m_flInnerRadius", 1, 0xa0c, 4 },
        { "m_flConeOfInfluence", 1, 0xa10, 4 },
    };
    InitRecvTable_1405A7AA0(&Recv_142334260, props + 1, 6, "DT_PortalPointPush");
    return 1;
}

// @decomp va=0x140951260 symbol=Init_DT_InfoPlacementHelper status=cleaned name=ClientClassInit<DT_InfoPlacementHelper> subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int Init_DT_InfoPlacementHelper()
{
    Recv_142333D40.m_nClassSize = 0xa40;
    static RecvProp props[] = {
        { "should_never_see_this", 0, 0, 4 },
        { "m_localOrigin", 2, 4, 12, nullptr, 16 },
        { "m_localAngles", 2, 0x428, 12, nullptr, 2 },
        { "moveparent", 0, 0x1c, 4, Proxy_140744890, 16 },
        { "m_parentAttachmentType", 0, 0x7ec, 4 },
        { "m_parentAttachmentIndex", 0, 0x7f0, 4 },
        { "m_parentAttachmentHitbox", 0, 0x7f4, 4 },
        { "m_parentAttachmentModel", 0, 0x7f8, 4 },
    };
    InitRecvTable_1405A7AA0(&Recv_142333D40, props + 1, 7, "DT_InfoPlacementHelper");
    return 1;
}
