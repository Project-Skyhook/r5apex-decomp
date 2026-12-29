// Client entities: removes a C_EntityDissolve instance from the active effects list.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct DissolveEffect
{
    virtual ~DissolveEffect();
};
struct Dissolve
{
    byte pad[0xA68];
    DissolveEffect* effect;
};
struct Effects
{
    DissolveEffect** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(DissolveEffect* effect)
    {
        int i = 0;
        if (i >= count)
            return -1;
        DissolveEffect** current = entries;
        for (; i < count; ++i, ++current)
            if (*current == effect)
                return i;
        return -1;
    }
};

extern "C" Effects g_Effects_165710CC0;
extern "C" void* Move_14119E100(void*, const void*, size_t);
extern "C" void BaseRemove_140621D70(Dissolve*);
}

// @decomp va=0x140631fd0 symbol=EntityDissolve_Remove status=cleaned name=C_EntityDissolve::Remove subsys=client_entities
extern "C" void EntityDissolve_Remove(Dissolve* self)
{
    auto effect = self->effect;
    if (self->effect)
    {
        effect = self->effect;
        auto& list = g_Effects_165710CC0;
        int index = list.Find(effect);
        if (index != -1)
        {
            s64 remaining = list.count - index - 1;
            if (remaining > 0)
                Move_14119E100(&list.entries[index], &list.entries[index + 1], remaining * sizeof(DissolveEffect*));
            --list.count;
        }
        delete effect;
        self->effect = nullptr;
    }
    BaseRemove_140621D70(self);
}

