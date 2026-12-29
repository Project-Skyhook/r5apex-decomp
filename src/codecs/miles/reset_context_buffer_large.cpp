// Source Engine vscript (codecs/miles): Miles_ResetContextBuffer implementation.
#include <cstring>
#include "tier0/platform.h"


namespace
{
struct Setting { u8 pad[0x6c]; int value; };
extern "C" Setting* ClientSetting_1427D77D8;
extern "C" Setting* ServerSetting_1427D7918;
extern "C" Setting* DefaultSetting_1427D7738;
extern "C" char ServerBuffer_14D4F08F0[];
extern "C" char ClientBuffer_14D4F18F2[];
extern "C" char OtherBuffer_14D4F28F4[];

extern "C" char ServerFlag_14D4F18F0;
extern "C" char ClientFlag_14D4F28F2;
extern "C" char OtherFlag_14D4F38F4;

static FORCEINLINE int Context(const char* name)
{
    if (!std::strcmp(name, "SERVER"))
        return 0;
    if (!std::strcmp(name, "CLIENT"))
        return 1;
    return 2;
}
}

// @decomp va=0x14105b780 symbol=Miles_ResetContextBuffer_14105B780 status=cleaned name=Miles_ResetContextBuffer subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ResetContextBuffer_14105B780(const char* name, bool force)
{
    char* buffer;
    char* flag;
    if (!std::strcmp(name, "SERVER"))
    {
        flag = &ServerFlag_14D4F18F0;
        buffer = ServerBuffer_14D4F08F0;
    }
    else if (!std::strcmp(name, "CLIENT"))
    {
        flag = &ClientFlag_14D4F28F2;
        buffer = ClientBuffer_14D4F18F2;
    }
    else
    {
        flag = &OtherFlag_14D4F38F4;
        buffer = OtherBuffer_14D4F28F4;
    }

    int index = Context(name);
    bool enabled;
    if (ClientSetting_1427D77D8->value != -1 && index == 1)
        enabled = ClientSetting_1427D77D8->value != 0;
    else if (ServerSetting_1427D7918->value != -1 && index == 0)
        enabled = ServerSetting_1427D7918->value != 0;
    else
        enabled = DefaultSetting_1427D7738->value != 0;

    if (enabled || force)
    {
        *flag = 1;
        buffer[0] = 0;
    }
}
