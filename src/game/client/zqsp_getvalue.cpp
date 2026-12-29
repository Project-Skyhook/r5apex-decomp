// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Variable
{
    const char* name;
    unsigned group;
    int type, index, timer;
    float low, high;
    byte tail[24];
};
struct Clock
{
    byte pad[16];
    float current;
};
extern "C" Clock* Globals_14171F448;
extern "C" Variable Variables_1685A01A0[];
extern "C" Object* Resolve_14088B0F0(void*, Variable*);
extern "C" float Evaluate_140889800(Variable*, int, int, float, float);
}

// @decomp va=0x14088b250 symbol=GetValue_14088B250 status=cleaned name=GetValue subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetValue_14088B250(void* self, int index, float* out)
{
    Variable* var = &Variables_1685A01A0[index];
    if (!var->name || var->group >= 5)
        return false;

    Object* obj = Resolve_14088B0F0(self, var);
    if (!obj)
        return false;

    switch (var->type)
    {
    case 0:
        *out = Call<0x748, bool>(obj, var->index) ? 1.f : 0.f;
        break;
    case 1:
    {
        int value = Call<0x750, u16>(obj, var->index);
        *out = float(unsigned(value) >= 512 ? int(value) - 1024 : int(value));
        break;
    }
    case 2:
        *out = float(Call<0x750, u16>(obj, var->index));
        break;
    case 3:
        *out = float(Call<0x758, unsigned>(obj, var->index));
        break;
    case 4:
    {
        int value = Call<0x750, u16>(obj, var->index);
        *out = var->low + (var->high - var->low) / 1023.f * value;
        break;
    }
    case 5:
    {
        float time = Call<0x760, float>(obj, var->timer);
        int end = Call<0x750, u16>(obj, var->index + 1);
        int start = Call<0x750, u16>(obj, var->index);
        float current = Globals_14171F448->current;
        *out = Evaluate_140889800(var, _mm_cvtsi128_si32(_mm_cvtsi32_si128(start)), end, time, current);
        break;
    }
    case 6:
        *out = Call<0x760, float>(obj, var->index);
        break;
    case 7:
        return false;
    }
    return true;
}
