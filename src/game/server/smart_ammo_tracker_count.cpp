// @decomp-ltcg
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" SQTypeTag g_EntityType_1423A29D0;
extern "C" int SmartAmmoTrackerCount_140FBB8D0(u8*, void*);
extern "C" void DevWarning_8ddb70(const char*, ...);

// @decomp va=0x141025720 size=222 symbol=SQ_SmartAmmoGetNumTrackersOnEntity_141025720 status=cleaned name=sub_141025720 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_SmartAmmoGetNumTrackersOnEntity_141025720(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    // Pass the entity type explicitly to the shared instance lookup.
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(&g_EntityType_1423A29D0), 0, &address);
    void* target = CastType(vm, &arg, reinterpret_cast<SQTypeTag*>(address));
    int value;
    if (!target)
    {
        DevWarning_8ddb70("SmartAmmo_GetNumTrackersOnEntity(): no entity given.\n");
        value = 0;
    }
    else
        value = SmartAmmoTrackerCount_140FBB8D0(static_cast<u8*>(receiver), target);
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}
