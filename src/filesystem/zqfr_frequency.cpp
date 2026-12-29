// Localization: reads character frequency data for a language from the filesystem.
#include "tier0/platform.h"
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
                    error &= ~1;
            }
            maxPut = end;
        }
    }
};
}
extern "C" void BufferPrintf_14047EEA0(Buffer*, const char*, ...);


namespace
{
struct Localize
{
    byte pad[0x140];
    Buffer buffer;
    byte reserved[0xe];
    bool loaded;
};
struct FileSystem
{
    void* base;
    void** methods;
};
extern "C" FileSystem* g_FileSystem_14D40B390;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);

FORCEINLINE void PutShort(Buffer* b, u16 value)
{
    if (!(b->flags & 1))
    {
        if (b->CheckPut(2))
        {
            *reinterpret_cast<u16*>(&b->data[b->put - b->offset]) = value;
            b->put += 2;
            b->Terminate(b->put);
        }
    }
    else
        BufferPrintf_14047EEA0(b, "%hu", value);
}
}

// @decomp va=0x1403a67a0 symbol=Localize_Frequency_1403A67A0 status=cleaned name=Localize_Frequency subsys=files_and_rpak
extern "C" DECOMP_NOINLINE wchar_t* Localize_Frequency_1403A67A0(Localize* self, const char* language)
{
    if (!self->loaded)
    {
        self->loaded = true;
        char path[128];
        Format_14047CBE0(path, sizeof(path), "resource/%s_frequency.txt", language);
        auto b = &self->buffer;
        using ReadFile = bool (*)(void*, const char*, const char*, Buffer*, size_t, size_t, void*);
        auto fs = g_FileSystem_14D40B390;
        reinterpret_cast<ReadFile>(fs->methods[14])(&fs->methods, path, "GAME", b, 0, 0, nullptr);
        size_t length = self->buffer.put / sizeof(wchar_t);
        PutShort(b, 0);
        auto data = reinterpret_cast<wchar_t*>(b->data);
        if (*data == 0xfffe)
        {
#pragma loop(no_vector)
            for (size_t i = 0; i < length; ++i)
                data[i] = _rotl16(data[i], 8);
        }
    }
    wchar_t* data;
    if (self->buffer.put > 2)
    {
        data = reinterpret_cast<wchar_t*>(self->buffer.data);
        if (*data == 0xfeff)
        {
            u64 p;
            _addcarry_u64(0, u64(data), 2, &p);
            data = reinterpret_cast<wchar_t*>(p);
        }
        return data;
    }
    return nullptr;
}
