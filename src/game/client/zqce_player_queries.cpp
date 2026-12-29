// Client entities: implements ScriptPlayers, ScriptPlayersFiltered.
#include "tier0/platform.h"

namespace
{
struct Value
{
    int type;
    int flags;
    union { int integer; float number; void* object; };
};
struct Shared
{
    byte pad[0x4428];
    void* handler;
    byte pad2[8];
    int error;
};
struct VM
{
    byte pad[0x58];
    Value* args;
    Shared* shared;
};
struct Player
{
    byte pad[0x3f0];
    int team;
    byte pad2[0x730 - 0x3f4];
    bool excluded;
    byte pad3[0x2240 - 0x731];
    byte* data;
};
struct Entity
{
    struct Table { void* slots[170]; Player* (*GetPlayer)(Entity*); }* methods;
};
struct Handle
{
    struct Table { void* slots[6]; Entity* (*GetEntity)(Handle*); }* methods;
};
struct Slot
{
    Handle* handle;
    byte pad[24];
};
struct Globals
{
    byte pad[0x34];
    int maxPlayers;
};
extern "C" Slot g_Entities_141F33F58[];
extern "C" Globals* g_Globals_14171F448;
extern "C" u32 g_FieldOffset_1423880E0;
extern "C" void NewArray_141062040(VM*, int);
extern "C" bool MatchesTeam_14082D8A0(int, int);
extern "C" const Value* GetScriptObject_1407D9330(Player*);
extern "C" void PushValue_141065150(VM*, Value*);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void HandleError_141055B50(void*, VM*);

static FORCEINLINE Player* GetPlayer(s64 i, int n, Slot* forward, Slot* reverse, int limit)
{
    if (i < 1 || n > limit)
        return nullptr;
    Slot* slot;
    if (i <= -2)
        slot = reverse;
    else if (i < 0)
        return nullptr;
    else
        slot = forward;
    auto* handle = slot->handle;
    if (!handle)
        return nullptr;
    auto* entity = handle->methods->GetEntity(handle);
    return entity ? entity->methods->GetPlayer(entity) : nullptr;
}

template<bool filter>
static FORCEINLINE int Players(VM* vm)
{
    auto& arg = vm->args[1];
    // The script binding expects a numeric team argument.
    int team;
    if (arg.type & 0x4000000)
        team = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    NewArray_141062040(vm, 0);
    int i = 1;
    int limit = g_Globals_14171F448->maxPlayers;
    if (i <= limit)
    {
        Slot* forward = &g_Entities_141F33F58[1];
        Slot* reverse = &g_Entities_141F33F58[16381];
        s64 index = i;
        do
        {
            auto* player = GetPlayer(index, i, forward, reverse, limit);
            if (!player || !MatchesTeam_14082D8A0(team, player->team))
                continue;
            int state = *reinterpret_cast<int*>(player->data + g_FieldOffset_1423880E0);
            if ((state & ~6) || state == 6 || (filter && player->excluded))
                continue;
            if (const auto* obj = GetScriptObject_1407D9330(player))
            {
                alignas(16) Value value = *obj;
                PushValue_141065150(vm, &value);
                Append_1410621F0(vm, -2);
            }
        } while (++i, ++index, --reverse, ++forward, i <= (limit = g_Globals_14171F448->maxPlayers));
    }
    if (!vm->shared->error)
        return 1;
    HandleError_141055B50(vm->shared->handler, vm);
    return -1;
}
}

// @decomp va=0x1408ef5e0 symbol=ScriptPlayers_1408EF5E0 status=cleaned name=ScriptPlayers subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptPlayers_1408EF5E0(VM* vm)
{
    return Players<false>(vm);
}

// @decomp va=0x1408ef930 symbol=ScriptPlayers_1408EF930 status=cleaned name=ScriptPlayersFiltered subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptPlayers_1408EF930(VM* vm)
{
    return Players<true>(vm);
}
