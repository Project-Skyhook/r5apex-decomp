#include "tier0/platform.h"
#include <wchar.h>

namespace Localization
{
struct Entry
{
    byte name[0x10];
    int value;
    byte params[12];
};

struct Localize
{
    byte state[0x50];
    Entry* entries;
    byte index[0xa0 - 0x58];
    const wchar_t* strings;
};

struct StringRef
{
    int offset;
    const wchar_t* text;
};
extern "C" Localize* g_Localize_14C199FB0;

// @decomp va=0x1403a5dc0 symbol=GetValueByIndex_1403A5DC0 status=cleaned name=GetValueByIndex subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const wchar_t* GetValueByIndex_1403A5DC0(const Localize* self, u32 index)
{
    if (index == 0xffffffffu)
        return nullptr;
    return self->strings + self->entries[index].value;
}

// @decomp va=0x1403a5df0 symbol=LessStringValue_1403A5DF0 status=cleaned name=LessStringValue subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool LessStringValue_1403A5DF0(const StringRef* a, const StringRef* b)
{
    const wchar_t* lhs = a->text ? a->text : g_Localize_14C199FB0->strings + a->offset;
    const wchar_t* rhs = b->text ? b->text : g_Localize_14C199FB0->strings + b->offset;
    return wcscmp(lhs, rhs) < 0;
}
} // namespace Localization
