#include "tier0/platform.h"

namespace
{
struct PickupTable
{
    struct Methods
    {
        void* pad[8];
        void (*AddString)(PickupTable*, bool, const char*, int, void*);
    }* methods;
};
extern "C" PickupTable* g_PickupTable_14D4EC378;
extern "C" bool g_PickupUsed_1694FE770[32];
extern "C" int PrecacheModelByName_140CFDCC0(const char*);
extern "C" void DevWarning_8ddb70(const char*, ...);
}

// @decomp va=0x140b71120 symbol=PrecacheSlot_Register_140B71120 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void PrecacheSlot_Register_140B71120(int slot, const char* model, const char* name)
{
    if (u32(slot) <= 31)
    {
        bool* used = &g_PickupUsed_1694FE770[slot];
        if (*used)
        {
            DevWarning_8ddb70("Type #%d already initialized.\n", slot);
            return;
        }
        if (*model && !PrecacheModelByName_140CFDCC0(model))
        {
            DevWarning_8ddb70("Couldn't precache model '%s'.\n", model);
            return;
        }
        if (*name)
            g_PickupTable_14D4EC378->methods->AddString(g_PickupTable_14D4EC378, true, name, -1, nullptr);
        *used = true;
        return;
    }
    DevWarning_8ddb70("Invalid pickup type index.\n");
}
