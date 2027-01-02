#include "tier0/platform.h"

namespace
{
struct EntityInterface { struct Methods { void* slots[6]; byte* (*Entity)(EntityInterface*); }* methods; };
struct Renderable { struct Methods { void* slot; EntityInterface* (*Unknown)(Renderable*); }* methods; };
struct Proxy { byte pad[0x18]; int component; byte gap[4]; char name[64]; };
struct NetDecoy
{
    byte pad[0x12e8];
    int state, reserved, previous;
    byte gap[4];
    void* resource;
    void* context;
    byte* settings;
    byte tail[0x30];
    void* effect;
};
struct VmState { byte pad[0x60]; byte* shared; };
struct VM { void* methods; VmState* state; };
struct Function { u32 type; byte pad[12]; };
struct Variant
{
    union { void* object; int number; struct { float x, y; }; byte boolean; };
    float z;
    union { u32 tag; struct { u16 flags; s16 type; }; };
};
extern "C" VM* g_VM_14D4D9700;
extern "C" u32 g_NameOffset_142386AB8;
extern "C" void Changed_1405F5FC0(NetDecoy*, int, float, float);
extern "C" void InitSettings_1409EF2E0(byte**, void*, void*, bool);
extern "C" void* FindEffect_1405B9C50(const char*);
extern "C" Function* FindFunction_141055900(VM*, const char*, const char*, bool);
extern "C" void* GetInstance_1407D9330(byte*);
extern "C" int ScriptCall_141055BF0(VM*, Function*, Variant*, int, Variant*, void*);
extern "C" void Release_140B34440(byte*, Function*);
extern "C" void SetVector_1406E7C30(Proxy*, float, float, float, float);
extern "C" void SetFloat_1406E7A50(Proxy*, float);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x1408538a0 symbol=OnDecoyDataChanged_1408538A0 status=cleaned name=OnDecoyDataChanged subsys=client_entities
extern "C" DECOMP_NOINLINE void OnDecoyDataChanged_1408538A0(NetDecoy* self, int update, float oldTime, float newTime)
{
    Changed_1405F5FC0(self, update, oldTime, newTime);
    if (update == 1)
    {
        InitSettings_1409EF2E0(&self->settings, self->resource, self->context, true);
        const char* name = *reinterpret_cast<const char**>(self->settings + g_NameOffset_142386AB8);
        self->effect = *name ? FindEffect_1405B9C50(name) : nullptr;
    }
    if (self->state && self->state != self->previous)
    {
        Function* fn = FindFunction_141055900(g_VM_14D4D9700, "CodeCallback_PlayerDecoyStateChange",
            "void functionref( entity, int, int )", false);
        if (fn)
        {
            int previous = self->previous;
            int state = self->state;
            Variant result;
            result.tag = 0;
            result.object = nullptr;
            Variant args[3];
            args[0].object = GetInstance_1407D9330(reinterpret_cast<byte*>(self) - 0x18);
            args[1].object = nullptr;
            args[2].object = nullptr;
            args[0].tag = 0x230000;
            args[1].tag = 0x50000;
            args[2].tag = 0x50000;
            args[1].number = previous;
            args[2].number = state;
            ScriptCall_141055BF0(g_VM_14D4D9700, fn, args, 3, &result, nullptr);
            if (fn->type & 0x08000000)
                Release_140B34440(g_VM_14D4D9700->state->shared + 0x4050, fn);
            SizedDelete_14117FCF0(fn, sizeof(Function));
        }
        self->previous = self->state;
    }
}

// Callers validate the script type before requesting a numeric value.
static FORCEINLINE float NumericValue(const Variant& result)
{
    float number;
    switch (result.type)
    {
    case 0: number = 0.0f; break;
    case 1: number = result.x; break;
    case 5: number = float(result.number); break;
    case 6: number = float(result.boolean); break;
    }
    return number;
}

// @decomp va=0x14073bb50 symbol=BindScriptProxy_14073BB50 status=cleaned name=BindScriptProxy subsys=client_entities
extern "C" DECOMP_NOINLINE void BindScriptProxy_14073BB50(Proxy* self, Renderable* renderable)
{
    if (!renderable)
        return;
    auto* unknown = renderable->methods->Unknown(renderable);
    byte* entity = unknown->methods->Entity(unknown);
    Function* fn = FindFunction_141055900(g_VM_14D4D9700, self->name, "var functionref( entity )", false);
    if (!fn)
        return;
    Variant result;
    result.flags = 0;
    result.type = 0;
    result.object = nullptr;
    void* instance = entity ? GetInstance_1407D9330(entity) : nullptr;
    Variant arg;
    arg.object = instance;
    arg.flags = 0;
    arg.type = 0x23;
    ScriptCall_141055BF0(g_VM_14D4D9700, fn, &arg, 1, &result, nullptr);
    if (fn->type & 0x08000000)
        Release_140B34440(g_VM_14D4D9700->state->shared + 0x4050, fn);
    SizedDelete_14117FCF0(fn, sizeof(Function));
    if (!result.type)
        return;
    if (result.type == 3)
    {
        if (self->component < 0)
            SetVector_1406E7C30(self, result.x, result.y, result.z, 0.0f);
        else
            SetFloat_1406E7A50(self, result.x);
    }
    else if (result.type == 1 || result.type == 5 || result.type == 6)
    {
        SetFloat_1406E7A50(self, NumericValue(result));
    }
}
