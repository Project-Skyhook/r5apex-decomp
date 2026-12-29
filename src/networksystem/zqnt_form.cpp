// Writes a plain multipart HTTP form-data field into a buffer, warning on boundary collisions.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
};
}
extern "C" void Put_14047EC90(Buffer*, const void*, ptrdiff_t);
extern "C" void Tabs_1401C7E70(Buffer*);
extern "C" const char* FindChar_14119E744(const char*, int);

extern "C" const char* FindText_14119E548(const char*, const char*);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" void Print_14047EEA0(Buffer*, const char*, ...);

namespace
{
static FORCEINLINE byte LastByte(Buffer* b)
{
    return (b->data - b->offset)[b->put - 1];
}

static FORCEINLINE void WriteMessage(Buffer* __restrict b, const char* text)
{
    if (!(b->flags & 1))
    {
        Put_14047EC90(b, text, strlen(text) + 1);
        return;
    }
    if (!(b->flags & 16) && b->tabs > 0)
    {
        if (b->put && LastByte(b) == '\n')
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
}

// @decomp va=0x140328590 symbol=WriteFormField_140328590 status=cleaned name=WriteFormField subsys=network
extern "C" DECOMP_NOINLINE bool WriteFormField_140328590(Buffer* buffer, const char* name, const char* value)
{
    int length = int(strlen(value));
    if (FindText_14119E548(value, "------------0xKhTmLbOuNdArY"))
        Warning_140464C60("Incredibly unlikely thing just happened! Not sending http request.");
    Print_14047EEA0(buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(buffer, "Content-Disposition: form-data; name=\"%s\"\r\n", name);
    Print_14047EEA0(buffer, "Content-Length: %u\r\n", length);
    WriteMessage(buffer, "\r\n");
    Put_14047EC90(buffer, value, length);
    WriteMessage(buffer, "\r\n");
    return true;
}
