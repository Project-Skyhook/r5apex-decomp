// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: PlayerMelee_RegisterScriptFunctions implementation.
#include "tier0/platform.h"

namespace ServerMeleeScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type;
    Arguments args;
    void (*callback)();
};

extern "C" void Constant_1410572A0(void*, const char*, int);
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140FE3340();
extern "C" void Callback_140FDFBC0();
extern "C" void Callback_140FDFC00();
extern "C" void Callback_140FE3290();
extern "C" void Callback_140FE3200();
extern "C" void Callback_140FE3170();
extern "C" void Register_141058EA0(void*, Entry*, const void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

// @decomp va=0x140fa53d0 symbol=PlayerMelee_RegisterScriptFunctions_140FA53D0 status=cleaned name=PlayerMelee_RegisterScriptFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayerMelee_RegisterScriptFunctions_140FA53D0(void* vm)
{
    using namespace ServerMeleeScript;
    {
        static Entry entry;
        entry.type = 13;
        entry.args.count = 0;
        entry.help = "Do a lunge cone trace returning the target closest to center of screen";
        entry.returnType = "entity";
        entry.params = "entity player, entity meleeWeapon, int callback";
        entry.name = "PlayerMelee_LungeConeTrace";
        entry.native = "PlayerMelee_LungeConeTrace";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140FE3340;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.flags = 0;
        entry.help = "Returns an array of entities that are inside a cone and visible to the player";
        entry.returnType = "array< VisibleEntityInCone >";
        entry.params = "entity playerTitan, entity meleeWeapon";
        entry.name = "PlayerMelee_FindVisibleEntitiesInCone";
        entry.native = "SHARED_SCRIPT( PlayerMelee_FindVisibleEntitiesInCone )";
        entry.paramCount = 0;
        entry.callback = Callback_140FDFBC0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.flags = 0;
        entry.help = "Do a trace for potential melee targets in front of player. Returns a table with keys 'entity' and 'position', which is the hit entity and position";
        entry.returnType = "table";
        entry.params = "entity player, float range, bool functionref( entity attacker, entity target ) isValidTargetFunc";
        entry.name = "PlayerMelee_AttackTrace";
        entry.native = "SHARED_SCRIPT( Script_PlayerMelee_AttackTrace )";
        entry.paramCount = 0;
        entry.callback = Callback_140FDFC00;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Casts a slightly smaller version of the player's bounding box to see if they can reach target";
        entry.name = "PlayerMelee_IsExecutionReachable";
        entry.native = "Script_PlayerMelee_IsExecutionReachable";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 1);
        entry.callback = Callback_140FE3290;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }

    Constant_1410572A0(vm, "LUNGE_IGNORE", 0);
    Constant_1410572A0(vm, "LUNGE_FORWARD", 1);
    Constant_1410572A0(vm, "LUNGE_STOP", 2);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_NONE", 0);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_KICK_ATTACK", 1);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_EVISCERATE_ATTACK", 2);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_EXECUTION_PREDICTED", 3);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_EXECUTION", 4);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_MELEE_JAB", 5);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_DASH_PUNCH", 6);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_EXECUTION_PREDICTED", 7);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_EXECUTION", 8);
    Constant_1410572A0(vm, "SHARED_CB_IS_VALID_MELEE_EXECUTION_TARGET", 33);
    Constant_1410572A0(vm, "SHARED_CB_IS_VALID_MELEE_ATTACK_TARGET", 34);

    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Start lag compensation for a specific target only";
        entry.signature = nullptr;
        entry.name = "PlayerMelee_StartLagCompensateTarget";
        entry.native = "PlayerMelee_StartLagCompensateTarget";
        entry.code = 0;
        entry.type = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3200;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }

    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "End lag compensation";
        entry.signature = nullptr;
        entry.name = "PlayerMelee_FinishLagCompensateTarget";
        entry.native = "PlayerMelee_FinishLagCompensateTarget";
        entry.code = 0;
        entry.type = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3170;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
