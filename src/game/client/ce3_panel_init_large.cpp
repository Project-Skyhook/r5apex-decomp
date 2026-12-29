#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CVGuiScreenPanel::Init.
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues
{
    void* reserved0;
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float number;
    };
    byte reserved1[12];
    s8 type;
};

struct Panel
{
    struct Methods
    {
        void* reserved0[141];
        void (*SetProportional)(Panel*, bool);
        void* reserved1[97];
        void (*LoadSettings)(Panel*, const char*, const char*, void*, void*);
    }* methods;
    byte reserved[0x2d0 - sizeof(void*)];
    int screenHandle;
};

struct Entity
{
    void* methods;
    int handle;
};

struct Screen
{
    byte reserved[0xa41];
    bool acceptsInput;
};

struct SchemeManager
{
    struct Methods
    {
        void* reserved[11];
        int (*Scale)(SchemeManager*, int);
    }* methods;
};

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" byte g_EntityType_142888A58;
extern "C" byte g_ScreenType_14288A9D0;
extern "C" Screen* RuntimeCast_14119FA5C(Entity*, int, const void*, const void*, int);
extern "C" void* GetResource_1406E1330(const char*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ToInt_1411ADD80(const char*);
extern "C" int WideToInt_1411ADD54(const wchar_t*);
extern "C" void SetPanelBounds_1404C3930(Panel*, int, int, int, int);

static DECOMP_FORCEINLINE int GetInt(KeyValues* config, const char* name, int fallback, int zero)
{
    const KeyValues* value = FindKey_1404744E0(config, name, false);
    if (value)
    {
        switch (value->type)
        {
        case 1: return ToInt_1411ADD80(value->text);
        case 3: return static_cast<int>(value->number);
        case 5: return WideToInt_1411ADD54(value->wideText);
        case 7: return zero;
        default: return value->integer;
        }
    }
    return fallback;
}
}

// @decomp va=0x1406e4e00 symbol=InitVGuiScreenPanel status=cleaned name=CVGuiScreenPanel::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitVGuiScreenPanel(Panel* panel, KeyValues* config, Entity** owner)
{
    const char* resourceName = GetString_140474AE0(config, "resfile", "");
    u64 zero64;
    _addcarry_u64(0, 0, 0, &zero64);
    const auto zero = static_cast<int>(zero64);
    if (*resourceName != static_cast<char>(zero))
    {
        void* resource = GetResource_1406E1330(resourceName);
        panel->methods->SetProportional(panel, true);
        panel->methods->LoadSettings(panel, resourceName, nullptr, resource, reinterpret_cast<void*>(static_cast<uintptr_t>(zero64)));
    }
    int width = GetInt(config, "pixelswide", 240, zero);
    int height = GetInt(config, "pixelshigh", 160, zero);
    if (width <= 0 || height <= 0)
        return false;

    if (owner)
    {
        panel->screenHandle = *owner ? (*owner)->handle : -1;
        Screen* screen = RuntimeCast_14119FA5C(*owner, 0, &g_EntityType_142888A58, &g_ScreenType_14288A9D0, zero);
        if (screen)
            screen->acceptsInput = GetInt(config, "acceptsinput", 1, zero) != 0;
    }

    width = g_SchemeManager_14D40B3A8->methods->Scale(g_SchemeManager_14D40B3A8, width);
    height = g_SchemeManager_14D40B3A8->methods->Scale(g_SchemeManager_14D40B3A8, height);
    SetPanelBounds_1404C3930(panel, 0, 0, width, height);
    return true;
}

