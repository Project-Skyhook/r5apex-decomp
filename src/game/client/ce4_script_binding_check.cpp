#include <string.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptBinding_IsValid.
// ---------------------------------------------------------------------------

namespace
{
struct ScriptEntity;

struct EntitySlot
{
    ScriptEntity* entity;
    unsigned serial;
    byte reserved[20];
};

struct ScriptBinding
{
    byte reserved[8];
    int kind;
    unsigned handle;
    struct Value
    {
        void* handle;
        u64 data;
    } value;
};

extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];
extern "C" void* GetScriptInstance_1407D9330(ScriptEntity*);
}

// @decomp va=0x140782ff0 symbol=ScriptBinding_IsValid_140782FF0 status=cleaned name=ScriptBinding_IsValid subsys=client_entities
extern "C" DECOMP_NOINLINE bool ScriptBinding_IsValid_140782FF0(const ScriptBinding* binding)
{
    void* value = nullptr;
    switch (binding->kind)
    {
    case 1:
    case 3:
    {
        ScriptBinding::Value copied;
        memcpy(&copied, &binding->value, sizeof(copied));
        value = static_cast<void* volatile&>(copied.handle);
        break;
    }
    case 2:
    {
        const unsigned handle = binding->handle;
        if (handle != 0xffffffffu)
        {
            const EntitySlot& entry = g_ClientEntitySlots_141F33F58[static_cast<unsigned short>(handle)];
            if (entry.serial == handle >> 16 && entry.entity)
                value = GetScriptInstance_1407D9330(entry.entity);
        }
        break;
    }
    }
    return value != nullptr;
}

