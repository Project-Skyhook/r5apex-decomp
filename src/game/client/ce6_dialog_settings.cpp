#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Dialog_ApplySettings.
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

struct Dialog
{
    struct Methods
    {
        void* reserved[315];
        void (*ApplyDialogStyle)(Dialog*);
    }* methods;
    byte pad[0x370];
    void* control;
    byte baseData[0xd8];
    int dialogStyle;
    byte reserved[0x22c];
    int width, height;
};

extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInt_1411ADD54(const wchar_t*);
extern "C" void ApplyBaseSettings_1404A6CC0(Dialog*, Key*);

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

// @decomp va=0x140929160 symbol=Dialog_ApplySettings status=cleaned name=Dialog_ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void Dialog_ApplySettings(Dialog* dialog, Key* settings)
{
    if (!dialog->width)
        dialog->width = GetInt(settings, "wide");
    if (!dialog->height)
        dialog->height = GetInt(settings, "tall");
    ApplyBaseSettings_1404A6CC0(dialog, settings);
    dialog->dialogStyle = GetInt(settings, "dialogstyle");
    dialog->methods->ApplyDialogStyle(dialog);
    dialog->control = nullptr;
}
