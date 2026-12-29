// Source Engine: CUtlBuffer::PutString handles binary null-terminated and text-mode tabbed output.

#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Buffer
{
    byte* volatile data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
};
}
extern "C" void Put_14047EC90(Buffer*, const void*, ptrdiff_t);
extern "C" void PutChar_1401C8240(Buffer*, byte);
extern "C" void Tabs_1401C7E70(Buffer*);
extern "C" const char* FindChar_14119E744(const char*, int);

// @decomp va=0x14047ed80 symbol=PutString_14047ED80 status=cleaned name=PutString_14047ED80 subsys=engine_core
extern "C" DECOMP_NOINLINE void PutString_14047ED80(Buffer* __restrict b, const char* text)
{
    if (!(b->flags & 1))
    {
        if (text)
            Put_14047EC90(b, text, strlen(text) + 1);
        else
            PutChar_1401C8240(b, 0);
        return;
    }
    if (!text)
        return;
    if (!(b->flags & 16) && b->tabs > 0)
    {
        if (b->put && (b->data + (b->put - b->offset))[-1] == '\n')
            Tabs_1401C7E70(b);
        while (const char* newline = FindChar_14119E744(text, '\n'))
        {
            Put_14047EC90(b, text, int(newline - text + 1));
            text = newline + 1;
            if (!*text)
                break;
            Tabs_1401C7E70(b);
        }
    }
    size_t length = strlen(text);
    if (length)
        Put_14047EC90(b, text, length);
}
