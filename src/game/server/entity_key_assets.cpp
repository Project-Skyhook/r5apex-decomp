#include "vscript/script_instance.h"
#include "tier0/pointer_bits.h"

using namespace ScriptBinding;

namespace
{
struct Entity;

struct EntityMethods
{
    void* reserved[28];
    bool (*GetKeyValue)(Entity*, const char*, char*, int);
};
struct Entity
{
    EntityMethods* methods;
};
extern "C" void ScriptWarning_1408DDB70(const char*, ...);
extern "C" const char* GetEntityName_140B61E30(Entity*);
extern "C" void PushAsset_141061B50(VM*, const char*, int);
extern "C" char g_EffectName_16A30AFF0[];
extern "C" char g_TextureName_16A30AE00[];
extern "C" char g_ModelName_16A307FA0[];
}

static FORCEINLINE int GetKey(VM* vm, const char* key, char* buffer)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Entity* entity = static_cast<Entity*>(receiver);
    union { const char* text; u64 bits; }; text = buffer;
    if (!entity->methods->GetKeyValue(entity, key, buffer, 256))
    {
        ScriptWarning_1408DDB70("Entity %s does not contain kv.%s\n", GetEntityName_140B61E30(entity), key);
        text = "";
    }
    PushAsset_141061B50(vm, text, -1);
    return Finish(PointerOps::ThroughCarry(vm), 1);
}

// @decomp va=0x140d19f50 size=212 symbol=SQ_GetEffectNameKey_140D19F50 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetEffectNameKey_140D19F50(VM* input)
{
    VM* vm = PointerOps::ThroughSimd(input);
    return GetKey(vm, "effect_name", g_EffectName_16A30AFF0);
}

// @decomp va=0x140d1a0d0 size=212 symbol=SQ_GetTextureKey_140D1A0D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetTextureKey_140D1A0D0(VM* input)
{
    VM* vm = PointerOps::ThroughSimd(input);
    return GetKey(vm, "texture", g_TextureName_16A30AE00);
}

// @decomp va=0x140d1a250 size=212 symbol=SQ_GetModelKey_140D1A250 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetModelKey_140D1A250(VM* input)
{
    VM* vm = PointerOps::ThroughSimd(input);
    return GetKey(vm, "model", g_ModelName_16A307FA0);
}
