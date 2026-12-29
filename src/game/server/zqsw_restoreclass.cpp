// @decomp-ltcg
// Restore an entity from its network class name, reserving a free slot for players.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace RestoreClass
{
struct Entity
{
    byte pad[0x58];
    short slot;
    byte gap[0x78 - 0x5a];
    const char* name;
};
struct Result { void* methods; Entity* entity; };
struct Factory
{
    virtual void Reserved() = 0;
    virtual Result* Create(const char*) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual const char* Lookup(const char*) = 0;
};
struct Engine
{
    struct Table
    {
        byte pad[0x1f0];
        bool (*Check)(Engine*, int);
    }* v;
};
struct Slots { byte pad[0x40]; short flags[0x4000]; };
struct Globals { byte pad[0x78]; Slots* data; };
struct Setting { byte pad[0x6c]; int enabled; };
extern "C" Globals* globals_14D4EC368;
extern "C" Engine* engine_14D4EC388;
extern "C" Setting* setting_1423CB108;
extern "C" bool restoring_14D4EBF4D;
extern "C" short requested_14172A654;
extern "C" short forced_141725748;
extern "C" const char* skip_14131B610[];
extern "C" Factory* Factory_140E36520();
extern "C" void Register_140D37B30(int, Entity*);
extern "C" void Setup_140CCCE10(Entity*);
extern "C" bool Check_140D54FE0(const char*);
extern "C" void Spawn_140E39180(Entity*);
// The optimized registration call passes only the entity in RDX.
static DECOMP_NOINLINE void Register(int, Entity* entity)
{
    Register_140D37B30(-1, entity);
}
static FORCEINLINE Entity* Create(const char* name)
{
    Result* result = Factory_140E36520()->Create(name);
    forced_141725748 = -1;
    return result ? result->entity : nullptr;
}
// Preserve the pointer live ranges around the slot and classname checks.
template<typename T> static FORCEINLINE T* Ptr(T* p)
{
    u64 address;
    _addcarry_u64(0, 0, u64(p), &address);
    return (T*)address;
}
}
using namespace RestoreClass;

// @decomp va=0x140d5e800 symbol=RestoreClass_140D5E800 status=matched name=CServerGameEnts::vfunc_21 subsys=server_and_world
extern "C" DECOMP_NOINLINE int RestoreClass_140D5E800(void*, const char* name)
{
    if (!strcmp(name, "CPlayer"))
    {
        for (int i = 0; i < 0x4000; ++i)
        {
            if (globals_14D4EC368->data->flags[short(i)])
                continue;
            restoring_14D4EBF4D = true;
            requested_14172A654 = short(i);
            Entity* player = nullptr;
            Result* result = Factory_140E36520()->Create("player");
            forced_141725748 = -1;
            if (result)
            {
                player = result->entity;
                Register(-1, player);
            }
            // The player factory is assumed to succeed on this path.
            if (engine_14D4EC388->v->Check(engine_14D4EC388, Ptr(player)->slot - 1))
                Setup_140CCCE10(player);
            restoring_14D4EBF4D = false;
            return u16(i);
        }
        return -1;
    }
    const char* classname = Factory_140E36520()->Lookup(name);
    restoring_14D4EBF4D = true;
    short slot = -1;
    Entity* other = classname ? Create(classname) : nullptr;
    other = Ptr(other);
    if (other && setting_1423CB108->enabled)
    {
        const char* text = other->name ? other->name : "";
        if (!Check_140D54FE0(text))
        {
            unsigned i = 0;
            for (const char* test; (test = skip_14131B610[i]) != nullptr; )
            {
                if (!strcmp(test, text))
                    goto skip;
                ++i;
            }
            Spawn_140E39180(other);
        }
    }
skip:
    restoring_14D4EBF4D = false;
    if (other) slot = other->slot;
    return u16(slot);
}
