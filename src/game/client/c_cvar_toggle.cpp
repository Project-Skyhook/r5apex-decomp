// @decomp-ltcg
#include "tier0/memalloc.h"

namespace
{
struct Variable
{
    byte pad[0x6c];
    int value;
};

struct ConVar
{
    byte pad[0x48];
    Variable* parent;
};

struct ToggleButton
{
    struct Methods
    {
        byte pad[0x8f0];
        void (*SetSelected)(ToggleButton*, bool);
    }* methods;
    byte pad08[0x490];
    char* name;
    bool value;
};

struct Cvar
{
    struct Methods
    {
        byte pad[0x80];
        ConVar* (*FindVar)(Cvar*, const char*);
    }* methods;
};

struct KeyValues;
extern "C" void Button_ApplySettings_140499450(void*, KeyValues*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" char* Duplicate_1401B3310(const char*);
extern "C" Cvar* g_Cvar_14D40B300;
}

// @decomp va=0x1409238d0 symbol=ApplyToggleSettings_1409238D0 status=cleaned name=CCvarToggleCheckButton::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyToggleSettings_1409238D0(ToggleButton* self, KeyValues* settings)
{
    Button_ApplySettings_140499450(self, settings);
    const char* name = GetString_140474AE0(settings, "cvar_name", "");
    const char* value = GetString_140474AE0(settings, "cvar_value", "");
    if (!Compare_140466D30(name, ""))
        return;

    if (self->name)
        MemAlloc_Get()->FreeImpl(self->name);

    self->name = name ? Duplicate_1401B3310(name) : nullptr;
    if (Compare_140466D30(value, "1"))
        self->value = false;
    else
        self->value = true;
    ConVar* var = g_Cvar_14D40B300->methods->FindVar(g_Cvar_14D40B300, self->name);
    if (var)
    {
        if (var->parent->value)
            self->methods->SetSelected(self, true);
        else
            self->methods->SetSelected(self, false);
    }
}
