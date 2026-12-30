#include <intrin.h>
// @decomp-ltcg
// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_numeric.h"

namespace ClientRuiArguments
{
using namespace ScriptNumeric;

struct Definition { const char* name; };
struct Instance { Definition* definition; };
struct ArgumentList { Instance* instance; void* data; };
struct Panel
{
    byte pad[6];
    u8 group;
    byte flags;
    Instance* instance;
    void* reserved;
    bool deferred;
    byte padding[15];
};

extern "C" Panel g_Panels_1646E4680[];
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);
extern "C" const char* g_ArgumentTypeNames_141319FA0[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" unsigned* (*FindArgument_14D4109F0)(ArgumentList*, const char*, int, u8);
extern "C" void SetString_140721FD0(Panel*, unsigned*, const char*);
static FORCEINLINE bool IsContinuation(u8 byte)
{
    return (byte & 0xc0) == 0x80;
}
static DECOMP_NOINLINE bool UTF8_Validate_140437E90(const char* text)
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


// @decomp va=0x1407220a0 symbol=SetPanelStringArg_1407220A0 status=cleaned name=SetPanelStringArg subsys=client_entities
extern "C" DECOMP_NOINLINE int SetPanelStringArg_1407220A0(VM* vm, u8 type)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    if (!panel)
        return -1;

    ArgumentList args;
    Instance* instance = panel->instance;
    const char* name = vm->args[2].stringObject + 0x40;
    args.instance = instance;
    memset(&args.data, 0, sizeof(args.data));
    unsigned* fieldInput = FindArgument_14D4109F0(&args, name, 0, type);
    unsigned __int64 fieldBits;
    fieldBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(fieldInput)));
    unsigned* field = reinterpret_cast<unsigned*>(fieldBits);
    if (!field)
    {
        ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", instance->definition->name, name, g_ArgumentTypeNames_141319FA0[type]);
        return -1;
    }
    const char* text = vm->args[3].stringObject + 0x40;
    if (!UTF8_Validate_140437E90(text))
    {
        ScriptError_1408DDB70("Tried to set a string that is not a valid UTF-8 string.\n");
        return -1;
    }
    SetString_140721FD0(panel, field, text);
    return 0;
}
}
