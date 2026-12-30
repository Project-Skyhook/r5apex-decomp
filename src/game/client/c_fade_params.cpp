#include "vscript/script_reference_flag.h"
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;

struct ViewEffects
{
    struct Methods
    {
        void* reserved[2];
        void (*GetFadeParams)(ViewEffects*, u8*, u8*, u8*, u8*, bool*);
    }* methods;
};

struct Script { void* methods; VM* vm; };
struct ScriptVariant
{
    union { void* table; int number; bool flag; };
    u32 length;
    u16 flags;
    u16 kind;
};

extern "C" ViewEffects g_ViewEffects_1422E3280;
extern "C" Script* g_Script_14D4D9700;
extern "C" void CreateTable_1410571A0(Script*, ScriptVariant*, bool);
extern "C" bool Lookup_141056A10(Script*, void*);
extern "C" RefCounted* SQ_InternString_140B34C60(void*, const char*, int);
extern "C" void PushObject_141059660(Script*, ScriptVariant*);
extern "C" int sq_newslot_141064250(VM*, int);

static FORCEINLINE void ReleaseObject(RefCounted* obj)
{
    if (!--obj->refs)
        obj->Release();
}

static FORCEINLINE void PushObject(VM* vm, const Value& value)
{
    // The temporary and the destination slot each take a reference.
    RefCounted* object = value.object;
    ++object->refs;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ++object->refs;
    ReplaceSlot(slot, value);
    ReleaseObject(object);
}

static FORCEINLINE void Pop(VM* vm)
{
    u32 index = vm->top - 1;
    vm->top = index;
    Value& slot = vm->stack[index];
    const ReferenceFlag referenceFlag(slot.type);
    slot.tag = 0x01000001;
    if (referenceFlag)
    {
        RefCounted* old = slot.object;
        slot.object = nullptr;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = nullptr;
}

static FORCEINLINE void SetField(Script* script, void* table, const char* key, ScriptVariant& field, Value& value)
{
    if (Lookup_141056A10(script, table))
    {
        VM* vm = script->vm;
        SharedState* shared = vm->shared;
        auto* pool = *reinterpret_cast<void**>(shared->pad + 0x4048);
        auto* str = SQ_InternString_140B34C60(pool, key, -1);
        value.object = str;
        static_cast<volatile Value&>(value).tag = 0x08000010;
        *reinterpret_cast<SharedState**>(reinterpret_cast<u8*>(str) + 0x28) = shared;
        PushObject(vm, value);
        PushObject_141059660(script, &field);
        sq_newslot_141064250(script->vm, -3);
        Pop(script->vm);
    }
}

static FORCEINLINE void SetChannel(ScriptVariant* result, const char* key, int n, ScriptVariant& field, Value& value)
{
    auto* vm = g_Script_14D4D9700;
    field.kind = 5;
    field.flags = 0;
    field.number = n;
    SetField(vm, result->table, key, field, value);
}
}

// @decomp va=0x14097a600 symbol=GetFadeParams_14097A600 status=cleaned name=GetFadeParams subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptVariant* GetFadeParams_14097A600(ScriptVariant* result)
{
    ScriptVariant field;
    Value value;
    u8 color[4];
    bool blend;
    g_ViewEffects_1422E3280.methods->GetFadeParams(&g_ViewEffects_1422E3280, &color[0], &color[1], &color[2], &color[3], &blend);
    Script* script = g_Script_14D4D9700;
    result->flags = 0;
    result->kind = 0;
    result->table = nullptr;
    CreateTable_1410571A0(script, result, true);
    SetChannel(result, "r", color[0], field, value);
    SetChannel(result, "g", color[1], field, value);
    SetChannel(result, "b", color[2], field, value);
    SetChannel(result, "a", color[3], field, value);
    auto* vm = g_Script_14D4D9700;
    field.kind = 6;
    field.flags = 0;
    field.flag = blend;
    SetField(vm, result->table, "blend", field, value);
    return result;
}
