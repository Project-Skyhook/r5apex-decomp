// Server AI navigation option and check accessors.
#include "tier0/platform.h"

namespace AIUtilities
{
struct Object { void** methods; };
struct NPC : Object
{
    byte base[0x5a00];
    Object* options;
    byte state[0x490];
    float values[2], alternate[2];
};
struct Navigation { byte base[24]; int mode; };
struct Agent : Object
{
    byte base[0x5c20];
    Navigation* navigation;
};
template<int Index, class Ret, class...Args>
static FORCEINLINE Ret Call(Object* obj, Args...args)
{
    using Fn = Ret (*)(Object*, Args...);
    return reinterpret_cast<Fn>(obj->methods[Index])(obj, args...);
}
}
using namespace AIUtilities;

// @decomp va=0x140e860d0 symbol=AI_CheckNavigation status=cleaned name=AI_CheckNavigation subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CheckNavigation(Agent* self)
{
    return Call<85, bool>(self) && self->navigation->mode == 5;
}

// @decomp va=0x140ed5f90 symbol=AI_GetOption_ed5f90 status=cleaned name=AI_GetOption subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float AI_GetOption_ed5f90(NPC* self)
{
    if (self->options)
    {
        float value = Call<14, float>(self->options);
        if (value > 0.0f)
            return value;
    }
    auto item = Call<127, Object*>(self);
    if (item && Call<94, bool>(item))
        return self->alternate[0];
    return self->values[0];
}

// @decomp va=0x140ed5ff0 symbol=AI_GetOption_ed5ff0 status=cleaned name=AI_GetOption subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float AI_GetOption_ed5ff0(NPC* self)
{
    if (self->options)
    {
        float value = Call<15, float>(self->options);
        if (value > 0.0f)
            return value;
    }
    auto item = Call<127, Object*>(self);
    if (item && Call<94, bool>(item))
        return self->alternate[1];
    return self->values[1];
}
