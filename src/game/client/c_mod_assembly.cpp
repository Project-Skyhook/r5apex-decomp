#include "game/shared/mod_assembly.h"

using namespace ModAssembly;

extern "C" Type g_Types_164C68DB0[];
extern "C" u64 g_Count_1685ACBD8;
extern "C" Item g_Items_1685A3850[];
extern "C" bool Register_1408E5740(Mod*, unsigned, Item*);

// @decomp va=0x1408e57b0 size=236 symbol=AddModAssemblyItem_1408E57B0 status=cleaned name=AddModAssemblyItem subsys=client_entities
extern "C" DECOMP_NOINLINE bool AddModAssemblyItem_1408E57B0(Mod* mod, u8 slot, u8 flags)
{
    return AddItem<Register_1408E5740>(mod, slot, flags, g_Count_1685ACBD8, g_Items_1685A3850, g_Types_164C68DB0);
}
