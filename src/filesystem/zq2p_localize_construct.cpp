#include "tier0/platform.h"
#include <cwchar>
#include <intrin.h>

namespace
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

struct Token
{
    byte links[16];
    int offset;
    byte reserved[12];
};
struct Localize
{
    byte pad[0x50];
    Token* tokens;
    byte pad58[0x48];
    wchar_t* values;
};

extern "C" const wchar_t* GetWString_140474C80(void*, const char*, const wchar_t*);
extern "C" wchar_t* Copy_1411BC214(wchar_t*, const wchar_t*, size_t);
extern "C" const wchar_t* FindChar_14119F178(const wchar_t*, wchar_t);
}

// @decomp va=0x1403a65d0 symbol=Localize_ConstructString_1403A65D0 status=cleaned name=Localize::ConstructString subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Localize_ConstructString_1403A65D0(Localize* self, wchar_t* output, int bytes, u32 index, void* params)
{
    if (bytes < 1)
        return;
    *output = 0;
    int remaining = bytes / sizeof(wchar_t);
    const wchar_t* format = index == 0xffffffff ? nullptr : self->values + self->tokens[index].offset;
    if (!format)
    {
        Copy_1411BC214(output, L"[unknown string]", bytes / sizeof(wchar_t));
        return;
    }
    for (; *format && remaining > 0;)
    {
        const wchar_t* next;
        if (format[0] == L'%')
        {
            if (format[1] == L's')
            {
                if (format[2] >= L'0' && format[2] <= L'9')
                    goto literal;
            }
            else if (format[1] == L'%')
            {
                ++format;
                goto literal;
            }
            if (params)
            {
                const wchar_t* start = reinterpret_cast<const wchar_t*>(ByteOffset(u64(format + 1)));
                const wchar_t* end = FindChar_14119F178(start, L'%');
                if (end && *end == L'%')
                {
                    char key[32];
                    char* dst = key;
                    while (start < end && dst < key + sizeof(key) - 1)
                        *dst++ = char(*start++);
                    *dst = 0;
                    const wchar_t* text = GetWString_140474C80(params, key, L"[unknown]");
                    ptrdiff_t len = wcslen(text);
                    if (len > remaining)
                        len = remaining;
                    Copy_1411BC214(output, text, len);
                    output += len;
                    remaining -= int(len);
                    next = end;
                    goto advance;
                }
            }
        }
literal:
        *output++ = *format;
        --remaining;
        next = format;
advance:
        format = next + 1;
    }
    *output = 0;
}

