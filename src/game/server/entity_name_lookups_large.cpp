// Server lookup helpers resolving entity names, bit indices, outputs, and inputs.
#include "tier0/platform.h"

namespace ServerEntityNames
{
static FORCEINLINE int Compare(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}
using namespace ServerEntityNames;

namespace ServerEntityNames
{
struct Field
{
    int type;
    byte pad[12];
    int offset;
    byte reserved[4];
    short flags;
    const char* externalName;
    byte tail[0x48];
};

struct DataMap
{
    Field* fields;
    int count;
    byte pad[0x1c];
    DataMap* base;
};

struct Entity
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual DataMap* GetDataMap() = 0;
};
}

extern "C" const char** g_names_165C4D1B8;
extern "C" const char* g_names_14150BD60[30];

// @decomp va=0x140c77910 symbol=FindEntityNameIndex_140C77910 status=cleaned name=FindEntityNameIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE bool FindEntityNameIndex_140C77910(const char* name, const byte* entity, u32* result)
{
    u32 count = *reinterpret_cast<const u32*>(entity + 0x4550);
    for (u32 i = 0; i < count; ++i)
    {
        auto index = *reinterpret_cast<const short*>(entity + 0x2450 + 8ull * i);
        if (!Compare(g_names_165C4D1B8[index], name))
        {
            *result = i;
            return true;
        }
    }
    return false;
}

// @decomp va=0x140c9dc50 symbol=GetBitByName_140C9DC50 status=cleaned name=GetBitByName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetBitByName_140C9DC50(void*, const char* name)
{
    for (int i = 0; i < 30; ++i)
        if (!Compare(name, g_names_14150BD60[i]))
            return 1 << i;
    return -1;
}

// @decomp va=0x140ce7290 symbol=FindOutputByName_140CE7290 status=cleaned name=FindOutputByName subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* FindOutputByName_140CE7290(Entity* entity, const char* name)
{
    if (!name) return nullptr;
    for (auto* map = entity->GetDataMap(); map; map = map->base)
    {
        for (int i = 0; i < map->count; ++i)
        {
            const auto& field = map->fields[i];
            if (field.type == 11 && (field.flags & 0x10))
            {
                auto* output = reinterpret_cast<byte*>(entity) + field.offset;
                if (!Compare(field.externalName, name))
                    return output;
            }
        }
    }
    return nullptr;
}

// @decomp va=0x140cfb900 symbol=HasInputByName_140CFB900 status=cleaned name=HasInputByName subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HasInputByName_140CFB900(Entity* entity, const char* name)
{
    for (auto* map = entity->GetDataMap(); map; map = map->base)
    {
        for (int i = 0; i < map->count; ++i)
        {
            if ((map->fields[i].flags & 8))
            {
                if (!Compare(map->fields[i].externalName, name))
                    return true;
            }
        }
    }
    return false;
}
