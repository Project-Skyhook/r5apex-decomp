#include "tier0/platform.h"
#include <intrin.h>
extern "C" int ParseSmallInt_1411add80(const char*);

namespace
{
struct Command
{
    int source;
    int argc;
    byte reserved[0x408];
    const char* argv[64];
};

extern "C" void UpdatePartyServerInfo_1403326E0(const char*, u16, const char*, int, int);
}

// @decomp va=0x1402c2980 symbol=UpdatePartyServerInfoClientCommand_1402C2980 status=cleaned name=sub_1402c2980 subsys=network
extern "C" DECOMP_NOINLINE void UpdatePartyServerInfoClientCommand_1402C2980(const Command* args)
{
    if (args->argc != 6)
        return;

    const char* host = args->argv[1];
    const int port = ParseSmallInt_1411add80(args->argv[2]);
    const int count = args->argc;
    const char* context = "";
    if (count > 3)
        context = args->argv[3];
    const char* changeText = count <= 4 ? "" : args->argv[4];
    const int change = ParseSmallInt_1411add80(changeText);
    const char* statusText = "";
    if (args->argc > 5)
        statusText = args->argv[5];
    const int status = ParseSmallInt_1411add80(statusText);
    UpdatePartyServerInfo_1403326E0(host, static_cast<u16>(port), context, change, status);
}
