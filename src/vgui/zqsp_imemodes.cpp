#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Language
{
    u16 key;
    int type;
    byte pad[24];
};
struct Mode
{
    wchar_t name[128];
    s64 handle;
    bool active;
};
struct Transform
{
    void** methods;
    u32 excluded;
    u32 required;
};
struct Input
{
    byte pad[0x980];
    void* window;
};
extern "C"
{
extern Language Languages_14171DC30[168];
extern void* (*ImmGetContext_1412962B8)(void*);
extern int (*ImmGetConversionStatus_1412962C8)(void*, u32*, u32*);
extern int (*ImmReleaseContext_1412962C0)(void*, void*);
extern size_t (*GetKeyboardLayout_141296CE8)(u32);
void* Clear_14119FFD0(void*, int, size_t);
wchar_t* Copy_1411BC214(wchar_t*, const wchar_t*, size_t);
extern const wchar_t Name_141397610[];
extern Transform General_141F0AF78;
extern const wchar_t Name_1413975F0[];
extern Transform BiasNames_141F0AAE8;
extern const wchar_t Name_141397658[];
extern Transform BiasSpeech_141F0AC90;
extern const wchar_t Name_141397630[];
extern Transform NoConversion_141F0AAD8;
}

static FORCEINLINE bool Active(Transform& transform, u32 flags)
{
    if (transform.excluded & flags)
        return false;
    return (transform.required & flags) == transform.required;
}

static FORCEINLINE void Fill(Mode& output, const wchar_t* name, Transform& transform, const u32& flags)
{
    Copy_1411BC214(output.name, name, 128);
    output.handle = static_cast<int>(reinterpret_cast<s64>(&transform));
    output.active = Active(transform, flags);
}
}

// @decomp va=0x140520b10 symbol=IMEModes_140520B10 status=cleaned name=Input::GetIMESentenceModeList subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int IMEModes_140520B10(Input* self, Mode* out, int capacity)
{
    if (out)
        Clear_14119FFD0(out, 0, capacity * sizeof(Mode));
    u32 conversion = 0, sentence = 0;
    auto* context = ImmGetContext_1412962B8(self->window);
    if (context)
    {
        ImmGetConversionStatus_1412962C8(context, &conversion, &sentence);
        ImmReleaseContext_1412962C0(self->window, context);
    }
    u16 key = static_cast<u16>(GetKeyboardLayout_141296CE8(0));
    int* language;
    for (u32 i = 0; i < 168; ++i)
    {
        if (Languages_14171DC30[i].key == key)
        {
            u64 offset;
            _addcarry_u64(0, u64(i) * sizeof(Language), offsetof(Language, type), &offset);
            language = reinterpret_cast<int*>(reinterpret_cast<u64>(Languages_14171DC30) + offset);
            goto found;
        }
    }
    // The active keyboard layout must have a language record.
    language = reinterpret_cast<int*>(offsetof(Language, type));
found:
    if (*language != 2)
        return 0;
    // A non-null output array must have space for all four modes.
    if (out)
    {
        Fill(out[0], Name_141397610, General_141F0AF78, sentence);
        Fill(out[1], Name_1413975F0, BiasNames_141F0AAE8, sentence);
        Fill(out[2], Name_141397658, BiasSpeech_141F0AC90, sentence);
        Fill(out[3], Name_141397630, NoConversion_141F0AAD8, sentence);
    }
    return 4;
}
