// Server VScript binding for find weapon.
#include "vscript/script_instance.h"

namespace ServerWeaponQuery
{
using namespace ScriptBinding;
struct Weapon { byte pad[0x2948]; u16 index; };
struct Data { byte pad[0x264]; int type; };
struct Record { byte pad[16]; Data* data; };
struct Slot { Weapon* weapon; unsigned serial; byte pad[36]; };
struct Entity;
struct Methods
{
    void* reserved[323];
    bool (*test)(Entity*, Weapon*, int);
};
struct Entity
{
    Methods* methods;
    byte pad[0x1690 - 8];
    unsigned handles[9];
};
extern Slot g_Slots_14241F1A8[];
extern Record* g_Records_142391238;
extern void PushEntity_140B38440(VM*, Weapon*);

static FORCEINLINE Weapon* Find(Entity* entity)
{
    for (s64 i = 0; i < 9; ++i)
    {
        int index = int(i);
        if (unsigned(index) >= 9)
            continue;
        unsigned handle = entity->handles[index];
        if (handle == 0xffffffff)
            continue;
        Slot& slot = g_Slots_14241F1A8[u16(handle)];
        if (slot.serial != handle >> 16)
            continue;
        Weapon* weapon = slot.weapon;
        if (weapon && g_Records_142391238[weapon->index].data->type == 1 && entity->methods->test(entity, weapon, 0))
            return weapon;
    }
    return nullptr;
}
}
using namespace ServerWeaponQuery;

// @decomp va=0x140d20f70 symbol=SQ_FindWeapon_140D20F70 status=cleaned name=SQ_FindWeapon subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_FindWeapon_140D20F70(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    PushEntity_140B38440(vm, Find(static_cast<Entity*>(receiver)));
    return Finish(vm, 1);
}
