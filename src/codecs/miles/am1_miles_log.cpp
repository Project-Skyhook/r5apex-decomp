// Source Engine codecs/miles: CSOM_LogFunc implementation.
#include "tier0/platform.h"
#include <cstring>

extern char g_MilesLog_165600B60[1024];
extern bool g_MilesLogMuted_1655B9600;
extern bool g_MilesBuildMismatch_1655B9618;
extern "C" int FormatMilesLog_1402F33E0(char*, size_t, const char*, ...);

// @decomp va=0x140952cf0 symbol=Miles_Log_140952CF0 status=cleaned name=CSOM_LogFunc subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_Log_140952CF0(void*, const char* message)
{
    if (std::strstr(message, "Build Tag mismatch") || std::strstr(message, "mismatched build tag"))
        g_MilesBuildMismatch_1655B9618 = true;

    if (!g_MilesLogMuted_1655B9600)
    {
        char* write = g_MilesLog_165600B60 + std::strlen(g_MilesLog_165600B60);
        FormatMilesLog_1402F33E0(write, g_MilesLog_165600B60 + sizeof(g_MilesLog_165600B60) - write, "%s\n", message);
    }
}
