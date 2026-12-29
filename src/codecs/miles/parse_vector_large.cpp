// Source Engine vscript (codecs/miles): Miles_ParseVector implementation.
#include <stdlib.h>

namespace
{
struct Command
{
    int source;
    int count;
    char storage[0x408];
    const char* args[64];

    const char* Arg(int i) const
    {
        return i >= 0 && i < count ? args[i] : "";
    }
};
}

// @decomp va=0x141046970 symbol=Miles_ParseVector_141046970 status=cleaned name=Miles_ParseVector subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_ParseVector_141046970(float* result, const Command& args, int first)
{
    int count = args.count;
    int end = first + 3;
    if (count < end)
        end = count;
    for (int i = first; i < end; ++i)
        result[i - first] = float(atof(args.Arg(i)));
}
