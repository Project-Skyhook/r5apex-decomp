// Source Engine tier1: KeyValues__LoadFromBuffer implementation.
#include "tier0/platform.h"
#include <string.h>

struct VecMemAllocEC3
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAllocEC3* g_pMemAlloc;
extern "C" VecMemAllocEC3* CreateGlobalMemAlloc();

static FORCEINLINE VecMemAllocEC3* VecAllocEC3()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

namespace
{
struct Buffer
{
    char* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
    unsigned swap : 1;
    unsigned bigEndian : 1;

    void Free()
    {
        if (grow >= 0 && data)
            VecAllocEC3()->Free(data);
    }
};
}
extern "C" bool NoGet_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool GrowPut_14047F000(Buffer*, ptrdiff_t);
extern "C" int ConvertText_1405A05C0(const wchar_t*, char*, ptrdiff_t);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned, const wchar_t*, int, char*, int, const char*, int*);
extern "C" bool LoadBuffer_140475DC0(void*, const char*, Buffer*, void*, const char*, void*, int);

// @decomp va=0x1404763c0 symbol=KeyValues_LoadText status=cleaned name=KeyValues__LoadFromBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE bool KeyValues_LoadText(void* kv, const char* name, const char* text, void* fs, const char*, void*, int flags)
{
    if (!text)
        return true;
    ptrdiff_t len = strlen(text);
    Buffer b;
    b.data = const_cast<char*>(text);
    b.capacity = len;
    b.grow = -1;
    b.error = 0;
    b.flags = 9;
    b.get = 0;
    b.tabs = 0;
    b.offset = 0;
    b.put = len;
    b.maxPut = len;
    b.getOverflow = NoGet_1401F9930;
    b.putOverflow = GrowPut_14047F000;
    b.swap = b.bigEndian = false;
    if (len > 2 && byte(text[0]) == 0xff && byte(text[1]) == 0xfe)
    {
        auto wide = reinterpret_cast<const wchar_t*>(text + 2);
        ptrdiff_t n = WideCharToMultiByte(65001, 0, wide, -1, nullptr, 0, nullptr, nullptr);
        char* converted = static_cast<char*>(VecAllocEC3()->Alloc(n));
        ConvertText_1405A05C0(wide, converted, n);
        b.Free();
        b.data = converted;
        b.capacity = n;
        b.get = 0;
        b.put = n;
        b.tabs = 0;
        b.error = 0;
        b.flags = 9;
        b.maxPut = n > -1 ? n : -1;
        b.offset = 0;
    }
    bool ok = LoadBuffer_140475DC0(kv, name, &b, fs, nullptr, nullptr, flags);
    b.Free();
    return ok;
}
