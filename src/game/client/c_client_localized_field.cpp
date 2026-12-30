#include "tier0/platform.h"

namespace
{
struct Descriptor { byte reserved[0x18]; int size; };
struct Field
{
    byte reserved[32];
    const char* key;
    byte gap[16];
    Descriptor* description;
};
struct Localization
{
    struct Methods
    {
        void* reserved[0x440 / 8];
        const char* (*Find)(Localization*, const char*);
    }* methods;
};
struct Engine
{
    struct Methods
    {
        void* reserved[5];
        void (*Notify)(Engine*, const char*);
    }* methods;
};
extern "C" Localization* g_Loc_14D40B378;
extern "C" Engine* g_Engine_14D415040;
}

// @decomp va=0x140632750 symbol=CopyLocalizedField_140632750 status=cleaned name=CopyLocalizedField subsys=client_entities
extern "C" DECOMP_NOINLINE void CopyLocalizedField_140632750(Field* self, int, char* out)
{
    const char* text = g_Loc_14D40B378->methods->Find(g_Loc_14D40B378, self->key);
    g_Engine_14D415040->methods->Notify(g_Engine_14D415040, text);
    if (self->description->size > 0)
    {
        for (int i = 0; i < self->description->size - 1; ++i)
        {
            out[i] = self->key[i];
            if (!out[i])
                break;
        }
        out[self->description->size - 1] = 0;
    }
}
