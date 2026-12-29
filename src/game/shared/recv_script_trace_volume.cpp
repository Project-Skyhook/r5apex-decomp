// @decomp-flags /GA
// Source Engine: Initializes the DT_ScriptTraceVolume client receive table.
#include "tier0/platform.h"

namespace Receive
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
extern "C" Table Base_141F303B0;
struct Prop
{
    int type, offset, flags, size, extra, bits;
    void* data;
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

    FORCEINLINE Prop(const char* label, int kind, int at, int width, Proxy fn = nullptr)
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
        if (!kind)
        {
            flags = 0;
            extra = 0;
            size = width;
            offset = at;
            type = kind;
        }
        else
        {
            flags = 0;
            size = width;
            offset = at;
            type = kind;
        }
        bits = 0;
        proxy = fn;
    }

    FORCEINLINE Prop(const char* label)
    {
        Reset();
        tableProxy = Proxy_1405A8010;
        table = &Base_141F303B0;
        offset = 0;
        flags = 0;
        name = label;
        type = 10;
        bits = 0;
    }
};
extern "C" void InitTable_1405A7AA0(Table*, Prop*, int, const char*);
extern "C" Table Recv_142338910;
}
using namespace Receive;

// @decomp va=0x1409edcf0 symbol=Init_DT_ScriptTraceVolume status=cleaned name=Init_DT_ScriptTraceVolume subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Init_DT_ScriptTraceVolume()
{
    Recv_142338910.size = 0xa40;
    static Prop props[] = {
        { "should_never_see_this", 0, 0, 4 },
        { "DT_ScriptTraceVolume" },
        { "m_shapeType", 0, 0xa00, 4 },
        { "m_sphereRadius", 1, 0xa04, 4 },
        { "m_boxMins", 2, 0xa08, 12 },
        { "m_boxMaxs", 2, 0xa14, 12 },
        { "m_drawDebug", 0, 0xa20, 1, Proxy_1405A7E00 },
    };
    InitTable_1405A7AA0(&Recv_142338910, props + 1, 6, "DT_ScriptTraceVolume");
    return 1;
}
