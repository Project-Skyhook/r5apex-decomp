// @decomp-flags /GA
// Client RecvTable initializer for DT_VortexSphere.
#include "tier0/platform.h"

namespace Receive_DT_VortexSphere
{
struct Table
{
    byte pad[0x4bc];
    int size;
};
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_1405A8010();
extern "C" void Proxy_1405A7E00();
extern "C" void Proxy_1405A7E90();
extern "C" void Proxy_140744890();
extern "C" Table Base_141F303B0;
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
            proxy = fn;
            offset = at;
            flags = 0;
            type = kind;
            bits = 0;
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

    FORCEINLINE Prop(const char* label, Table* base, int at)
    {
        Reset();
        tableProxy = Proxy_1405A8010;
        table = base;
        offset = at;
        flags = 0;
        name = label;
        type = 10;
        bits = 0;
    }
};
extern "C" void InitTable_1405A7AA0(Table*, Prop*, int, const char*);
extern "C" Table Recv_1423392D0;
}
using namespace Receive_DT_VortexSphere;

// @decomp va=0x1409fa8a0 symbol=Init_DT_VortexSphere status=cleaned name=Init_DT_VortexSphere subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_VortexSphere()
{
    Recv_1423392D0.size = 0xa80;
    static Prop props[] = {
        { "should_never_see_this", 0, 0x0, 4 },
        { "DT_VortexSphere", &Base_141F303B0, 0x0 },
        { "m_spawnflags", 0, 0x94, 4 },
        { "m_enabled", 0, 0xa00, 1, Proxy_1405A7E00 },
        { "m_radius", 1, 0xa04, 4 },
        { "m_height", 1, 0xa08, 4 },
        { "m_bulletFov", 1, 0xa0c, 4 },
        { "m_bulletAbsorbedCount", 0, 0xa10, 4 },
        { "m_projectileAbsorbedCount", 0, 0xa14, 4 },
        { "m_ownerWeapon", 0, 0xa18, 4, Proxy_140744890 },
        { "m_vortexEffect", 0, 0xa1c, 4, Proxy_140744890 },
        { "m_vortexLocalAngles", 2, 0xa20, 12 },
        { "m_gunAttachment", 4, 0xa30, 8, Proxy_1405A7E90 },
        { "m_iHealth", 0, 0x3e0, 4 },
    };
    InitTable_1405A7AA0(&Recv_1423392D0, props + 1, 13, "DT_VortexSphere");
    return 1;
}
