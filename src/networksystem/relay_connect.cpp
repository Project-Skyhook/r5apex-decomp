#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Command
{
    int source;
    int argc;
    byte storage[0x408];
    const char* args[64];
    FORCEINLINE const char* Arg(int i) const { return argc <= i ? "" : args[i]; }
};
extern "C" int Parse_1411ADD80(const char*);
extern "C" void Connect_1403326E0(const char*, u16, const char*, int, int);
}

// @decomp va=0x1403328d0 symbol=Network_ConnectRelay status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Network_ConnectRelay(Command* cmd)
{
    if (cmd->argc != 6)
        return;
    const char* hostInput = cmd->args[1];
    const u64 hostBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(hostInput)));
    const char* host = reinterpret_cast<const char*>(hostBits);
    int port = Parse_1411ADD80(cmd->args[2]);
    int mode = Parse_1411ADD80(cmd->Arg(3));
    const char* tag = cmd->Arg(4);
    int value = Parse_1411ADD80(cmd->Arg(5));
    Connect_1403326E0(host, u16(port), tag, mode, value);
}
