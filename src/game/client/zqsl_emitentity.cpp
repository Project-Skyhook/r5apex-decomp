// @decomp-ltcg
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

namespace
{
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int Error_1410833A0(VM*, const char*, ...);
static FORCEINLINE void StringArgument(VM* vm, Value* arg, const char** text, Value& type)
{
    if (arg->type != 0x08000010)
    {
        type.tag = 0x1000001;
        type.object = reinterpret_cast<RefCounted*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        TypeName_14109AED0(vm, arg, &type);
        Error_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 64);
        if ((type.type & 0x8000000) && --type.object->refs == 0)
            type.object->Release();
    }
    else
        *text = arg->stringObject + 64;
}

struct Entity { byte pad[0x38]; int id; };
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" Entity* Resolve_141056980(VM*, Value*, const void*);
extern "C" const byte entityType_141F30CF0[];
extern "C" const char* Name_1407DC230(Entity*);
extern "C" volatile int mode_1655B9644;
extern "C" int index_1655B9660;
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
}

// @decomp va=0x1409b5510 symbol=Hud_EntitySeek_1409B5510 status=cleaned name=Script::EmitSoundOnEntityWithSeek subsys=hud_and_rui
extern "C" int Hud_EntitySeek_1409B5510(VM* vm)
{
    const char* function = "EmitSoundOnEntityWithTimeOffset";
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) - 1;
    if (count != 3)
    {
        Warning_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 3, count);
        return -1;
    }
    Value arg;
    auto raw = _mm_loadu_ps(reinterpret_cast<const float*>(vm->args + 1));
    _mm_storeu_ps(reinterpret_cast<float*>(&arg), raw);
    Entity* entity = _mm_cvtsi128_si32(_mm_castps_si128(raw)) == 0x1000001 ? nullptr : Resolve_141056980(vm, &arg, entityType_141F30CF0);
    if (!entity)
    {
        Warning_1408DDB70("%s - null entity", function);
        return -1;
    }
    // The VM signals a type error before assigning the string on invalid input.
    const char* sound;
    StringArgument(vm, &vm->args[2], &sound, arg);
    if (!*sound)
    {
        Warning_1408DDB70("%s: Sound name was empty string! Associated entity debugName is '%s'\n", function, Name_1407DC230(entity));
        return -1;
    }
    // The binding requires a numeric time argument.
    vm = reinterpret_cast<VM*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)vm)));
    float offset;
    auto& time = vm->args[3];
    if (time.type & 0x4000000)
        offset = time.type == 0x5000002 ? float(time.integer) : time.number;
    mode_1655B9644 = 3;
    index_1655B9660 = static_cast<volatile Entity*>(entity)->id;
    SoundName_14095B480(sound);
    offset_1655B9650 = -offset;
    PushSound_1409A7890(function, 1, vm, sound, Dispatch_140956660(1));
    return 1;
}

// @decomp va=0x1409b52e0 symbol=Hud_EntityTimeOffset_1409B52E0 status=cleaned name=Script::EmitSoundOnEntityWithTimeOffset subsys=hud_and_rui
extern "C" int Hud_EntityTimeOffset_1409B52E0(VM* vm)
{
    const char* function = "EmitSoundOnEntityWithTimeOffset";
    int count = int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) - 1;
    if (count != 3)
    {
        Warning_1408DDB70("%s: Wrong number of arguments (wanted %d, got %d.)\n", function, 3, count);
        return -1;
    }
    Value arg;
    auto raw = _mm_loadu_ps(reinterpret_cast<const float*>(vm->args + 1));
    _mm_storeu_ps(reinterpret_cast<float*>(&arg), raw);
    Entity* entity = _mm_cvtsi128_si32(_mm_castps_si128(raw)) == 0x1000001 ? nullptr : Resolve_141056980(vm, &arg, entityType_141F30CF0);
    if (!entity)
    {
        Warning_1408DDB70("%s - null entity", function);
        return -1;
    }
    // The VM signals a type error before assigning the string on invalid input.
    const char* sound;
    StringArgument(vm, &vm->args[2], &sound, arg);
    if (!*sound)
    {
        Warning_1408DDB70("%s: Sound name was empty string! Associated entity debugName is '%s'\n", function, Name_1407DC230(entity));
        return -1;
    }
    // The binding requires a numeric time argument.
    vm = reinterpret_cast<VM*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)vm)));
    float offset;
    auto& time = vm->args[3];
    if (time.type & 0x4000000)
        offset = time.type == 0x5000002 ? float(time.integer) : time.number;
    mode_1655B9644 = 3;
    index_1655B9660 = static_cast<volatile Entity*>(entity)->id;
    SoundName_14095B480(sound);
    offset_1655B9650 = offset;
    PushSound_1409A7890(function, 1, vm, sound, Dispatch_140956660(1));
    return 1;
}

