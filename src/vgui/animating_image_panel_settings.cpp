#include <intrin.h>
#include "tier0/memalloc.h"

extern "C" size_t strlen(const char*);
#pragma intrinsic(strlen)
namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
};

struct AnimatingImagePanel
{
    struct Methods
    {
        void* slots[240];
        void (*SetImageSequence)(AnimatingImagePanel*, const char*, int);
    }* methods;
    byte reserved[0x27c];
    int frameRate;
    byte reserved2[0x20];
    char* imageName;
    byte reserved3[2];
    bool scaleImage;
};

extern "C" void Panel_ApplySettings_1404CA510(AnimatingImagePanel*, KeyValues*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindSetting_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE int ReadInteger(KeyValues* value, int fallback = 0)
{
    if (value)
    {
        switch (value->type)
        {
            case 1:
                return ParseInteger_1411ADD80(value->text);
            case 3:
                return static_cast<int>(value->value.real);
            case 5:
                return ParseWideInteger_1411ADD54(value->wideText);
            case 7:
                return 0;
            default:
                return value->value.integer;
        }
    }
    return fallback;
}
}

// @decomp va=0x1404843c0 symbol=AnimatingImagePanel_ApplySettings_1404843C0 status=cleaned name=vgui::AnimatingImagePanel::vfunc_95 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void AnimatingImagePanel_ApplySettings_1404843C0(AnimatingImagePanel* panel, KeyValues* settings)
{
    Panel_ApplySettings_1404CA510(panel, settings);
    const auto imageName = GetString_140474AE0(settings, "image", nullptr);
    if (imageName)
    {
        auto scalingSetting = FindSetting_1404744E0(settings, "scaleImage", false);
        const int scaleImage = ReadInteger(scalingSetting);
        auto previous = panel->imageName;
        panel->scaleImage = scaleImage == 1;
        MemAlloc_Get()->FreeImpl(previous);

        s64 length = strlen(imageName) + 1;

        auto nameInput = static_cast<char*>(MemAlloc_Get()->AllocImpl(length));
        u64 nameBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(nameInput)));
        decltype(nameInput) name = reinterpret_cast<decltype(nameInput)>(nameBits);
        panel->imageName = name;
        Copy_1411BD6D0(name, imageName, length);
        if (length > 0)
            name[length - 1] = '\0';

        const int frames = ReadInteger(FindSetting_1404744E0(settings, "frames", false));
        panel->methods->SetImageSequence(panel, panel->imageName, frames);
    }

    panel->frameRate = ReadInteger(FindSetting_1404744E0(settings, "anim_framerate", false), 100);
}
