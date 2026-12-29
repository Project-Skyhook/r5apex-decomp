// Server read damage definition.
#include "tier0/platform.h"
#include <string.h>

namespace DamageDefinitions
{
struct KeyValues
{
    u8 reserved[3];
    u8 low;
    u8 gap[38];
    u16 high;
};
struct KeySystem;
struct KeyMethods
{
    void* pad[4];
    const char* (*Name)(KeySystem*, int);
};
struct KeySystem { KeyMethods* methods; };
struct DamageDef
{
    const char* name;
    u8 reserved[0x104];
    int explosionFlags;
    int damageFlags;
    KeyValues* data;
};
struct Field
{
    const char* name;
    const char* fallback;
    u8 info[20];
    u8 type;
    u8 gap[11];
};
extern "C" DamageDef* g_defs_165C4D0E0;
extern "C" Field g_fields_142393980[];
extern "C" const char* g_explosionFlags_14131B760[6];
extern "C" KeySystem g_keys_141F105C0;
extern "C" u8 g_strings_1657893A8[];
extern "C" int NewDefinition_140C7CDC0();
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int ParseFlags_140C71530(u16, const char*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
extern "C" void ReadField_140FB2790(Field, DamageDef*, KeyValues*);

static FORCEINLINE int Lower(int c)
{
    return unsigned(c - 'A') <= 25 ? c + 32 : c;
}

static DECOMP_NOINLINE int Compare_140466D30(const char* a, const char* b)
{
    for (;;)
    {
        int x = u8(*a++);
        int y = u8(*b++);
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            int delta = Lower(x) - Lower(y);
            if (delta)
                return delta;
        }
    }
}

static FORCEINLINE int ExplosionFlag(const char* name)
{
    for (size_t i = 0; i < 6; ++i)
        if (!Compare_140466D30(g_explosionFlags_14131B760[i], name))
            return 1 << i;
    return 0;
}
}
using namespace DamageDefinitions;

// @decomp va=0x140c38710 symbol=ReadDamageDefinition_140C38710 status=cleaned name=ReadDamageDefinition subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadDamageDefinition_140C38710(KeyValues* data)
{
    DamageDef& def = g_defs_165C4D0E0[NewDefinition_140C7CDC0()];
    const char* name = data ? g_keys_141F105C0.methods->Name(&g_keys_141F105C0, (data->high << 8) | data->low) : "";
    def.data = data;
    if (!name)
        name = "";
    const char* pooled = *name ? Intern_14047BDA0(g_strings_1657893A8, name) : nullptr;
    def.name = pooled && *pooled ? pooled : nullptr;

    const char* damage = GetString_140474AE0(data, "damage_flags", "");
    if (damage && *damage)
        def.damageFlags = ParseFlags_140C71530(144, damage, "damageDefs.txt", name);
    const char* explosion = GetString_140474AE0(data, "explosion_flags", "");
    if (explosion && *explosion)
    {
        char buffer[512];
        strncpy(buffer, explosion, sizeof(buffer));
        buffer[sizeof(buffer) - 1] = 0;
        char* token = strtok(buffer, " |");
        int flags = 0;
        while (token)
        {
            flags |= ExplosionFlag(token);
            token = strtok(nullptr, " |");
        }
        def.explosionFlags = flags;
    }

    for (Field* field = g_fields_142393980; field->name; ++field)
    {
        KeyValues* key = FindKey_1404744E0(data, field->name, false);
        if (!key)
        {
            if (field->type == 1 || !field->fallback)
                continue;
            const char* value = field->fallback;
            if (KeyValues* entry = FindKey_1404744E0(data, field->name, true))
                SetString_140474FD0(entry, value);
            key = FindKey_1404744E0(data, field->name, false);
        }
        ReadField_140FB2790(*field, &def, key);
    }
}
