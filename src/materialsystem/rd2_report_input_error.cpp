// @decomp-flags /d2SSAOptimizer-
// Source Engine materialsystem: ReportInputError implementation.
#include "tier0/platform.h"

namespace
{
struct Parser
{
    const char* path;
    const char* data;
    byte reserved[8];
    int cursor;
    int length;
};

extern "C" const char* RSON_ReportErrorLocation(const char*, const char*, u32);
extern "C" const char* FormatRsonError_140437C30(const char*, ...);
extern "C" void RSONLogWarning_1401EAF50(int, const char*, ...);
extern "C" byte g_WarnEnabled_14D403A2B;
}

// @decomp va=0x140445c90 symbol=ReportInputError_140445C90 status=cleaned name=ReportInputError subsys=rendering
extern "C" DECOMP_NOINLINE bool ReportInputError_140445C90(const Parser* parser, const u32* tokenOffset, const char* message)
{
    const int cursor = parser->cursor;
    const int length = parser->length;
    const char* location = RSON_ReportErrorLocation(parser->path, parser->data, *tokenOffset);
    const char* formatted;
    if (cursor + 1 == length)
        formatted = FormatRsonError_140437C30("%s at %s. This can be caused by not null-terminating the input file.", message, location);
    else
        formatted = FormatRsonError_140437C30("%s at %s.", message, location);
    if (g_WarnEnabled_14D403A2B)
        RSONLogWarning_1401EAF50(5, "%s\n", formatted);
    return false;
}
