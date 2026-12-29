#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Handle { unsigned id; };
struct Button
{
    struct Methods
    {
        void* slots[203];
        bool (*Visible)(Button*);
    }* methods;
    byte pad[0x278];
    Handle handle;
};
struct Setting { byte pad[0x68]; float number; int integer; };
struct Slot { Setting* data; u64 extra; };
struct Variable { void* methods; Slot slots[4]; };
struct Slider
{
    byte pad[0x2e0];
    Button* button;
    byte gap[0x2c];
    int mode;
    byte reserved[24];
    Variable* variable;
};
struct Entry { void* value; byte pad[32]; };
struct Target { void* value; u64 flags; };
extern "C" byte empty_1423323C0[];
extern "C" int slot_14D4DCF8C;
extern "C" void Format_1404FE3F0(char*, const char*, ...);
extern "C" bool Valid_140937EF0(Handle*, Button*);
extern "C" Entry entries_1646E4688[];
extern "C" const char** (*Field_14D4109F0)(Target*, const char*, void*, byte);
extern "C" char fallback_141721B90[];
extern "C" byte strings_1647148A8[];
extern "C" const char* Acquire_1407A1BF0(void*, const char*);
extern "C" void Release_1407A1D70(void*, const char*);
static FORCEINLINE bool Bound(Variable* var)
{
    return var && var->methods != empty_1423323C0;
}
}

// @decomp va=0x14094FF80 symbol=Hud_SliderText_14094FF80 status=cleaned name=HudSlider::UpdateButtonText subsys=hud_and_rui
extern "C" void Hud_SliderText_14094FF80(Slider* self, float value)
{
    if (!self->button || !self->button->methods->Visible(self->button) || !self->mode)
        return;
    char text[16];
    auto var = self->variable;
    switch (self->mode)
    {
    case 1:
        Format_1404FE3F0(text, "%d", Bound(var) ? var->slots[slot_14D4DCF8C].data->integer : int(value));
        break;
    case 2:
        Format_1404FE3F0(text, "%.1f", Bound(var) ? var->slots[slot_14D4DCF8C].data->number : value);
        break;
    case 3:
        Format_1404FE3F0(text, "%d%%", int((Bound(var) ? var->slots[slot_14D4DCF8C].data->number : value) * 100.0f));
        break;
    default:
        *text = 0;
    }

    auto handle = &self->button->handle;
    if (!Valid_140937EF0(handle, self->button) || handle->id == ~0u)
        return;
    auto object = entries_1646E4688[handle->id & 0xfff].value;
    if (!object)
        return;
    Target target = {object, u64(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)))};
    if (auto field = Field_14D4109F0(&target, "buttonText", nullptr, 1))
    {
        const char* replacement;
        if (!*text)
            replacement = fallback_141721B90 + 25;
        else
        {
            replacement = Acquire_1407A1BF0(strings_1647148A8, text);
            if (!replacement)
                replacement = fallback_141721B90;
        }
        if (u64(*field) - u64(fallback_141721B90) >= 26)
            Release_1407A1D70(strings_1647148A8, *field);
        *field = replacement;
    }
}
