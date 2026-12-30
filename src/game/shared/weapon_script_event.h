#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace WeaponScriptEvent
{
struct ScriptManager
{
    void** vtbl;
};
struct Callback
{
    void* object;
    void* args;
};
extern "C" int HashThreeWords_140C40FC0(int, int, int);
extern "C" void ScriptCall_141055BF0(void*, void*, void*, int, void*, void*);

template<class Weapon>
static FORCEINLINE void Fire(Weapon* self)
{
    if (!self->event)
        return;

    struct ScriptVal
    {
        union {
            uint64_t value;
            uint32_t count;
        };
        uint32_t pad;
        uint32_t type;
    };

    ScriptVal tmp;
    u32 count = self->count;
    u32 handle = Weapon::Handle();
    _ReadWriteBarrier();
    // Keep the optional callback slots clear across the script instance lookup.
    Callback empty = {};
    tmp.type = 0x50000;
    tmp.count = count;

    if (handle != 0xFFFFFFFFu)
        Weapon::Select(handle);

    ScriptVal args[2];
    void* instance = self->GetInstance();
    args[0].type = 0x230000;
    args[0].value = reinterpret_cast<uint64_t>(instance);
    args[1] = tmp;
    ScriptCall_141055BF0(Weapon::EventManager(), self->event, args, 2, empty.object, empty.args);
}
}
