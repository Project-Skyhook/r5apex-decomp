#include "game/server/entity_output_variant.h"
#include "game/server/server_random.h"

namespace
{
using EntityOutput::Variant;
struct Group
{
    byte pad[0xb10];
    byte** entries;
    byte gap[0x10];
    int count;
    byte gap2[0xc8c - 0xb2c];
    int current;
};
extern "C" void Fire_140D0D140(void*, Variant, byte*, byte*, float);
}

// @decomp va=0x140e13950 size=332 symbol=SelectRandomTarget_140E13950 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* SelectRandomTarget_140E13950(Group* self, byte* activator)
{
    if (!self->count)
        return nullptr;
    auto& rng = ServerRandom::g_Random_14241D000;
    int index = rng.methods->RandomInt(&rng, 1, 3) + self->current;
    while (index >= self->count)
        index -= self->count;
    int first = index;
    do
    {
        byte* candidate = self->entries[index];
        using Check = bool (*)(byte*, byte*);
        if ((*reinterpret_cast<Check**>(candidate))[0x898 / 8](candidate, activator))
            break;
        if (++index >= self->count)
            index = 0;
    } while (index != first);
    Variant value;
    byte* chosen = self->entries[index];
    Fire_140D0D140(chosen + 0xb10, value, activator, chosen, 0.f);
    self->current = index;
    return self->entries[index];
}
