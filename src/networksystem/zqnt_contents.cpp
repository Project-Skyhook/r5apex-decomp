// Writes a base64-encoded multipart HTTP form-data contents field into a buffer.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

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

extern "C" void ConvertExternalBuffer_140269550(Buffer*, ptrdiff_t);
extern "C" void EnsureByteCapacity_1401C78E0(Buffer*, ptrdiff_t);
extern "C" void Base64Encode_1403174E0(const void*, int, byte*);
extern "C" void AddNullTermination_14047F070(Buffer*, ptrdiff_t);

// @decomp va=0x140328300 symbol=WriteFormContents_140328300 status=cleaned name=WriteFormContents subsys=network
extern "C" DECOMP_NOINLINE bool WriteFormContents_140328300(Buffer* buffer, const char*, const void* data, int bytes)
{
    int length = ((bytes + 2) / 3) * 4;
    Print_14047EEA0(buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(buffer, "Content-Disposition: form-data; name=\"%s\"\r\n", "contents");
    Print_14047EEA0(buffer, "Content-Transfer-Encoding: base64\r\nContent-Type: application/octet-stream\r\n");
    Print_14047EEA0(buffer, "Content-Length: %u\r\n", length);
    WriteMessage(buffer, "\r\n");
    unsigned sum;
    _addcarry_u32(0, unsigned(buffer->put), length, &sum);
    ptrdiff_t size = int(sum);
    ptrdiff_t required = size + 1;
    if (buffer->grow < 0)
    {
        if ((buffer->flags & 2) && buffer->capacity < required)
            ConvertExternalBuffer_140269550(buffer, 0);
        else
            required = size;
    }
    EnsureByteCapacity_1401C78E0(buffer, required);
    u64 pos;
    _subborrow_u64(0, buffer->put, buffer->offset, &pos);
    Base64Encode_1403174E0(data, bytes, buffer->data + pos);
    u64 start = static_cast<volatile Buffer*>(buffer)->put;
    ptrdiff_t end = length + start;
    buffer->putOverflow(buffer, ~end);
    buffer->put = end;
    AddNullTermination_14047F070(buffer, end);
    WriteMessage(buffer, "\r\n");
    return true;
}
