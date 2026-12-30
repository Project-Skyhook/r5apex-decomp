#include <intrin.h>
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "vscript/script_instance.h"
#include "game/server/entity_handle_lookup.h"

namespace WorldWeapons
{
using namespace ScriptBinding;

struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};
extern "C" EntityList g_weapons_1427D4820;

static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle != 0xffffffff)
    {
        const ServerHandles::Entry& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}

extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Append(VM* vm, u8* entity)
{
    Value* instance = GetInstance_140B5EB70(entity);
    if (!instance)
        return;
    Value value = *instance;
    RefCounted* object = value.object;
    int refs = value.type & 0x08000000;
    if (refs)
        ++object->refs;
    const u32 index = vm->top++;
    Value* slot = vm->stack + index;
    if (refs)
        ++object->refs;
    ReplaceSlot(*slot, value);
    if (refs && !--object->refs)
        object->Release();
    Append_1410621F0(vm, -2);
}
}
using namespace WorldWeapons;

// @decomp va=0x140e5e300 size=394 symbol=ScriptGetWeaponArray_140E5E300 status=cleaned name=ScriptGetWeaponArray subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptGetWeaponArray_140E5E300(VM* vm)
{
    int onlyNotOwned;
    vm = reinterpret_cast<VM*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(vm))));
    NewArray_141062040(vm, 0);
    // The script binding requires a boolean first argument.
    if (vm->args[1].type == 0x1000008)
        onlyNotOwned = vm->args[1].integer;
    _ReadWriteBarrier();
    const s64 count = g_weapons_1427D4820.count;
    if (count > 0)
    {
        for (s64 i = 0; i < count; ++i)
        {
            u8* weapon = g_weapons_1427D4820.items[i];
            if (byte(*reinterpret_cast<u32*>(weapon + 0xd8) >> 6) & 1)
                continue;
            if (onlyNotOwned && Resolve(*reinterpret_cast<u32*>(weapon + 0x11f0)))
                continue;
            Append(vm, weapon);
        }
    }
    if (!vm->shared->hasError)
        return 1;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
