#pragma once
#include "tier0/platform.h"

namespace ModAssembly
{
struct Mod { u16 id; };
struct Item { byte pad[24]; u8 slot, flags; byte gap[6]; };
struct Type { u8 type; byte pad[31]; };

extern "C" void Error_140464C60(const char*, ...);

template <bool (*Register)(Mod*, unsigned, Item*)>
static FORCEINLINE bool AddItem(Mod* mod, u8 slot, u8 flags, u64& count, Item* items, const Type* types)
{
    Item* item;
    if (count == 191)
    {
        Error_140464C60("Hit limit of %llu mod assembly items.\n", count + 1);
        item = nullptr;
    }
    else
    {
        item = &items[count++];
        item->slot = slot;
        item->flags = flags;
    }
    int id = mod->id;
    u8 type = types[id].type;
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
    return Register(mod, mod->id, item);
reject:
    return false;
}
}
