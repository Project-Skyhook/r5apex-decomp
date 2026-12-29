// @decomp-flags /GA
// Client RecvTable initializer for DT_GrappleHook.
#include "tier0/platform.h"

namespace Receive_DT_GrappleHook
{
struct Table
{
    byte pad[0x4bc];
    int size;
};
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_140744890();

struct Prop
{
    int type, offset, flags, size, extra, bits;
    int length, pad;
    Table* table;
    const char* name;
    byte reserved[24];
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
extern "C" Table Recv_142338430;
}
using namespace Receive_DT_GrappleHook;

// @decomp va=0x1409d64a0 symbol=Init_DT_GrappleHook status=cleaned name=Init_DT_GrappleHook subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_GrappleHook()
{
    Recv_142338430.size = 0x1340;
    static Prop props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "m_cellX", 0, 0x48, 4, nullptr, 16 },
        { "m_cellY", 0, 0x4c, 4, nullptr, 16 },
        { "m_cellZ", 0, 0x50, 4, nullptr, 16 },
        { "m_localOrigin", 2, 0x54, 12, nullptr, 16 },
        { "m_localAngles", 2, 0x428, 12, nullptr, 1 },
        { "m_hOwnerEntity", 0, 0x43c, 4, Proxy_140744890 },
        { "moveparent", 0, 0x1c, 4, Proxy_140744890, 16 },
        { "m_parentAttachmentType", 0, 0x20, 4, nullptr, 16 },
        { "m_parentAttachmentIndex", 0, 0x7f0, 4 },
        { "m_parentAttachmentHitbox", 0, 0x7f4, 4 },
        { "m_grappleZipline", 0, 0x1300, 4, Proxy_140744890 },
        { "m_nModelIndex", 0, 0x60, 4, nullptr, 16 },
        { "m_visibilityFlags", 0, 0x3e8, 4 },
        { "m_realmsBitMask", 7, 0x9e8, 8 },
    };
    InitTable_1405A7AA0(&Recv_142338430, props + 1, 14, "DT_GrappleHook");
    return 1;
}
