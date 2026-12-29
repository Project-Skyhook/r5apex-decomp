#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad[2];
        void (*SetPos)(Manager*, void*, int, int);
        void (*GetPos)(Manager*, void*, int&, int&);
        void* skip[7];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int&, int&);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;

extern "C" byte Invalid_1423323C0[];
extern "C" double ToDouble_1411B2F0C(const char*);
struct Value
{
    byte pad[0x50];
    const char* text;
};
struct ConVar
{
    byte pad[0x48];
    Value* parent;
};
struct Reference
{
    void* methods;
    ConVar* variable;
    FORCEINLINE float Read()
    {
        return float(ToDouble_1411B2F0C(variable->parent->text));
    }
};
struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        byte pad8[0x130 - 0x8];
        void (*SetVisible)(Panel*, bool);
        byte pad138[0x1f8 - 0x138];
        bool (*IsVisible)(Panel*);
    }* methods;
    byte pad[0x2e8 - 8];
    Panel* track;
    Panel* thumb;
    byte gap[0x18];
    bool inverted;
    byte spare[7];
    float low;
    float high;
    float value;
    byte reserved[12];
    Reference* fallback;
    Reference* current;
    byte data[0x24];
    int inset;

    FORCEINLINE void GetSize(int& w, int& h)
    {
        auto* m = Manager_14D40B358;
        m->methods->GetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetSize(int w, int h)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetSize(m, methods->GetHandle(this), w, h);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* m = Manager_14D40B358;
        m->methods->SetPos(m, methods->GetHandle(this), x, y);
    }
};
#pragma float_control(precise, on, push)
static FORCEINLINE float Clamp(float fraction)
{
    float result = 0.0f;
    if (!(fraction < 0.0f))
        result = 1.0f < fraction ? 1.0f : fraction;
    return result;
}
#pragma float_control(pop)
extern "C" void UpdateSlider_14094FF80(Panel*, float);
}

// @decomp va=0x14094e240 symbol=LayoutSlider_14094E240 status=cleaned name=LayoutSlider subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void LayoutSlider_14094E240(Panel* self)
{
    if (self->track)
    {
        int first, second, unusedFirst, unusedSecond;
        self->GetSize(unusedFirst, first);
        int y = first / 2;
        self->track->GetSize(unusedSecond, second);
        unsigned position;
        _subborrow_u32(0, y, second / 2, &position);
        y = position;
        self->GetSize(first, unusedFirst);
        int width = first;
        self->track->GetSize(second, unusedSecond);
        int x = self->inset - second + width;
        self->track->SetPos(x, y);

        if (self->thumb)
        {
            float value;
            if (self->current && self->current->methods != Invalid_1423323C0)
                value = self->current->Read();
            else if (self->fallback && self->fallback->methods != Invalid_1423323C0)
                value = self->fallback->Read();
            else
                value = self->high;
            float fraction = (value - self->low) / (self->high - self->low);
            fraction = Clamp(fraction);
            if (self->inverted)
                fraction = 1.0f - fraction;
            self->track->GetSize(first, unusedFirst);
            int trackWidth = first;
            self->thumb->GetSize(second, unusedSecond);
            int thumbX = int(x + trackWidth * fraction - second / 2);
            self->thumb->SetPos(thumbX, 0);
            self->thumb->methods->SetVisible(self->thumb, self->methods->IsVisible(self));
        }
        self->track->methods->SetVisible(self->track, self->methods->IsVisible(self));
    }
    else if (self->thumb)
        self->thumb->methods->SetVisible(self->thumb, false);
    UpdateSlider_14094FF80(self, self->value);
}
