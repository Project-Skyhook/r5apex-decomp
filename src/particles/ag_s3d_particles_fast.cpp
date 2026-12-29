// Source Engine particle/entity and script-binding helpers (default /fp:fast).
#include "tier0/platform.h"

struct ConVarInt
{
    u8  pad_00[0x6c];
    s32 value;
};

struct SQObj16
{
    u32 type;
    u32 pad04;
    u64 val;
};
static_assert(sizeof(SQObj16) == 0x10, "SQObj16 size");

struct SQVMMin
{
    u8       pad_00[0x78];
    u32      top;   // +0x78
    u8       pad_7c[0x0c];
    SQObj16* stack; // +0x88
};

extern "C" ConVarInt* g_PlaylistWarnCvar_14236eb08;
extern "C" void*      g_pPlaylistMgr_14d4ec388;

extern "C" float ParseFloat_1411b2850(const char* str, const char** endPtr);
extern "C" void  Warning_1408ddb70(const char* fmt, ...);
extern "C" void  SQ_Helper_140b1dfa0(SQVMMin* vm, s32 val);

// Look up a playlist key as a float, warning when the value fails to parse cleanly.
// @decomp va=0x140bb5d70 symbol=GetPlaylistVarFloat_140BB5D70 status=cleaned name=sub_140bb5d70 subsys=particles
extern "C" DECOMP_NOINLINE float GetPlaylistVarFloat_140BB5D70(const char* section, const char* varName, float defaultVal)
{
    using GetFn = const char* (*)(void*, const char*, const char*);
    void* mgr = g_pPlaylistMgr_14d4ec388;
    const char* str = reinterpret_cast<GetFn>((*reinterpret_cast<void***>(mgr))[0x278 / 8])(mgr, section, varName);
    if (str)
    {
        const char* endPtr;
        float result = ParseFloat_1411b2850(str, &endPtr);
        if (!g_PlaylistWarnCvar_14236eb08->value || *endPtr == '\0')
            return result;
        Warning_1408ddb70(
            "%s( %s, %f ) - Playlist value is not a float - Received (%s)",
            "GetPlaylistVarFloat",
            varName,
            static_cast<double>(defaultVal),
            str);
    }
    return defaultVal;
}

// Validate the hit entity pointer and tail-dispatch impact effect handling through the vtable.
// @decomp va=0x140b5cc70 symbol=Ent_DispatchImpactEffects_140B5CC70 status=cleaned name=sub_140b5cc70 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_DispatchImpactEffects_140B5CC70(
    void* self, void* hitEnt, void* a, void* b, u64 c, u16 d, u32 e, u32 f, u32 g, u32 h, s32 i)
{
    if (!hitEnt)
    {
        Warning_1408ddb70("DispatchImpactEffects: No hit entity given");
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void (*)(void*, void*, void*, void*, u64, u16, u32, u32, u32, u32, s64)>(vtbl[0x2d8 / 8])(
        self, hitEnt, a, b, c, d, e, f, g, h, i);
}

#pragma warning(push)
#pragma warning(disable: 4700)
// Read a numeric argument from the top of the Squirrel VM stack and tail-call the integer helper.
// @decomp va=0x140b1e3c0 symbol=SQVM_DispatchInt_140B1E3C0 status=cleaned name=sub_140b1e3c0 subsys=particles
extern "C" DECOMP_NOINLINE void SQVM_DispatchInt_140B1E3C0(SQVMMin* vm)
{
    SQObj16* obj = &vm->stack[vm->top - 1];
    s32 v;
    if (obj->type & 0x4000000)
    {
        if (obj->type == 0x5000004)
            v = static_cast<s32>(*reinterpret_cast<const float*>(&obj->val));
        else
            v = static_cast<s32>(obj->val);
    }
    SQ_Helper_140b1dfa0(vm, v);
}
#pragma warning(pop)
