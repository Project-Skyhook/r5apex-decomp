// Server AI script get squad position.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
namespace
{
struct Vector { float x, y, z; };
struct Squad
{
    byte pad[0xd0];
    Vector position;
};
struct NPC
{
    byte pad[0x5dd0];
    Squad* squad;
};
extern "C" Vector g_Invalid_141F06DE0;
extern "C" void PushVector_141061D30(VM*, const Vector*);
}
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

// @decomp va=0x140ebfc40 symbol=Script_GetSquadPosition_140EBFC40 status=cleaned name=Script_GetSquadPosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int Script_GetSquadPosition_140EBFC40(NPC* npc, VM* vm)
{
    if (!npc->squad)
    {
        PushNull(vm);
        return 1;
    }
    const Vector& pos = npc->squad->position;
    if (g_Invalid_141F06DE0.x == pos.x && g_Invalid_141F06DE0.y == pos.y && g_Invalid_141F06DE0.z == pos.z)
    {
        PushNull(vm);
        return 1;
    }
    PushVector_141061D30(vm, &pos);
    return 1;
}
