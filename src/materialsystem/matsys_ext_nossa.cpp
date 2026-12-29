// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from rd2_report_input_error.cpp ---
namespace src_u0 {
// Source Engine materialsystem: ReportInputError implementation.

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
} // namespace src_u0

// --- Merged from rd2_utf8_validate.cpp ---
namespace src_u1 {
// Source Engine materialsystem: UTF8_Validate implementation.

namespace
{
static FORCEINLINE bool IsContinuation(u8 byte)
{
    return (byte & 0xc0) == 0x80;
}
}

// @decomp va=0x140437e90 symbol=UTF8_Validate_140437E90 status=cleaned name=UTF8_Validate subsys=rendering
extern "C" DECOMP_NOINLINE bool UTF8_Validate_140437E90(const char* text)
{
    for (;;)
    {
        const char* start = text;
        const char lead = *text++;
        if (lead >= 0)
        {
            if (!lead)
                return true;
            continue;
        }

        const char second = *text;
        if (!IsContinuation(second))
            return false;
        text = start + 2;
        if (static_cast<u8>(lead) < 0xe0)
        {
            if (static_cast<u8>(lead) < 0xc2)
                return false;
            continue;
        }

        const char third = *text;
        u32 codepoint = ((static_cast<u8>(lead) & 0x0f) << 6) | (second & 0x3f);
        codepoint = (codepoint << 6) | (third & 0x3f);
        if (!IsContinuation(third))
            return false;
        ++text;
        if (static_cast<u8>(lead) < 0xf0)
        {
            if (codepoint - 0xd800 <= 0x7ff)
                return false;
        }
        else
        {
            const char fourth = *text;
            if (!IsContinuation(fourth))
                return false;
            codepoint = (fourth & 0x3f) | (codepoint << 6);
            if (codepoint > 0x10ffff)
                return false;
            ++text;
        }
    }
}
} // namespace src_u1
