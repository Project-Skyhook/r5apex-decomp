#include "game/shared/mod_assembly.h"

using namespace ModAssembly;

extern "C" Type g_Types_165C41D70[];
extern "C" u64 g_Count_16951AF38;
extern "C" Item g_Items_16950B7B0[];
extern "C" bool Register_140C761D0(Mod*, unsigned, Item*);

// @decomp va=0x140c76240 size=236 symbol=AddModAssemblyItem_140C76240 status=cleaned name=AddModAssemblyItem subsys=server_and_world
extern "C" DECOMP_NOINLINE bool AddModAssemblyItem_140C76240(Mod* mod, u8 slot, u8 flags)
{
    return AddItem<Register_140C761D0>(mod, slot, flags, g_Count_16951AF38, g_Items_16950B7B0, g_Types_165C41D70);
}
