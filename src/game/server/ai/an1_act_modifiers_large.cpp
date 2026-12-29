// Server AI ActiveActModifiersDataOps helper: save act modifiers.
#include "tier0/platform.h"

namespace
{
struct Modifiers
{
    short symbols[36];
    long long count;
};
struct Field { Modifiers* modifiers; };
struct Save
{
    struct Methods
    {
        void* slots[12];
        void (*WriteInt)(Save*, int*, int);
        void* pad[22 - 13];
        void (*WriteString)(Save*, const char*);
    }* methods;
};
extern "C" const char* GetName_14033E200(short*);
}

// @decomp va=0x140ea5460 symbol=SaveActModifiers_140EA5460 status=cleaned name=ActiveActModifiersDataOps::vfunc_0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveActModifiers_140EA5460(void*, Field& field, Save* save)
{
    Modifiers* mods = field.modifiers;
    int count = int(mods->count);
    save->methods->WriteInt(save, &count, 1);
    for (int i = 0; i < count; ++i)
    {
        save->methods->WriteString(save, GetName_14033E200(&mods->symbols[i]));
    }
}
