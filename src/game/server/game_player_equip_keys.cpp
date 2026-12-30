#include "tier0/platform.h"

namespace
{
struct Equipment
{
    u8 pad[0xb30];
    const char* names[32];
    int counts[32];
};
extern "C" bool BaseKeyValue_140B5B2E0(Equipment*, const char*, const char*);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" u8 g_StringPool_1657893A8[];
extern "C" const char* Intern_14047BDA0(void*, const char*);
}

// @decomp va=0x140d69920 size=226 symbol=GamePlayerEquipKeyValue_140D69920 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GamePlayerEquipKeyValue_140D69920(Equipment* self, const char* key, const char* value)
{
    if (!BaseKeyValue_140B5B2E0(self, key, value))
    {
        for (int i = 0; i < 32; ++i)
        {
            if (self->names[i] != nullptr)
                continue;
            char name[128];
            int len = 0;
            char* dest = name;
            while (*key && *key != '#')
            {
                *dest++ = *key++;
                ++len;
            }
            name[len] = 0;
            const char* pooled = *name ? Intern_14047BDA0(g_StringPool_1657893A8, name) : nullptr;
            self->names[i] = pooled && *pooled ? pooled : nullptr;
            int count = ParseInt_1411ADD80(value);
            self->counts[i] = count < 1 ? 1 : count;
            return true;
        }
    }
    return false;
}
