// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace
{
struct ConVar
{
    byte pad[0x38];
    int flags;
    byte gap[12];
    ConVar* parent;
    byte reserved[8];
    const char* value;
};
extern "C" double ParseNumber_1411B2848(const char*, char**);
}

// @decomp va=0x14073b6c0 symbol=GetConVarColor_14073B6C0 status=cleaned name=GetConVarColor subsys=client_entities
extern "C" DECOMP_NOINLINE void GetConVarColor_14073B6C0(ConVar* var, Vector& color)
{
    const char* text;
    if (var->flags & 0x1000)
        text = "FCVAR_NEVER_AS_STRING";
    else
    {
        text = var->parent->value;
        if (!text)
            text = "";
    }

    float values[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    color.x = 100.0f;
    color.y = 0.0f;
    color.z = 100.0f;
    int count = 0;
    while (*text && count < 4)
    {
        while (*text == ' ' || *text == '\t')
            ++text;
        char* end;
        values[count++] = static_cast<float>(ParseNumber_1411B2848(text, &end));
        if (text == end)
            return;
        text = end;
    }
    if (count == 4)
    {
        const float scale = values[3];
        float r = scale * values[0];
        float g = scale * values[1];
        float b = scale * values[2];
        color.x = r;
        color.y = g;
        color.z = b;
    }
}
