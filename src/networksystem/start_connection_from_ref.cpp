#include "tier0/platform.h"
#include <intrin.h>
namespace {
struct NetKeyRef
{
    u8 pad00[0x08];
    s64 offset; // +0x08
};

struct NetKeyArg
{
    const char* str;
    const char* empty;
    s32 a;
    s32 b;
    bool active;
    bool pending;
};

extern "C" void StartClientConnection_1402BE6F0(const char**);
extern "C" const char g_NetEmptyStr_141324120[];
}

// @decomp va=0x1402be890 symbol=StartConnectionFromRef status=cleaned name=sub_1402be890 subsys=network
extern "C" DECOMP_NOINLINE void StartConnectionFromRef(NetKeyRef* self)
{
    s64 offset = self->offset;
    NetKeyArg arg;
    arg.empty = g_NetEmptyStr_141324120;
    arg.a = 0;
    arg.b = 1;
    arg.active = false;
    arg.pending = false;
    if (offset != 0)
    {
        arg.str = reinterpret_cast<const char*>(reinterpret_cast<u64>(self) + u64(offset) + 0x10);
        if (arg.str)
            StartClientConnection_1402BE6F0(&arg.str);
        return;
    }
    arg.str = g_NetEmptyStr_141324120;
    StartClientConnection_1402BE6F0(&arg.str);
}
