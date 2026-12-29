#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Key
{
    byte pad[8];
    const char* text;
    const wchar_t* wideText;
    union
   
  {
        int integer;
        float number;
    };
    byte reserved[0xc];
    signed char type;
};

struct Panel;
struct PanelMethods
{
    void* pad00[0x170 / 8];
    Panel* (*GetParent)(Panel*);
    void* pad178[(0x1b0 - 0x178) / 8];
    void (*RegisterControl)(Panel*, Panel*);
    void* pad1b8[(0x7a8 - 0x1b8) / 8];
    void (*SetLabels)(Panel*, const char*, const char*);
    void* pad7b0[(0x7c0 - 0x7b0) / 8];
    void (*SetThumbWidth)(Panel*, int);
};
struct Panel
{
    PanelMethods* methods;
    byte pad008[0x350 - 8];
    bool modified;
};
extern "C" void Panel_ApplySettings_1404CA510(Panel*, Key*);
extern "C" float GetFloat_140474A20(Key*, const char*, float);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" const char g_EmptyString_141324120[];
extern "C" void SetRange_140922910(Panel*, float, float, const char*, bool);
extern "C" const byte g_PanelType_1428825B0[];
extern "C" const byte g_PropertyPageType_1428870D8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInt_1411ADD54(const wchar_t*);

static FORCEINLINE int GetInt(Key* settings, const char* name)
{
    const Key* key = FindKey_1404744E0(settings, name, false);
    if (key)
   
  {
        switch (key->type)
       
      {
        case 1:
            return ParseInt_1411ADD80(key->text);
        case 3:
            return static_cast<int>(key->number);
        case 5:
            return ParseWideInt_1411ADD54(key->wideText);
        case 7:
            break;
        default:
            return key->integer;
        }
    }
    return 0;
}
}

// @decomp va=0x140922a30 symbol=CvarSlider_ApplySettings status=cleaned name=CCvarSlider::ApplySettings subsys=client_entities
extern "C" void CvarSlider_ApplySettings(Panel* slider, Key* settings)
{
    Panel_ApplySettings_1404CA510(slider, settings);
    const char* left = GetString_140474AE0(settings, "leftText", nullptr);
    const char* right = GetString_140474AE0(settings, "rightText", nullptr);
    const int width = GetInt(settings, "thumbwidth");
    if (width)
    {
        slider->methods->SetThumbWidth(slider, width);
    }
    slider->methods->SetLabels(slider, left, right);
    if (slider->modified)
        return;
   
  {
        const float minimum = GetFloat_140474A20(settings, "minvalue", 0.0f);
        const float maximum = GetFloat_140474A20(settings, "maxvalue", 1.0f);
        const char* name = GetString_140474AE0(settings, "cvar_name", g_EmptyString_141324120);
        const bool allowOutOfRange = GetInt(settings, "allowoutofrange") != 0;
        SetRange_140922910(slider, minimum, maximum, name, allowOutOfRange);
    }
    if (slider->methods->GetParent(slider))
    {
        Panel* target;
        Panel* parent = slider->methods->GetParent(slider);
        if (DynamicCast_14119FA5C(parent, 0, g_PanelType_1428825B0, g_PropertyPageType_1428870D8, 0)
            && (parent = slider->methods->GetParent(slider), parent->methods->GetParent(parent)))
            {
            parent = slider->methods->GetParent(slider);
            auto* pageParent = parent->methods->GetParent(parent);
            target = reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(pageParent))));
        }
        else
        {
            target = slider->methods->GetParent(slider);
        }
        target->methods->RegisterControl(target, slider);
    }
}
