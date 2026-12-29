#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::FlyoutMenu::vfunc_95 (FlyoutMenu_ApplySettings).
// ---------------------------------------------------------------------------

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
struct BuildGroup
{
    struct Methods
    {
        void* reserved[6];
        void (*ApplySettings)(BuildGroup*, Key*);
    }* methods;
};
struct Flyout
{
    struct Methods
    {
        void* reserved[239];
        void (*LoadControlSettings)(Flyout*, const char*, void*, void*, void*);
    }* methods;
    byte pad[0x278];
    BuildGroup* buildGroup;
    byte reserved[0x58];
    Panel* initialFocus;
    byte other[0x10];
    Panel* commandTarget;
    char resourceFile[256];
    char focusOverride[0x108];
    bool onlyActiveUser, expandUp;
    byte padding;
    bool standalonePositioning, directCommandTarget;
};
extern "C" void Panel_ApplySettings_1404CA510(Flyout*, Key*);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" void CopyString_14047CBE0(char*, size_t, const char*);
extern "C" Panel* FindChild_1404C4D30(Flyout*, const char*, bool);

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

// @decomp va=0x14093be70 symbol=FlyoutMenu_ApplySettings status=cleaned name=BaseModUI::FlyoutMenu::vfunc_95 subsys=client_entities
extern "C" DECOMP_NOINLINE void FlyoutMenu_ApplySettings(Flyout* menu, Key* settings)
{
    Panel_ApplySettings_1404CA510(menu, settings);
    menu->buildGroup->methods->ApplySettings(menu->buildGroup, settings);
    const char* resource = GetString_140474AE0(settings, "ResourceFile", nullptr);
    if (resource)
    {
        CopyString_14047CBE0(menu->resourceFile, sizeof(menu->resourceFile), resource);
        menu->methods->LoadControlSettings(menu, resource, nullptr, nullptr, nullptr);
    }
    menu->commandTarget = nullptr;
    const char* focus = GetString_140474AE0(settings, "InitialFocus", nullptr);
    if (menu->focusOverride[0])
        focus = menu->focusOverride;
    if (focus && *focus)
        menu->initialFocus = FindChild_1404C4D30(menu, focus, false);

    menu->onlyActiveUser = GetInt(settings, "OnlyActiveUser") != 0;
    menu->expandUp = GetInt(settings, "ExpandUp") != 0;
    menu->standalonePositioning = GetInt(settings, "StandalonePositioning") != 0;
    menu->directCommandTarget = GetInt(settings, "DirectCommandTarget") != 0;
}
