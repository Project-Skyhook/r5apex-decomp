// Squirrel binding returning an attacker trace result table for a start/end vector pair.
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
struct Entity;
struct Vector { float x, y, z; };
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" Entity* FindHit_140FC0220(Entity*, Vector*, Vector*, Vector*, void*, void*, bool);
extern "C" const Value g_Null_142348B20;
extern "C" int g_ResultType_142395098;
extern "C" int g_HitEntity_1423950B8;
extern "C" int g_HitPosition_142395068;
extern "C" void NewTable_141063280(VM*, int);
extern "C" Value* GetScriptObject_140B5EB70(Entity*);
extern "C" void PushObject_141065150(VM*, Value*);
extern "C" void SetField_1410633B0(VM*, int);
extern "C" void PushVector_141061D30(VM*, Vector*);

static FORCEINLINE Vector* GetVector(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}
}

// @decomp va=0x140c4ca40 symbol=GetAttackerTrace_140C4CA40 status=cleaned name=GetAttackerTrace subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetAttackerTrace_140C4CA40(VM* vm)
{
    Value* args = vm->args;
    Entity* attacker;
    union { Value arg; Vector hit; };
    if (args[1].type == 0x1000001)
        attacker = nullptr;
    else
    {
        arg = vm->args[1];
        attacker = static_cast<Entity*>(CastType(vm, &arg, &g_EntityTag_1423A29D0));
        if (attacker)
            args = vm->args;
        else
            goto invalid;
    }
    {
        Vector* start = GetVector(args[2]);
        if (!start)
        {
            Warn_1408DDB70("vecStart argument is not a vector.");
            return -1;
        }
        Vector* end = GetVector(args[3]);
        if (!end)
        {
            Warn_1408DDB70("vecEnd argument is not a vector.");
            return -1;
        }
        Entity* target = FindHit_140FC0220(attacker, start, end, &hit, nullptr, nullptr, false);
        if (!target)
        {
            u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (g_Null_142348B20.type & 0x08000000)
                ++g_Null_142348B20.object->refs;
            ReplaceSlot(*slot, g_Null_142348B20);
            return 1;
        }
        NewTable_141063280(vm, g_ResultType_142395098);
        alignas(16) Value value = *GetScriptObject_140B5EB70(target);
        PushObject_141065150(vm, &value);
        SetField_1410633B0(vm, g_HitEntity_1423950B8);
        PushVector_141061D30(vm, &hit);
        SetField_1410633B0(vm, g_HitPosition_142395068);
        return 1;
    }
invalid:
    Warn_1408DDB70("Invalid attacker parameter. Must be a valid entity or null type");
    return -1;
}
