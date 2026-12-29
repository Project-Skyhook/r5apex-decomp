// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Texture
{
    void** methods;
    u16 name;
    u16 reserved;
    int id;
    int state;
    byte pad[38];
    u16 width;
    u16 height;
    byte rest[34];
    int depthMode;
    int sizeMode;
    int options;
};
struct ImageFormat
{
    const char* name;
    u8 beforeLayout[4];
    u8 layout;
    u8 afterLayout[3];
};
struct Symbols
{
    byte storage[0x60];
    volatile long lock;
    u32 owner;
};
struct Config
{
    struct Methods
    {
        void* pad[23];
        int (*HDRType)(Config*);
    }* methods;
};
extern "C" const char* NormalizeTextureName_1403D5380(const char*, char*);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" const ImageFormat g_Formats_141716900[128];
extern "C" void TexAlloc_1403D5A10(Texture*, int, int, int, int, int, int, int);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
static DECOMP_NOINLINE int TargetNameCompare_140466D30(const char* left, const char* right)
{
    int x = byte(*left);
    int y = byte(*right);
    if (x == y)
    {
        if (!x)
            return 0;
    }
    else
    {
        if (!y)
            return x - y;
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y)
            return x - y;
    }
    return TargetNameCompare_140466D30(left + 1, right + 1);
}

extern "C" void GlobalTable47f_InitOnce_w6e();
extern "C" void WaitLock_1404630A0(volatile long*);
extern "C" void AddSymbol_140480280(Symbols*, u16*, const char*);
extern "C" void ComputeSize_1403D5E30(Texture*, int*, int*);
extern "C" __declspec(dllimport) u32 GetCurrentThreadId();
extern "C" int g_TargetId_1696A9FB0;
extern "C" int g_TargetId_1696A9FAC;
extern "C" Symbols* g_Symbols_14D40E7D0;
extern "C" Config g_Config_141F03730;
extern "C" int g_Width_14D3F7F50, g_Height_14D3F7F54;

static FORCEINLINE void Normalize(char* dst, const char* src)
{
    ptrdiff_t length = strlen(src) + 1;
    ptrdiff_t end;
    if (length <= 5 || TargetNameCompare_140466D30(src + length - 5, ".hdr"))
    {
        _ReadWriteBarrier();
        end = strlen(src) - 1;
        for (; end > 0; --end)
        {
            if (src[end] == '.' || src[end] == '/' || src[end] == '\\')
                break;
        }
        if (end > 0 && src[end] != '\\' && src[end] != '/' && end < 260)
        {
            ptrdiff_t count = end < 259 ? end : 259;
            memcpy(dst, src, count);
            dst[count] = 0;
            goto lower;
        }
    }
    strncpy(dst, src, 260);
    dst[259] = 0;
lower:
    _strlwr(dst);
    for (char* p = dst; *p; ++p)
        if (*p == '/' || *p == '\\')
            *p = '/';
}

static FORCEINLINE void SetName(Texture* self, const char* name, int& counter)
{
    char normalized[260];
    if (name)
        InitSymbol_14047FE40(&self->name, NormalizeTextureName_1403D5380(name, normalized));
    else
    {
        char generated[128];
        Format_14047CBE0(generated, sizeof(generated), "__render_target_%d", counter);
        ++counter;
        char symbolName[260];
        Normalize(symbolName, generated);
        GlobalTable47f_InitOnce_w6e();
        Symbols* table = g_Symbols_14D40E7D0;
        if (!(table->lock & 0x10000) && !_InterlockedCompareExchange(&table->lock, 0x10000, 0))
            table->owner = GetCurrentThreadId();
        else
            WaitLock_1404630A0(&table->lock);
        u16 id;
        AddSymbol_140480280(table, &id, symbolName);
        u16 result = id;
        *(volatile u64*)&table->lock = 0;
        self->name = result;
    }
}
}

// @decomp va=0x1403d64a0 symbol=InitTargetMips_1403D64A0 status=cleaned name=InitTargetMips subsys=rendering
extern "C" DECOMP_NOINLINE void InitTargetMips_1403D64A0(Texture* self, const char* name, int width, int height, int mips, int sizeMode, int format, int depthMode, int flags, int options)
{
    SetName(self, name, g_TargetId_1696A9FB0);
    self->sizeMode = sizeMode;
    self->width = width;
    self->height = height;
    self->depthMode = depthMode;
    self->options = options;
    ComputeSize_1403D5E30(self, &width, &height);
    if ((options & 1) && g_Config_141F03730.methods->HDRType(&g_Config_141F03730) == 2)
        format = 24;
    int frames = 1;
    flags |= 0x200100;
    if (depthMode == 2)
        flags |= 0x800000;
    else if (depthMode == 5)
        flags = (flags & ~0x200000) | 0x400000;
    else if (depthMode == 3 || width != g_Width_14D3F7F50 || height != g_Height_14D3F7F54)
    {
        flags |= 0x10000;
        frames = 2;
    }
    const u8 layout = g_Formats_141716900[format + 1].layout;
    if (layout > 1)
        flags |= 0x2000;
    else if (layout == 1)
        flags |= 0x1000;
    TexAlloc_1403D5A10(self, width, height, 1, mips, format, flags, frames);
    self->id = 13;
    self->state = 0;
}

// @decomp va=0x1403d6180 symbol=InitRenderTarget_1403D6180 status=cleaned name=InitRenderTarget subsys=rendering
extern "C" DECOMP_NOINLINE void InitRenderTarget_1403D6180(Texture* self, const char* name, int width, int height, int sizeMode, int format, int depthMode, int flags, int options)
{
    SetName(self, name, g_TargetId_1696A9FAC);
    self->sizeMode = sizeMode;
    self->width = width;
    self->height = height;
    self->depthMode = depthMode;
    self->options = options;
    ComputeSize_1403D5E30(self, &width, &height);
    if ((options & 1) && g_Config_141F03730.methods->HDRType(&g_Config_141F03730) == 2)
        format = 24;
    int frames = 1;
    flags |= 0x8100;
    if (depthMode == 2)
        flags |= 0x800000;
    else if (depthMode == 5)
        flags = (flags & ~0x8000) | 0x10000;
    else if (depthMode == 1 || depthMode == 3 || depthMode == 4 || width != g_Width_14D3F7F50 || height != g_Height_14D3F7F54)
    {
        flags |= 0x10000;
        frames = 2;
    }
    const u8 layout = g_Formats_141716900[format + 1].layout;
    if (layout > 1)
        flags |= 0x2000;
    else if (layout == 1)
        flags |= 0x1000;
    TexAlloc_1403D5A10(self, width, height, 1, _mm_cvtsi128_si32(_mm_cvtsi32_si128(0)), format, flags, frames);
    self->id = 13;
    self->state = 0;
}

