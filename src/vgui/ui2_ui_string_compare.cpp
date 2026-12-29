// Source Engine vgui: CompareUiString implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Text
{
    const char* buffer;
    byte storage[0x10];
    intp length;
};

extern const char g_EmptyText_141324120[];
}

// @decomp va=0x140522b90 symbol=CompareUiString_140522B90 status=cleaned name=CompareUiString subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CompareUiString_140522B90(const Text* left, const Text* right)
{
    const char* text = !right->length ? g_EmptyText_141324120 : right->buffer;
    const char* leftText = left->length ? left->buffer : g_EmptyText_141324120;
    return strcmp(leftText, text) < 0;
}

