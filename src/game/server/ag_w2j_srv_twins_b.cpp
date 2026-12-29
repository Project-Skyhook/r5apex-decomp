// Server and world exact spawner lookup, ammo/setting queries, temp formatter, and entity ctor.
#include "vscript/script_instance.h"
#include <stdarg.h>
#include <string.h>

namespace AgW2jSrvTwinsB
{
using namespace ScriptBinding;

struct SettingEntry
{
    u8 pad00[0xA00];
    s32 valA00;
    u8 padA04[0x1E10 - 0xA04];
};
static_assert(sizeof(SettingEntry) == 0x1E10, "SettingEntry size");

struct ConVar { u8 pad00[0x6C]; s32 value; };
struct Net { u8 p[0x28]; u32 flags; };
struct Ent { void** vtbl; u8 p[0x320]; Net n[1]; };

extern "C"
{
    void NewArray_141062040(VM*, int);
    Value* GetInstance_140B5EB70(u8*);
    void Append_1410621F0(VM*, int);
    void Push_141065150(VM*, Value);
    void TypeName_14109AED0(VM*, Value*, Value*);
    int ScriptError_1410833A0(VM*, const char*, ...);
    void Error_1408DDB70(const char*, ...);
    s32 LookupSetting_140F82F80(const char* name);

    extern u8* g_Spawners_165D2D670[];
    extern s64 g_SpawnerCount_165DAD670;
    extern SettingEntry* g_Settings_165E4B850;
    extern ConVar* g_ConVar_14239D888;

    u64* PrintfOptions_1401B5A00();
    int Vsnprintf_1411ABF48(u64 opts, char* buf, size_t count, const char* fmt, void* locale, va_list ap);

    void BaseCtor_140CE3770(void*, int);
    extern void* g_vtbl_14154DA00;
    void SetNetFlags_140B72A90(Net*, u32);
    void EnableFlagE_140B75090(Net*);
    void PostFlagInit_140B74D70(Net*);
}

static FORCEINLINE void ExpectString(VM* vm, int index, const char*& out, Value& name)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    out = arg.stringObject + 0x40;
}

} // namespace AgW2jSrvTwinsB

using namespace AgW2jSrvTwinsB;

// @decomp va=0x140e5d280 size=393 status=cleaned symbol=GetSpawnerArrayByScriptName_140E5D280
extern "C" DECOMP_NOINLINE int GetSpawnerArrayByScriptName_140E5D280(VM* vm)
{
    const char* name = nullptr;
    Value typeName;
    ExpectString(vm, 1, name, typeName);
    NewArray_141062040(vm, 0);
    if (name && *name)
    {
        for (int i = 0; i < g_SpawnerCount_165DAD670; ++i)
        {
            u8* entity = g_Spawners_165D2D670[i];
            if (byte(*reinterpret_cast<unsigned*>(entity + 0xd8) >> 6) & 1)
                continue;
            const char* scriptName = reinterpret_cast<const char*>(entity + 0x248);
            if (!*scriptName || strcmp(scriptName, name))
                continue;
            if (Value* inst = GetInstance_140B5EB70(entity))
            {
                Push_141065150(vm, *inst);
                Append_1410621F0(vm, -2);
            }
        }
    }
    else
    {
        Error_1408DDB70("GetSpawnerArrayByScriptName(): No script name given.\n");
    }
    return Finish(vm, 1);
}

// @decomp va=0x140e79ac0 size=219 status=cleaned symbol=AmmoPool_GetCount_140E79AC0
extern "C" DECOMP_NOINLINE int AmmoPool_GetCount_140E79AC0(VM* vm)
{
    u8* entity;
    if (!SQ_GetReceiver_1410586E0(vm, reinterpret_cast<void**>(&entity)))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (unsigned(index) >= 8)
    {
        Error_1408DDB70("AmmoPool_GetCount: Invalid ammo pool type %d", index);
        value = 0;
    }
    else
        value = reinterpret_cast<int*>(entity + 0x6b28)[index];
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}

// @decomp va=0x140e645c0 size=218 status=cleaned symbol=SQ_GetSettingInt_140E645C0
extern "C" DECOMP_NOINLINE int SQ_GetSettingInt_140E645C0(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    s32 idx = LookupSetting_140F82F80(name);
    s32 val;
    if (idx < 0)
    {
        Error_1408DDB70("Invalid setting '%s'", name);
        val = 0;
    }
    else
        val = g_Settings_165E4B850[idx].valA00;
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = val;
    return Push(vm, result);
}

// @decomp va=0x140c929b0 size=128 status=cleaned symbol=FormatTempServerMsg_140C929B0
extern "C" DECOMP_NOINLINE void FormatTempServerMsg_140C929B0(const char* format, ...)
{
    if (g_ConVar_14239D888->value != 0)
    {
        const char* message = format;
        va_list args;
        va_start(args, format);
        char buffer[4096];
        const auto savedArgs = args;
        const u64 options = *PrintfOptions_1401B5A00() | 1;
        Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, savedArgs);
        va_end(args);
    }
}

// @decomp va=0x140e0d910 size=90 status=cleaned symbol=CEntityE0D910_Ctor_140E0D910
extern "C" DECOMP_NOINLINE Ent* CEntityE0D910_Ctor_140E0D910(Ent* self)
{
    BaseCtor_140CE3770(self, 0);
    self->vtbl = &g_vtbl_14154DA00;
    u8* nf = reinterpret_cast<u8*>(self) + 0x328;
    SetNetFlags_140B72A90(reinterpret_cast<Net*>(nf), *reinterpret_cast<u32*>(nf + 0x28) | 0x4000u);
    EnableFlagE_140B75090(reinterpret_cast<Net*>(nf));
    PostFlagInit_140B74D70(reinterpret_cast<Net*>(nf));
    return self;
}
