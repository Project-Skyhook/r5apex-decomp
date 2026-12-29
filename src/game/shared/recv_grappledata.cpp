// @decomp-flags /GA
// Client RecvTable initializer for DT_GrappleData.
#include "tier0/platform.h"

namespace Receive_DT_GrappleData
{
struct Table
{
    byte pad[0x4bc];
    int size;
};
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_1405A7B90();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_140744890();

struct Prop
{
    int type, offset, flags, size, extra, bits;
    int length, pad;
    Table* table;
    const char* name;
    byte reserved[16];
    Proxy lengthProxy;
    Proxy proxy, tableProxy;
    int stride, count;
    void* owner;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, sizeof(Prop));
        count = 1;
        stride = -1;
    }

    FORCEINLINE Prop(const char* label, int kind, int at, int width, Proxy fn = nullptr, int options = 0)
    {
        Reset();
        if (kind == 5)
        {
            type = kind;
            name = label;
            count = width;
            stride = at;
            size = count * stride;
            lengthProxy = nullptr;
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

};
extern "C" void InitTable_1405A7AA0(Table*, Prop*, int, const char*);
extern "C" Table Recv_142342810;
}
using namespace Receive_DT_GrappleData;

// @decomp va=0x1409cfa40 symbol=Init_DT_GrappleData status=cleaned name=Init_DT_GrappleData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_GrappleData()
{
    Recv_142342810.size = 0x90;
    static Prop props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "m_grappleVel", 2, 0x8, 12 },
        { "m_grapplePoints[0]", 2, 0x14, 12 },
        { "m_grapplePoints", 5, 12, 4 },
        { "m_grapplePointCount", 0, 0x44, 4 },
        { "m_grappleAttached", 0, 0x48, 1, Proxy_1405A7E00 },
        { "m_grapplePulling", 0, 0x49, 1, Proxy_1405A7E00 },
        { "m_grappleSwinging", 0, 0x4a, 1, Proxy_1405A7E00 },
        { "m_grappleRetracting", 0, 0x4b, 1, Proxy_1405A7E00 },
        { "m_grappleForcedRetracting", 0, 0x4c, 1, Proxy_1405A7E00 },
        { "m_grappleGracePeriodFinished", 0, 0x4d, 1, Proxy_1405A7E00 },
        { "m_grappleUsedPower", 1, 0x50, 4 },
        { "m_grappleActivateTime", 9, 0x54, 4, Proxy_1405A7B90, 8 },
        { "m_grapplePullTime", 9, 0x58, 4, Proxy_1405A7B90, 8 },
        { "m_grappleAttachTime", 9, 0x5c, 4, Proxy_1405A7B90, 8 },
        { "m_grappleDetachTime", 9, 0x60, 4, Proxy_1405A7B90, 8 },
        { "m_grappleMeleeTarget", 0, 0x64, 4, Proxy_140744890 },
        { "m_grappleAutoAimTarget", 0, 0x68, 4, Proxy_140744890 },
        { "m_grappleHasGoodVelocity", 0, 0x6c, 1, Proxy_1405A7E00 },
        { "m_grappleLastGoodVelocityTime", 9, 0x70, 4, Proxy_1405A7B90, 8 },
        { "m_grappleSwingDetachLowSpeed", 1, 0x74, 4 },
        { "m_grappleSwingHoldTime", 9, 0x78, 4, Proxy_1405A7B90, 8 },
    };
    InitTable_1405A7AA0(&Recv_142342810, props + 1, 21, "DT_GrappleData");
    return 1;
}
