// Network: looks up an object index inside a network hash map.
#include "tier0/platform.h"

namespace
{
struct Entry
{
    void *key;
    byte value;
};
struct MapNode
{
    int left, right, parent, color;
    Entry entry;
};
struct Map
{
    bool (*less)(const Entry *, const Entry *);
    MapNode *nodes;
    size_t capacity, grow;
    int root;
    byte state[20];
};
static_assert(sizeof(Map) == 0x38, "Map layout");
extern "C" MapNode *GetNode_140363290(Map *, int);
}

// @decomp va=0x14035d930 symbol=LookupObjectIndex_14035D930 status=cleaned name=LookupObjectIndex subsys=network
extern "C" DECOMP_NOINLINE bool LookupObjectIndex_14035D930(Map *maps, size_t *table, void *object, size_t *out)
{
    Map *map = &maps[table[1] + 0x2da8];
    if (object)
    {
        Entry key;
        key.key = object;
        int i = map->root;
        while (i != -1)
        {
            if (map->less(&key, &map->nodes[i].entry))
                i = GetNode_140363290(map, i)->left;
            else if (map->less(&map->nodes[i].entry, &key))
                i = GetNode_140363290(map, i)->right;
            else
                break;
        }
        if (i != -1)
        {
            *out = map->nodes[i].entry.value;
            return true;
        }
    }
    return false;
}

