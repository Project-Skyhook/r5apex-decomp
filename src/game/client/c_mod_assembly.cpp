#include "tier0/platform.h"

namespace
{
struct Mod { u16 id; };
struct Item { byte pad[24]; u8 slot, flags; byte gap[6]; };
struct Type { u8 type; byte pad[31]; };
extern "C" Type g_Types_164C68DB0[];
extern "C" u64 g_Count_1685ACBD8;
extern "C" Item g_Items_1685A3850[];
extern "C" void Error_140464C60(const char*, ...);
extern "C" bool Register_1408E5740(Mod*, unsigned, Item*);
}

// @decomp va=0x1408e57b0 symbol=AddModAssemblyItem_1408E57B0 status=cleaned name=AddModAssemblyItem subsys=client_entities
extern "C" DECOMP_NOINLINE bool AddModAssemblyItem_1408E57B0(Mod* mod, u8 slot, u8 flags)
{
    Item* item;
    if (g_Count_1685ACBD8 == 191)
    {
        Error_140464C60("Hit limit of %llu mod assembly items.\n", g_Count_1685ACBD8 + 1);
        item = nullptr;
    }
    else
    {
        item = &g_Items_1685A3850[g_Count_1685ACBD8++];
        item->slot = slot;
        item->flags = flags;
    }
    int id = mod->id;
    u8 type = g_Types_164C68DB0[id].type;
    if (!type)
        goto reject;
    if (type > 7)
    {
        if (type > 9)
            goto reject;
        switch (mod->id)
        {
        case 207: case 125: case 144: case 145: case 211: case 391:
        case 407: case 408: case 412: case 418:
        case 922: case 923: case 924:
        case 926: case 927: case 928: case 929: case 930:
            break;
        default:
            goto reject;
        }
    }
    return Register_1408E5740(mod, mod->id, item);
reject:
    return false;
}
