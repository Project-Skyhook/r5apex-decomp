// Source Engine vgui: CompareSchemeEntries implementation.
#include "tier0/platform.h"

namespace
{
struct StringEntry
{
    byte reserved[16];
    const char* value;
};
extern "C" const char* g_EmptyString_14D410970;
extern "C" int Q_stricmp_140466D30(const char*, const char*);
}

// @decomp va=0x140522c20 symbol=CompareSchemeEntries_140522C20 status=cleaned name=CompareSchemeEntries subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CompareSchemeEntries_140522C20(StringEntry* const* lhs, StringEntry* const* rhs)
{
    StringEntry* left = *lhs;
    StringEntry* right = *rhs;
    const char* leftName;
    if (left)
    {
        leftName = left->value;
        if (!right)
            return Q_stricmp_140466D30(leftName, g_EmptyString_14D410970) > 0;
    }
    else
        leftName = g_EmptyString_14D410970;
    return Q_stricmp_140466D30(leftName, right->value) > 0;
}
