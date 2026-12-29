// Client entities: parses OpticAppearances KeyValues definitions.
#include "tier0/platform.h"
#include <string.h>

namespace ClientOpticAppearances
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
    virtual int Symbol(const char*, bool);
    virtual const char* GetName(int);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    byte reserved[0x24];
    byte type, flags;
    u16 nameHigh;
    Key* peer;
    Key* child;

    FORCEINLINE const char* Name()
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetName((nameHigh << 8) | nameLow);
    }
};

struct Appearance
{
    unsigned count;
    int uiCount;
    int indices[4];
    char name[128];
    char bodygroups[4][128];
    char uiData[4][128];
};
struct Weapon
{
    byte pad[6];
    char name[0x4588 - 6];
    unsigned count;
    Appearance appearances[32];
};
static_assert(sizeof(Appearance) == 0x498, "Optic appearance layout");

extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" const char* GetString_140474AE0(Key*, const char*, const char*);
extern "C" s64 GetInteger_140474960(Key*, const char*);
extern "C" char* Find_14119E548(char*, const char*);
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
}
using namespace ClientOpticAppearances;

// @decomp va=0x1408e7300 symbol=ParseOpticAppearances_1408E7300 status=cleaned name=ParseOpticAppearances subsys=client_entities
extern "C" void ParseOpticAppearances_1408E7300(Weapon* weapon, Key* root)
{
    Key* section = FindKey_1404744E0(root, "OpticAppearances", false);
    if (!section)
        return;

    weapon->count = 0;
    for (Key* key = section->child; key; key = key->peer)
    {
        if (weapon->count >= 32)
        {
            Warning_1408DDB70("\nParsing weapon info for: %s;\n Too many optic appearances. Max is %d.", weapon->name, 32);
            break;
        }
        Appearance& optic = weapon->appearances[weapon->count++];
        strcpy(optic.name, key->Name());
        const char* ui = GetString_140474AE0(key, "uidatas", "");
        int n;
        if (ui && *ui)
        {
            char buffer[256];
            strcpy(buffer, ui);
            char* word = buffer;
            int parsed = 0;
            while (word && *word)
            {
                char* end = Find_14119E548(word, " ");
                if (end)
                    *end = 0;
                if (*word)
                    strcpy(optic.uiData[parsed++], word);
                if (!end)
                    break;
                while (end[1] == ' ')
                    ++end;
                *end = 0;
                word = end + 1;
            }
            n = parsed;
        }
        else
            n = 0;
        optic.uiCount = n;
        optic.count = 0;
        for (Key* group = key->child; group; group = group->peer)
        {
            if (Compare_1411C3A50(group->Name(), "bodygroups"))
                continue;
            for (Key* part = group->child; part; part = part->peer)
            {
                const char* name = part->Name();
                s64 index = 0;
                if (part->type == 2)
                    index = GetInteger_140474960(part, nullptr);
                else
                    Warning_1408DDB70("\nParsing weapon info for: %s;\n Value for bodygroup index should be an int. Using 0 as default.", weapon->name);
                optic.indices[optic.count] = int(index);
                strcpy(optic.bodygroups[optic.count++], name);
            }
        }
    }
}

