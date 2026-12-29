// Filter the player array by class, team relationship, and radius.
#include "vscript/script_instance.h"

namespace PlayersEx
{
using namespace ScriptBinding;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE void Name(VM* vm, int index, const char*& result)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    result = arg.stringObject + 0x40;
}
extern "C" bool Hostile_140BB6920(int, int);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" const float* Origin_140B38600(byte*);
extern "C" void PushObject_141065150(VM*, Value*);
extern "C" u32 roleOffset_1423880E0;
// The binding signature requires numeric arguments for team filters and radius.
static FORCEINLINE int ReadInt(const Value& arg)
{
    int result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return result;
}

static FORCEINLINE float ReadFloat(const Value& arg)
{
    float result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000002 ? float(arg.integer) : arg.number;
    return result;
}
}
using namespace PlayersEx;

struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;

static FORCEINLINE u8* GetPlayer(Globals* globals, int index, int count)
{
    if (index > 0 && index <= count && short(index) != -1)
    {
        u8* player = reinterpret_cast<u8**>(globals->data + 0x3c040)[short(index)];
        if (player && *reinterpret_cast<int*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE bool IsPlayer(byte* entity)
{
    using Query = bool (*)(byte*);
    return (*reinterpret_cast<Query**>(entity))[0x2e8/8](entity);
}

// @decomp va=0x140c5b430 symbol=PlayersEx_140C5B430 status=cleaned name=Script_GetPlayerArrayEx subsys=server_and_world
extern "C" DECOMP_NOINLINE int PlayersEx_140C5B430(VM* vm)
{
    const char* name = nullptr;
    Name(vm, 1, name);
    int team = ReadInt(vm->args[2]);
    int hostile = ReadInt(vm->args[3]);
    const float* center = vm->args[4].type == 0x40000 ? &vm->args[4].tagLane + 1 : nullptr;
    float radius = ReadFloat(vm->args[5]);
    float limit = radius * radius;
    NewArray_141062040(vm, 0);
    long long match = strcmp(name, "any");
    bool titan = match && !strcmp(name, "titan");
    if (match && !titan && strcmp(name, "pilot"))
    {
        Error_1408DDB70("GetPlayerArrayEx: Invalid class 's'. Must be 'titan', 'pilot', or 'any'\n");
        return -1;
    }
    int count = g_globals_14D4EC368->maxPlayers;
    for (int i = 1; i <= count; ++i, count = g_globals_14D4EC368->maxPlayers)
    {
        byte* entity = GetPlayer(g_globals_14D4EC368, i, count);
        if (!entity || !IsPlayer(entity))
            continue;
        int current = *reinterpret_cast<int*>(entity + 0x594);
        if (team > -1 && team != current)
            continue;
        if (hostile > -1 && !Hostile_140BB6920(hostile, current))
            continue;
        byte* player = IsPlayer(entity) ? entity : nullptr;
        if (!player[0x6e39])
            continue;
        if (match)
        {
            byte* data = *reinterpret_cast<byte**>(player + 0x5f08);
            int role = *reinterpret_cast<int*>((u64)roleOffset_1423880E0 + (u64)data);
            bool isTitan = role == 1 || role == 3;
            if (titan != isTitan)
                continue;
        }
        if (radius > 0.f)
        {
            const float* origin = Origin_140B38600(player);
            float x = origin[0] - center[0];
            float y = origin[1] - center[1];
            float z = origin[2] - center[2];
            if (x*x + y*y + z*z > limit)
                continue;
        }
        Value* instance = GetInstance_140B5EB70(player);
        if (!instance)
            continue;
        alignas(16) Value value = *instance;
        PushObject_141065150(vm, &value);
        Append_1410621F0(vm, -2);
    }
    return 1;
}
