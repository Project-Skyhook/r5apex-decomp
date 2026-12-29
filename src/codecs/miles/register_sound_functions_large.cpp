// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine audio/script layer: registers Miles sound emission script bindings.
#include "tier0/platform.h"

namespace AudioScript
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
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 0x21;
    Arguments args;
    void (*callback)();
};

extern "C" void InitArguments_1401E9980(Arguments*, int, int);

struct RuntimeEntry : Entry
{
    RuntimeEntry()
    {
        InitArguments_1401E9980(&args, 0, 0);
        args.count = 0;
        native = nullptr;
        help = nullptr;
        returnType = nullptr;
        params = nullptr;
        flags = 1;
        optional = 0;
        type = 0x21;
        signature = nullptr;
        code = 0;
    }
};

extern "C" void* g_Script_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_141045480();
extern "C" void CallbackNoSave_141045480();
extern "C" void Callback_1410453A0();
extern "C" void Callback_1410452A0();
extern "C" void Callback_1410451A0();
extern "C" void Callback_1410450C0();
extern "C" void Callback_141044FE0();
extern "C" void Callback_1410446A0();
extern "C" void Callback_141044F00();
extern "C" void Callback_141044E20();
extern "C" void Callback_141044DB0();
extern "C" void Callback_141044D40();
extern "C" void Callback_141044CF0();
extern "C" void Callback_141044C70();
extern "C" void Callback_141044B90();
extern "C" void Callback_141044A90();
extern "C" void Callback_1410449B0();
extern "C" void Callback_1410448D0();
extern "C" void Callback_1410447D0();
extern "C" void Callback_141044740();
extern "C" void Callback_1410446E0();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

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

// @decomp va=0x141042340 symbol=Miles_RegisterSoundFunctions_141042340 status=cleaned name=Miles_RegisterSoundFunctions subsys=audio_and_miles
extern "C" __declspec(noinline) void Miles_RegisterSoundFunctions_141042340()
{
    using namespace AudioScript;
    void* vm = g_Script_14D4EA680;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Plays a given sound on the given entity.";
        entry.name = "EmitSoundOnEntity";
        entry.native = "ScriptEmitSoundOnEntity";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_141045480;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Plays a given sound on the given entity. Doesn't save sound";
        entry.name = "EmitSoundOnEntityNoSave";
        entry.native = "ScriptEmitSoundOnEntityNoSave";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = CallbackNoSave_141045480;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Plays the given sound on the given entity after a given number of seconds.";
        entry.name = "EmitSoundOnEntityAfterDelay";
        entry.native = "ScriptEmitSoundOnEntityAfterDelay";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 1);
        entry.callback = Callback_1410453A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Plays the given sound on the given entity only to a given player, seeking the given number of seconds into it.";
        entry.name = "EmitSoundOnEntityOnlyToPlayerWithSeek";
        entry.native = "ScriptEmitSoundOnEntityOnlyToPlayerWithSeek";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 1);
        entry.callback = Callback_1410452A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Plays the given sound on the given entity except to a given player, seeking the given number of seconds into it.";
        entry.name = "EmitSoundOnEntityExceptToPlayerWithSeek";
        entry.native = "ScriptEmitSoundOnEntityExceptToPlayerWithSeek";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 1);
        entry.callback = Callback_1410451A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Plays a given sound on the given entity only for one team.";
        entry.name = "EmitSoundOnEntityToTeam";
        entry.native = "ScriptEmitSoundOnEntityToTeam";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 5);
        entry.callback = Callback_1410450C0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Plays a given sound on the given entity only for enemies of the given team.";
        entry.name = "EmitSoundOnEntityToEnemies";
        entry.native = "ScriptEmitSoundOnEntityToEnemies";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 5);
        entry.callback = Callback_141044FE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.flags = 0;
        entry.help = "";
        entry.returnType = "float";
        entry.paramCount = 0;
        entry.params = "int teamNumber, vector position, string soundName, entity realmsEntity = null";
        entry.name = "EmitSoundAtPosition";
        entry.native = "ScriptEmitSoundAtPosition";
        entry.callback = Callback_1410446A0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Play a sound in the world only to a given player.";
        entry.name = "EmitSoundAtPositionOnlyToPlayer";
        entry.native = "ScriptEmitSoundAtPositionOnlyToPlayer";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 5);
        Append(entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_141044F00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Play a sound in the world for everyone except to a specific player.";
        entry.name = "EmitSoundAtPositionExceptToPlayer";
        entry.native = "ScriptEmitSoundAtPositionExceptToPlayer";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 5);
        Append(entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_141044E20;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Stops any instances of a certain sound playing on the given entity.";
        entry.name = "StopSoundOnEntity";
        entry.native = "ScriptStopSoundOnEntity";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_141044DB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Sends a preset signal to any instances of a certain sound playing on the given entity.";
        entry.name = "SignalSoundOnEntity";
        entry.native = "ScriptSignalSoundOnEntity";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_141044D40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Stops any instances of a certain sound playing very near the given position.";
        entry.name = "StopSoundAtPosition";
        entry.native = "ScriptStopSoundAtPosition";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 3);
        Append(entry.args, 34);
        entry.callback = Callback_141044CF0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Fades out a sound over time.";
        entry.name = "FadeOutSoundOnEntity";
        entry.native = "ScriptFadeOutSoundOnEntity";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 1);
        entry.callback = Callback_141044C70;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Play a sound on an entity only to a given player.";
        entry.name = "EmitSoundOnEntityOnlyToPlayer";
        entry.native = "ScriptEmitSoundOnEntityOnlyToPlayer";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_141044B90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Play a sound on an entity only to a given player with a fade in time.";
        entry.name = "EmitSoundOnEntityOnlyToPlayerWithFadeIn";
        entry.native = "ScriptEmitSoundOnEntityOnlyToPlayerWithFadeIn";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 1);
        entry.callback = Callback_141044A90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Play a sound for everyone except for a specific player.";
        entry.name = "EmitSoundOnEntityExceptToPlayer";
        entry.native = "ScriptEmitSoundOnEntityExceptToPlayer";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_1410449B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Play a sound for everyone except for a specific player.  Use this version if the player is not hearing a predicted version, but rather a different sound entirely.";
        entry.name = "EmitSoundOnEntityExceptToPlayerNotPredicted";
        entry.native = "ScriptEmitSoundOnEntityExceptToPlayerNotPredicted";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_1410448D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Returns whether the given alias exists.";
        entry.name = "DoesAliasExist";
        entry.native = "ScriptDoesAliasExist_Server";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_1410447D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Returns int which is ORed together SOUNDTAG_* values for this sound (from scripts/audio/metadata_tags.rson)";
        entry.name = "GetSoundTags";
        entry.native = "ScriptGetSoundTags";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_141044740;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Specifies a player-shift offset to a location to also test sound radii against. (0 0 0 is disabled)";
        entry.name = "SetRapidShiftOffset";
        entry.native = "ScriptSetRapidShiftOffset";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 3);
        entry.callback = Callback_1410446E0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
