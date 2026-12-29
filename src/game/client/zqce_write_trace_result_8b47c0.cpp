// Client trace: populates a Squirrel trace result struct with surface and entity data.
#include "vscript/script_numeric.h"

namespace TraceResults
{
using namespace ScriptNumeric;
struct Trace
{
    u8 pad[16];
    float hit[4];
    float normal[4];
    float fraction;
    int contents;
    bool allSolid, startSolid;
    u8 gap[14];
    u8 surface;
    u8 reserved;
    u16 flags;
    u8 gap2[4];
    float leftSolid;
    int group;
    u8 gap3[8];
    void* entity;
    int bone, hitbox;
};
struct Surfaces;
struct Methods
{
    void* pad[8];
    const char* (*Name)(Surfaces*, int);
};
struct Surfaces { Methods* methods; };
extern "C" Surfaces* g_surfaces_14171F278;
extern "C" void PushEntity_1405A8EB0(VM*, void*);
extern "C" void PushVector_141061D30(VM*, const float*);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" void SetField_1410633B0(VM*, int);
extern "C" int g_key_142394D38;
extern "C" int g_key_142394D78;
extern "C" int g_key_142394BE8;
extern "C" int g_key_142394C88;
extern "C" int g_key_142394CC8;
extern "C" int g_key_142394C08;
extern "C" int g_key_142394D98;
extern "C" int g_key_142394C68;
extern "C" int g_key_142394C28;
extern "C" int g_key_142394CA8;
extern "C" int g_key_142394D58;
extern "C" int g_key_142394C48;
extern "C" int g_key_142394CE8;

static FORCEINLINE void PushInt(VM* vm, int n)
{
    Value value;
    value.tag = 0x5000002;
    value.object = nullptr;
    value.integer = n;
    PushValue(vm, value);
}

static FORCEINLINE void PushFloat(VM* vm, float n)
{
    Value value;
    value.tag = 0x5000004;
    value.object = nullptr;
    value.number = n;
    PushValue(vm, value);
}
}
using namespace TraceResults;

// @decomp va=0x1408b47c0 symbol=WriteTraceResult_1408B47C0 status=cleaned name=WriteTraceResult subsys=client_entities
extern "C" DECOMP_NOINLINE void WriteTraceResult_1408B47C0(VM* vm, const Trace* trace)
{
    bool sky = (trace->flags & 4) != 0;
    const char* surfaceName = g_surfaces_14171F278->methods->Name(g_surfaces_14171F278, trace->surface);
    PushEntity_1405A8EB0(vm, trace->entity);
    SetField_1410633B0(vm, g_key_142394D38);
    PushVector_141061D30(vm, trace->hit);
    SetField_1410633B0(vm, g_key_142394D78);
    PushVector_141061D30(vm, trace->normal);
    SetField_1410633B0(vm, g_key_142394BE8);
    PushString_141061A50(vm, surfaceName, -1);
    SetField_1410633B0(vm, g_key_142394C88);
    PushInt(vm, trace->surface);
    SetField_1410633B0(vm, g_key_142394CC8);
    PushFloat(vm, trace->fraction);
    SetField_1410633B0(vm, g_key_142394C08);
    PushFloat(vm, trace->leftSolid);
    SetField_1410633B0(vm, g_key_142394D98);
    PushInt(vm, trace->group);
    SetField_1410633B0(vm, g_key_142394C68);
    PushInt(vm, trace->hitbox);
    SetField_1410633B0(vm, g_key_142394C28);
    PushBool_141061CD0(vm, trace->startSolid);
    SetField_1410633B0(vm, g_key_142394CA8);
    PushBool_141061CD0(vm, trace->allSolid);
    SetField_1410633B0(vm, g_key_142394D58);
    PushBool_141061CD0(vm, sky);
    SetField_1410633B0(vm, g_key_142394C48);
    PushInt(vm, trace->contents);
    SetField_1410633B0(vm, g_key_142394CE8);
}
