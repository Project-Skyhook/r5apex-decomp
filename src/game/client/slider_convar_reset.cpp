#include "tier1/convar_ref.h"

#include <intrin.h>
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
    int initialPosition;
    float initial;
    char name[1];
};
}

// @decomp va=0x140922ef0 symbol=Slider_ResetConVar_140922EF0 status=cleaned name=Slider::ResetConVar subsys=client_entities
extern "C" DECOMP_NOINLINE void Slider_ResetConVar_140922EF0(Slider* self)
{
    ConVarRef ref(self->name);
    int pos = 0;
    if (ref.object == &g_EmptyCvar_141F0A360)
    {
        self->value = 0.0f;
        self->initial = 0.0f;
    }
    else
    {
        float initial = ref.variable->number;
        self->initial = initial;
        int posInput = int(initial * 100.0f);
        unsigned posBits;
        _addcarry_u32(0, static_cast<unsigned>(posInput), 0, &posBits);
        pos = static_cast<int>(posBits);
    }
    self->methods->SetValue(self, pos, true);
    self->position = self->methods->GetValue(self);
    self->initialPosition = self->position;
}
