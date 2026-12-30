// @decomp-flags /d2SSAOptimizer-
#include <stdarg.h>
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

extern "C" const char* FindChar_14119E744(const char*, int);
extern "C" u64* COM_GetPrintMessageBuffer();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);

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

    FORCEINLINE bool CheckPut(ptrdiff_t size)
    {
        if ((error & 1) || (flags & 8))
            return false;
        if (put < offset || capacity < put - offset + size)
        {
            if (!putOverflow(this, size))
            {
                error |= 1;
                return false;
            }
        }
        return true;
    }

    FORCEINLINE void Terminate(ptrdiff_t end)
    {
        if (end > maxPut)
        {
            if (!(flags & 8) && !(error & 1))
            {
                if (CheckPut(1))
                    data[end - offset] = 0;
                else
                {
                    _ReadWriteBarrier();
                    auto status = byte(error & ~1);
                    maxPut = end;
                    _ReadWriteBarrier();
                    error = status;
                    return;
                }
            }
            maxPut = end;
        }
    }
};

struct Display
{
    virtual void Print(const u32&, const char*) = 0;
};

struct Console
{
    byte pad[40];
    Display** displays;
    byte reserved[16];
    int count;
    byte pad2[0xd0 - 0x44];
    Buffer buffer;
};

extern "C" void Tabs_1401C7E70(Buffer*);
extern "C" void PutChar_1401C8240(Buffer*, int);
extern "C" void Printf_14047EEA0(Buffer*, const char*, ...);
extern "C" void Put_14047EC90(Buffer*, const void*, ptrdiff_t);

static FORCEINLINE void PutInt(Buffer* b, int color)
{
    if (!(b->flags & 1))
    {
        if (!b->CheckPut(4))
            return;
        auto* start = b->data - b->offset;
        _ReadBarrier();
        *reinterpret_cast<int*>(start + b->put) = color;
        b->put += 4;
        b->Terminate(b->put);
    }
    else
        Printf_14047EEA0(b, "%d", color);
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
        ptrdiff_t pos = b->put;
        if (pos)
        {
            byte* data = b->data;
            ptrdiff_t offset = b->offset;
            if ((data - offset)[pos - 1] == '\n')
                Tabs_1401C7E70(b);
        }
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

// @decomp va=0x140599000 symbol=ConsoleColorPrintf_140599000 status=cleaned name=CCvar::ConsoleColorPrintf subsys=physics
extern "C" DECOMP_NOINLINE void ConsoleColorPrintf_140599000(Console* self, const u32& color, const char* format, ...)
{
    char text[8192];
    va_list args;
    va_start(args, format);
    const char* message = format;
    auto savedArgs = args;
    const u64 options = *COM_GetPrintMessageBuffer() | 1;
    Vsnprintf_1411ABF48(options, text, sizeof(text) - 1, message, nullptr, savedArgs);
    va_end(args);
    text[sizeof(text) - 1] = 0;
    int count = self->count;
    if (!count)
    {
        Buffer* __restrict b = &self->buffer;
        if ((b->flags & 1) && b->put && (b->data + (b->put - b->offset))[-1] == '\n')
            Tabs_1401C7E70(b);
        PutChar_1401C8240(b, 0);
        PutInt(b, int(color));
        WriteMessage(b, text);
        return;
    }
    for (int i = 0; i < count; ++i)
        self->displays[i]->Print(color, text);
}
