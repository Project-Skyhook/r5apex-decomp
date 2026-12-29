// Source Engine: Destroys a combat entity wrapper and unlinks it from tracking state.
#include "tier0/platform.h"

namespace
{
extern "C" void* g_CombatEntityTable_1414AEE70[];
extern "C" void* g_CombatEntityTable_1414B1CB8[];
extern "C" void* g_CombatEntityTable_1414AA0E8[];
extern "C" void* g_CombatEntityTable_1414A98C8[];
extern "C" void* g_CombatEntityTable_1414AE438[];

struct CombatEntity
{
    void** tables[6];
};
extern "C" CombatEntity** g_CombatEntitys_16570D728;
extern "C" int g_CombatEntityCount_16570D740;
extern "C" void BaseDtor_1405EB920(CombatEntity*);

}

// @decomp va=0x1409c8fe0 symbol=CombatEntity_Dtor_1409C8FE0 status=cleaned name=CombatEntity_Dtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CombatEntity_Dtor_1409C8FE0(CombatEntity* self)
{
    self->tables[0] = g_CombatEntityTable_1414AEE70;
    self->tables[2] = g_CombatEntityTable_1414B1CB8;
    self->tables[3] = g_CombatEntityTable_1414AA0E8;
    self->tables[4] = g_CombatEntityTable_1414A98C8;
    self->tables[5] = g_CombatEntityTable_1414AE438;

    int index = -1;
    for (int i = 0; i < g_CombatEntityCount_16570D740; ++i)
    {
        if (g_CombatEntitys_16570D728[i] == self)
        {
            index = i;
            break;
        }
    }
    if (index != -1 && g_CombatEntityCount_16570D740 > 0)
    {
        if (index != g_CombatEntityCount_16570D740 - 1)
            g_CombatEntitys_16570D728[index] = g_CombatEntitys_16570D728[g_CombatEntityCount_16570D740 - 1];
        --g_CombatEntityCount_16570D740;
    }

    BaseDtor_1405EB920(self);
}
