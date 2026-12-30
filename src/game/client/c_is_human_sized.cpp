#include <intrin.h>
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct EntityMethods
{
    u8 m_pad00[0x4D8];
    bool (*HasHumanBounds)(void* self);
    u8 m_pad4E0[0xB8];
    bool (*UsesPlayerBounds)(void* self);
};
struct Entity { EntityMethods* vtbl; u8 m_pad08[0x1A2C]; s32 playerIndex; };
extern "C"
{
extern u8 g_EntTag_141F30CF0[];
extern Entity* Sq_GetEntity_141056980(VM* vm, Value* obj, void* tag);
extern u8* g_PlayerTable_16570C5C0;
extern void Sq_PushBool_141061CD0(VM* vm, s32 val);
extern void Sq_HandleError_141055B50(void* err, VM* vm);
}

static FORCEINLINE s32 IsHumanSized(Entity* ent)
{
    if (ent->vtbl->HasHumanBounds(ent))
        return 1;
    if (!ent->vtbl->UsesPlayerBounds(ent))
        return 0;
    s32 state = *reinterpret_cast<s32*>(g_PlayerTable_16570C5C0 + static_cast<s64>(ent->playerIndex) * 0x1AC8 + 0xF90);
    switch (state)
    {
    case 0: case 1: case 4: case 5: case 6: case 7: case 8: case 10: case 15: case 16:
        return 1;
    default:
        return 0;
    }
}

}

// @decomp va=0x1408f91a0 symbol=Script_IsHumanSized_1408F91A0 status=cleaned name=Script_IsHumanSized subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Script_IsHumanSized_1408F91A0(VM* vm)
{
    Value obj = vm->args[1];
    Entity* entInput = Sq_GetEntity_141056980(vm, &obj, g_EntTag_141F30CF0);
    unsigned __int64 entBits;
    _addcarry_u64(0, reinterpret_cast<unsigned __int64>(entInput), 0, &entBits);
    Entity* ent = reinterpret_cast<Entity*>(entBits);
    s32 result = IsHumanSized(ent);
    Sq_PushBool_141061CD0(vm, result);
    if (!vm->shared->hasError)
        return 1;
    Sq_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
