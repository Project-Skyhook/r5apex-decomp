// VPhysics: formats and dispatches indented physics diagnostic messages and warnings.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#include <stdarg.h>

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

extern "C" u64* COM_GetPrintMessageBuffer();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);

namespace
{
struct Listener
{
    virtual void Reserved() = 0;
    virtual void Message(const char*) = 0;
    virtual void Warning(const char*) = 0;
};

struct MessageQueue
{
    char pad[0x28];
    Listener** listeners;
    char pad2[0x10];
    int count;
    char pad3[0x8c];
    Buffer output;
};

static FORCEINLINE byte LastByte(Buffer* b)
{
    ptrdiff_t pos = b->put - b->offset;
    _ReadBarrier();
    return (pos + b->data)[-1];
}

static FORCEINLINE void WriteType(Buffer* __restrict b, byte type)
{
    if ((b->flags & 1) && b->put && LastByte(b) == '\n')
        Tabs_1401C7E70(b);
    PutChar_1401C8240(b, type);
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

// @decomp va=0x1405992a0 symbol=DispatchMessage_1405992A0 status=cleaned name=DispatchMessage subsys=physics
extern "C" DECOMP_NOINLINE void DispatchMessage_1405992A0(MessageQueue* self, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[8192];
    const char* message = format;
    auto savedArgs = args;
    const u64 options = *COM_GetPrintMessageBuffer() | 1;
    Vsnprintf_1411ABF48(options, buffer, sizeof(buffer) - 1, message, nullptr, savedArgs);
    va_end(args);
    buffer[sizeof(buffer) - 1] = 0;
    const int count = self->count;
    if (!count)
    {
        WriteType(&self->output, 1);
        WriteMessage(&self->output, buffer);
    }
    else
        for (int j = 0; j < count; ++j)
            self->listeners[j]->Message(buffer);
}

// @decomp va=0x140599470 symbol=DispatchWarning_140599470 status=cleaned name=DispatchWarning subsys=physics
extern "C" DECOMP_NOINLINE void DispatchWarning_140599470(MessageQueue* self, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[8192];
    const char* message = format;
    auto savedArgs = args;
    const u64 options = *COM_GetPrintMessageBuffer() | 1;
    Vsnprintf_1411ABF48(options, buffer, sizeof(buffer) - 1, message, nullptr, savedArgs);
    va_end(args);
    buffer[sizeof(buffer) - 1] = 0;
    const int count = self->count;
    if (!count)
    {
        WriteType(&self->output, 2);
        WriteMessage(&self->output, buffer);
    }
    else
        for (int j = 0; j < count; ++j)
            self->listeners[j]->Warning(buffer);
}

