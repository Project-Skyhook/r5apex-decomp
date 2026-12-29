// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

namespace
{
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int Error_1410833A0(VM*, const char*, ...);
static FORCEINLINE void StringArgument(VM* vm, Value* arg, const char** text)
{
    if (arg->type != 0x08000010)
    {
        Value type;
        type.tag = 0x1000001;
        type.object = nullptr;
        TypeName_14109AED0(vm, arg, &type);
        Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
        *text = arg->stringObject + 64;
}

struct Player {
    byte pad[0x3f0];
    int team;
};
struct Entry {
    Player* player;
    int serial;
    byte pad[20];
};
struct Handle {
    u16 id, serial;
};
struct Vector { float x, y, z; };
extern "C" Handle local_14172E9CC;
extern "C" Entry entries_141F33F58[];
extern "C" bool Team_14082D8A0(int, int);
extern "C" int filter_1655B9648;
extern "C" Vector position_1655B9664;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" int mode_1655B9644;
extern "C" float offset_1655B9650;
struct SoundEntry
{
    unsigned next;
    unsigned reserved;
    u64 nameHash;
    byte data[32];
};
extern "C" u32 g_SoundBuckets_14D4E0AE8[4096];
extern "C" SoundEntry* g_SoundEntries_14D4E4AE8;
extern "C" u64 g_SoundName_1655B9658;

static DECOMP_NOINLINE void SoundName_14095B480(const char* name)
{
    if (!*name)
    {
        g_SoundName_1655B9658 = 1;
        return;
    }

    u64 hash = 0xcbf29ce484222325ull;
    for (; *name; ++name)
    {
        byte c = byte(*name);
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c == '.')
            c = '_';
        hash = (hash * 0x100000001b3ull) ^ c;
    }
    SoundEntry* entry = &g_SoundEntries_14D4E4AE8[g_SoundBuckets_14D4E0AE8[hash & 4095]];
    while (entry->nameHash != hash)
    {
        if (!entry->next)
        {
            g_SoundName_1655B9658 = 2;
            return;
        }
        entry = &g_SoundEntries_14D4E4AE8[entry->next];
    }
    g_SoundName_1655B9658 = reinterpret_cast<u64>(&entry->nameHash);
}
extern "C" u64 Dispatch_140956660(int);
extern "C" void PushSound_1409A7890(const char*, int, VM*, const char*, u64);
static FORCEINLINE Player* Local()
{
    unsigned handle = *reinterpret_cast<unsigned*>(&local_14172E9CC);
    if (handle == ~0u)
        return nullptr;
    auto& entry = entries_141F33F58[u16(handle)];
    return entry.serial == static_cast<volatile Handle&>(local_14172E9CC).serial ? entry.player : nullptr;
}
}

// @decomp va=0x1409b5f40 symbol=Hud_EmitWithSeek_1409B5F40 status=cleaned name=Script::EmitSoundAtPositionWithSeek subsys=hud_and_rui
extern "C" int Hud_EmitWithSeek_1409B5F40(VM* vm)
{
    const char* function = "EmitSoundAtPositionWithTimeOffset";
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) - 1;
    if (count != 4)
    {
        Warning_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 4, count);
        return -1;
    }
    // The binding requires a local player and typed arguments for team, position, sound and offset.
    auto args = vm->args;
    int team;
    if (args[1].type & 0x4000000)
        team = args[1].type == 0x5000004 ? int(args[1].number) : args[1].integer;
    int filter = Team_14082D8A0(Local()->team, team);
    Vector position;
    if (args[2].type == 0x40000)
    {
        auto source = reinterpret_cast<float*>(&args[2]);
        position.x = source[1];
        position.y = source[2];
        position.z = source[3];
    }
    const char* sound;
    StringArgument(vm, args + 3, &sound);
    if (!*sound)
    {
        Warning_1408DDB70("%s: Sound name was empty string!\n", function);
        return -1;
    }
    float offset;
    auto& time = static_cast<volatile VM*>(vm)->args[4];
    if (time.type & 0x4000000)
        offset = time.type == 0x5000002 ? float(time.integer) : time.number;
    static_cast<volatile Vector&>(position_1655B9664).x = position.x;
    position_1655B9664.y = position.y;
    position_1655B9664.z = position.z;
    mode_1655B9644 = 1;
    SoundName_14095B480(sound);
    offset_1655B9650 = -offset;
    filter_1655B9648 = filter;
    PushSound_1409A7890(function, 1, vm, sound, Dispatch_140956660(1));
    return 1;
}
