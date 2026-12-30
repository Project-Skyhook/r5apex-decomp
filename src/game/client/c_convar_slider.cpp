// @decomp-flags /fp:precise
#include "tier1/convar_ref.h"

using namespace ConsoleVariable;
namespace
{
struct Slider
{
    struct Methods
    {
        void* pad[0x778 / 8];
        void (*SetValue)(Slider*, int, bool);
        int (*GetValue)(Slider*);
        void* reserved[(0x808 - 0x788) / 8];
        void (*Finish)(Slider*);
        void (*UpdateRange)(Slider*);
        void (*UpdateTicks)(Slider*);
        void (*UpdateText)(Slider*);
    }* methods;
    byte pad[0x300 - 8];
    float value;
    int position;
    int reserved;
    float initial;
    char name[1];
};
}

// @decomp va=0x140922de0 symbol=Slider_ReadConVar_140922DE0 status=cleaned name=Slider::ReadConVar subsys=client_entities
extern "C" DECOMP_NOINLINE void Slider_ReadConVar_140922DE0(Slider* self)
{
    ConVar* var = g_Cvars_14D40B348
        ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, self->name)
        : &g_EmptyCvar_141F0A360;
    IConVar* obj = var;
    if (!obj)
        obj = &g_EmptyCvar_141F0A360;
    if (obj == &g_EmptyCvar_141F0A360)
    {
        if (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F)
            g_WarnMissing_1427D7D3F = false;
        return;
    }
    float value = static_cast<ConVar*>(obj)->number;
    if (value != self->value)
    {
        self->value = value;
        self->initial = value;
        self->methods->SetValue(self, int(value * 100.0f), true);
        self->position = self->methods->GetValue(self);
    }
    self->methods->UpdateRange(self);
    self->methods->UpdateTicks(self);
    self->methods->UpdateText(self);
    self->methods->Finish(self);
}
