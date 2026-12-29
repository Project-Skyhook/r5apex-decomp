#include "tier0/platform.h"
#include <stdio.h>
#include <intrin.h>

namespace {
struct Localize {
    struct Methods {
        void* slots[13];
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
extern "C" Localize* localize_14D40B388;
extern "C" int Measure_140543750(void*, u16, wchar_t*, int, bool, int*, int*);
}

// @decomp va=0x1405438c0 symbol=Text_Size_1405438C0 status=cleaned name=CMatSystemSurface::GetFormattedTextSize subsys=vgui_and_input
extern "C" int Text_Size_1405438C0(void* self, u16 font, int size, bool wrap, int* width, int* height, const char* format, va_list args)
{
    struct Buffers { char adjusted[8192], text[8192]; wchar_t wide[8192]; } buffers;
    auto& adjusted = buffers.adjusted;
    auto& text = buffers.text;
    auto& wide = buffers.wide;
    if (size_t(_vsnprintf(text, sizeof(text), format, args)) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    size_t n = 0;
    auto out = reinterpret_cast<uintptr_t>(adjusted);
    for (auto p = text; *p; ++p)
    {
        switch (*p)
        {
        case 9:
            if (n >= 8192 - 4)
                goto finish;
            *reinterpret_cast<char*>(out++) = ' ';
            ++n;
            *reinterpret_cast<char*>(out++) = ' ';
            ++n;
            *reinterpret_cast<char*>(out++) = ' ';
            ++n;
            *reinterpret_cast<char*>(out) = ' ';
            break;
        case 13:
            --out;
            --n;
            break;
        case '%':
            if (n >= 8192 - 2)
                goto finish;
            *reinterpret_cast<char*>(out++) = '%';
            ++n;
            *reinterpret_cast<char*>(out) = '%';
            break;
        default:
            *reinterpret_cast<char*>(out) = *p != 96 ? *p : 39;
        }
        ++out;
        if (++n >= 8191)
            goto finish;
    }
    _ReadWriteBarrier();
    if (n > 8191)
        n = 8191;
finish:
    adjusted[n] = 0;
    localize_14D40B388->methods->Convert(localize_14D40B388, adjusted, wide, 8192);
    return Measure_140543750(self, font, wide, size, wrap, width, height);
}
