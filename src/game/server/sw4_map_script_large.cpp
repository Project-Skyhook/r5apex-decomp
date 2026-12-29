// Server CVScriptServerGameSystem helper: server map init.
// @decomp-ltcg
#include "vscript/script_numeric.h"

namespace ServerMap
{
using namespace ScriptNumeric;
struct System
{
    byte pad[0x18];
    float time;
    bool active, pending;
};
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad1[0x70 - 0x14];
    int loadType;
};
struct Script
{
    void* methods;
    VM* vm;
    byte pad[0x28];
    int context;
};
struct Callback { Value value; int flags; };
struct Entry
{
    const char* name;
    const char* signature;
    bool enabled;
    Callback* callback;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};
extern Globals* globals_14D4EC368;
extern Script* script_14D4EA680;
extern Allocator* allocator_14D40B538;
extern Allocator* CreateAllocator_140462930();
extern bool restricted_14D4EBF1A;
extern int Lookup_141063F90(VM*, const char*, Value*, const char*);
extern Value* Resolve_14105AAD0(Value*, VM*, const char*, void*);
extern void Release_140B34440(byte*, Value*);
extern Value null_142348B20;

static DECOMP_NOINLINE void Bind_140C6FC90(Script*, Entry* entries, int count)
{
    auto script = script_14D4EA680;
    const bool restricted = restricted_14D4EBF1A && script->context != 2;
    for (int i = 0; i < count; ++i)
    {
        Entry& entry = entries[i];
        Callback* callback = nullptr;
        if (!restricted || entry.enabled)
        {
            VM* vm = script->vm;
            Value value;
            if (Lookup_141063F90(vm, entry.name, &value, entry.signature) < 0)
            {
                Value result;
                value = *Resolve_14105AAD0(&result, vm, entry.name, nullptr);
                if (value.type != 0x8000100)
                {
                    if (value.type & 0x8000000)
                        Release_140B34440(reinterpret_cast<byte*>(vm->shared) + 0x4050, &value);
                    value = null_142348B20;
                }
            }
            if (value.type != 0x1000001)
            {
                if (!allocator_14D40B538)
                    allocator_14D40B538 = CreateAllocator_140462930();
                callback = static_cast<Callback*>(allocator_14D40B538->Allocate(sizeof(Callback)));
                callback->value = value;
                callback->flags = 0;
            }
        }
        entry.callback = callback;
    }
}

struct Context { byte pad[0x14]; float time; };
extern Context* contexts_14131FFD0[];
extern Entry common_141725BC0[54], server_141729030[82];
extern u64 state_1695075D8;
extern byte buffer_169509820[8000];
struct Settings { int values[5]; };
struct Group { Settings settings; byte pad[0x108 - 20]; };
extern Group groups_1695091F0[5];
extern Settings defaults_16950CFC0[5];
extern void* Clear_14119FFD0(void*, int, size_t);
extern void* Find_141055900(Script*, const char*, const char*, bool);
extern void Warning_140464C60(const char*, ...);
extern bool Run_1410559F0(Script*, const char*);
extern int registration_1427B6928;
struct Manager
{
    struct Methods
    {
        void* pad[56];
        void (*Finish)(Manager*, int, bool);
        void* reserved;
        void (*Begin)(Manager*, int, bool);
    }* methods;
};
extern Manager* manager_14D40B328;
}
using namespace ServerMap;

// @decomp va=0x140e51750 symbol=ServerMapInit_140E51750 status=cleaned name=CVScriptServerGameSystem::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerMapInit_140E51750(System* self)
{
    self->time = -3.402823466e38f;
    self->active = false;
    self->pending = false;
    auto script = script_14D4EA680;
    auto index = *reinterpret_cast<int*>(reinterpret_cast<byte*>(script->vm->shared) + 0x4430);
    contexts_14131FFD0[index]->time = globals_14D4EC368->time;
    if (globals_14D4EC368->loadType == 1)
    {
        Bind_140C6FC90(script, common_141725BC0, 54);
        Bind_140C6FC90(script, server_141729030, 82);
        return;
    }

    state_1695075D8 = 0;
    Clear_14119FFD0(buffer_169509820, 0, sizeof(buffer_169509820));
    Clear_14119FFD0(groups_1695091F0, 0, sizeof(groups_1695091F0));
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            groups_1695091F0[i].settings.values[j] = defaults_16950CFC0[i].values[j];

    if (Find_141055900(script, "ClientCodeCallback_MapSpawn", "void functionref()", false))
        Warning_140464C60("Found ClientCodeCallback_MapSpawn in server script. Did you mean CodeCallback_MapSpawn?");
    Run_1410559F0(script_14D4EA680, "CodeCallback_PreMapInit");
    bool spawned = Run_1410559F0(script_14D4EA680, "CodeCallback_MapSpawn");
    if (spawned)
    {
        Run_1410559F0(script_14D4EA680, "CodeCallback_MapInit");
        Run_1410559F0(script_14D4EA680, "CodeCallback_MyScriptInit");
        Run_1410559F0(script_14D4EA680, "CodeCallback_MatchSettingsLocked");
    }
    if (registration_1427B6928 == 2)
        registration_1427B6928 = 4;
    if (spawned)
    {
        Bind_140C6FC90(script_14D4EA680, common_141725BC0, 54);
        Bind_140C6FC90(script_14D4EA680, server_141729030, 82);
    }
    manager_14D40B328->methods->Begin(manager_14D40B328, 1, true);
    manager_14D40B328->methods->Finish(manager_14D40B328, 1, true);
}
