// Engine core: parses datacenter endpoint entries from KeyValues configuration.
#include "tier0/platform.h"
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

namespace
{
struct KeyValues
{
    byte header[40];
    byte type;
    byte reserved[7];
    KeyValues* next;
    KeyValues* first;
};

struct Address
{
    byte host[20];
    u16 port;
};
struct Endpoint
{
    char display[64], name[64];
    int group;
    Address address;
    byte reserved[26];
};
static_assert(sizeof(Endpoint) == 180, "Endpoint stride");

struct Directory
{
    int count;
    Endpoint entries[128];
    int groups;
    int first[128];
};

extern "C" Directory g_Directory_16068CCC0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int GetInt_1404748F0(KeyValues*, const char*, int);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" bool ParseAddress_140479BF0(Address*, const char*, bool);
extern "C" void ResetRecords_140246800();

static FORCEINLINE KeyValues* Section(KeyValues* key)
{
    while (key && key->type)
        key = key->next;
    return key;
}

static FORCEINLINE void CopyField(char* dst, KeyValues* field)
{
    const char* text = GetString_140474AE0(field, nullptr, "");
    CopyText_1411BD6D0(dst, text, 64);
    dst[63] = 0;
    GetString_140474AE0(field, nullptr, "");
}
}

// @decomp va=0x1402470e0 symbol=LoadEndpoints_1402470E0 status=cleaned name=LoadEndpoints subsys=engine_core
extern "C" DECOMP_NOINLINE bool LoadEndpoints_1402470E0(KeyValues* root)
{
    Directory& dir = g_Directory_16068CCC0;
    dir.groups = 0;
    dir.count = 0;
    int count = 0;
    KeyValues* key = Section(root ? root->first : nullptr);
    for (; key; )
    {
        auto* name = FindKey_1404744E0(key, "name", false);
        auto* display = FindKey_1404744E0(key, "display", false);
        auto* host = FindKey_1404744E0(key, "host", false);
        auto* port = FindKey_1404744E0(key, "port", false);
        if (!host || !port || !name || !display)
        {
            key = Section(key ? key->next : nullptr);
            continue;
        }
        Endpoint& entry = dir.entries[count];
        int number = GetInt_1404748F0(port, nullptr, 0);
        if (ParseAddress_140479BF0(&entry.address, GetString_140474AE0(host, nullptr, ""), true))
        {
            entry.address.port = _rotl16(u16(number), 8);
            CopyField(entry.display, display);
            CopyField(entry.name, name);
            int group = -1;
            for (int i = 0; i < count; ++i)
            {
                Endpoint& prior = dir.entries[i];
                if (!strcmp(prior.name, entry.name))
                {
                    group = prior.group;
                    break;
                }
            }
            if (group == -1)
            {
                dir.first[dir.groups] = count;
                group = dir.groups++;
            }
            entry.group = group;
            if (++count >= 128)
                break;
        }
        key = Section(key ? key->next : nullptr);
    }
    dir.count = count;
    if (count)
    {
        ResetRecords_140246800();
        return true;
    }
    return false;
}
