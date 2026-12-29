#include <intrin.h>
// Filter the player array by class, team relationship, and radius.
#include "vscript/script_instance.h"

namespace ClientPlayersEx
{
using namespace ScriptBinding;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(u8*);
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
extern "C" bool Hostile_14082D8A0(int, int);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void CalcOrigin_14061F810(byte*);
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
using namespace ClientPlayersEx;

struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
};
extern "C" Globals* g_globals_14171F448;
struct Slot { byte* entity; byte pad[24]; };
extern "C" Slot entities_141F33F58[];

template<class T, int offset>
static FORCEINLINE T Query(byte* entity)
{
    using Fn = T (*)(byte*);
    return (*reinterpret_cast<Fn**>(entity))[offset/8](entity);
}

static FORCEINLINE byte* GetPlayer(s64 index, int i, int count)
{
    if (index < 1 || i > count)
        return nullptr;
    Slot* slot;
    if (index <= -2)
        slot = &entities_141F33F58[0x3ffe - index];
    else if (index >= 0)
        slot = &entities_141F33F58[index];
    else
        return nullptr;
    byte* entity = slot->entity;
    if (entity)
        entity = Query<byte*, 0x30>(entity);
    return entity ? Query<byte*, 0x550>(entity) : nullptr;
}

// @decomp va=0x1408cba90 symbol=ClientPlayersEx_1408CBA90 status=cleaned name=Script_GetPlayerArrayEx subsys=client_entities
extern "C" DECOMP_NOINLINE int ClientPlayersEx_1408CBA90(VM* vm)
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
    int count = g_globals_14171F448->maxPlayers;
    int i = 1;
    if (i <= count)
    {
        s64 index = i;
        for (; i <= count; ++i, ++index, count = g_globals_14171F448->maxPlayers)
        {
            byte* entity = GetPlayer(index, i, count);
            if (!entity || !Query<bool, 0x4b8>(entity))
                continue;
            int current = Query<int, 0x2c0>(entity);
            if (s64(team) > -1 && team != current)
                continue;
            if (hostile > -1 && !Hostile_14082D8A0(hostile, current))
                continue;
            byte* player = Query<byte*, 0x550>(entity);
            if (match)
            {
                byte* data = *reinterpret_cast<byte**>(player + 0x2240);
                int role = *reinterpret_cast<int*>((u64)roleOffset_1423880E0 + (u64)data);
                bool isTitan = role == 1 || role == 3;
                if (titan != isTitan)
                    continue;
            }
            if (radius > 0.f)
            {
                CalcOrigin_14061F810(player);
                const float* origin = reinterpret_cast<float*>(player + 0x14c);
                float y = origin[1];
                float x = origin[0];
                float z = origin[2];
                x -= center[0];
                _ReadWriteBarrier();
                y -= center[1];
                _ReadWriteBarrier();
                z -= center[2];
                _ReadWriteBarrier();
                if (x*x + y*y + z*z > limit)
                    continue;
            }
            if (!player)
                continue;
            Value* instance = GetInstance_1407D9330(player);
            if (!instance)
                continue;
            alignas(16) Value value = *instance;
            PushObject_141065150(vm, &value);
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
