// @decomp-flags /GA
// Client RecvTable initializer for DT_Turret.
#include "tier0/platform.h"

namespace Receive_DT_Turret
{
struct Table
{
    byte pad[0x4bc];
    int size;
};
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_1409F9160();
extern "C" Table Base_141F19DE0;
extern "C" Table Base_141F1E050;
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
        if (kind == 4)
        {
            name = label;
            offset = at;
            flags = 0;
            type = kind;
            bits = 0;
            proxy = fn;
            length = width;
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

    FORCEINLINE Prop(const char* label, Table* base, int at, bool isBase = false)
    {
        Reset();
        if (!isBase) name = label;
        table = base;
        offset = at;
        flags = 0;
        if (isBase) name = label;
        type = 10;
        bits = 0;
        tableProxy = Proxy_1405A8010;
    }
};
extern "C" void InitTable_1405A7AA0(Table*, Prop*, int, const char*);
extern "C" Table Recv_142338DF0;
}
using namespace Receive_DT_Turret;

// @decomp va=0x1409f92e0 symbol=Init_DT_Turret status=cleaned name=Init_DT_Turret subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_Turret()
{
    Recv_142338DF0.size = 0x1900;
    static Prop props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "DT_Turret", &Base_141F1E050, 0x0, true },
        { "m_settingsIndex", 0, 0x1888, 4 },
        { "m_iHealth", 0, 0x3e0, 4 },
        { "m_iMaxHealth", 0, 0x510, 4 },
        { "m_forceAimPitch", 1, 0x18ac, 4 },
        { "m_forceAimYaw", 1, 0x18b0, 4 },
        { "m_inventory", &Base_141F19DE0, 0x16b0 },
        { "m_title", 4, 0x18b4, 32, Proxy_1409F9160 },
    };
    InitTable_1405A7AA0(&Recv_142338DF0, props + 1, 8, "DT_Turret");
    return 1;
}
