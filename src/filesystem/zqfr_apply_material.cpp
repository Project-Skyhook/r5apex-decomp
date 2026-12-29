// Material system: applies KeyValues parameters from a source material definition to a destination.
// @decomp-ltcg
#include "tier0/platform.h"

namespace MaterialValueTree
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
    virtual int Symbol(const char*, bool);
    virtual const char* Name(int);
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetSymbol(int*, const char*, bool);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    void* string;
    void* wideString;
    void* value;
    byte reserved[8];
    union
    {
        int flags;
        struct { signed char type; byte options; u16 nameHigh; };
    };
    Key* peer;
    static FORCEINLINE Key* Next(Key* key) { return key ? key->peer : nullptr; }
    Key* child;
    Key* chain;
    void* data;


    FORCEINLINE const char* Name()
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->Name((nameHigh << 8) | nameLow);
    }
};
}
using namespace MaterialValueTree;
extern "C" {
Key* FindKey_1404744E0(Key*, const char*, bool);
float KeyValues_GetFloat_140474A20(Key*, const char*, float);
int ParseInteger_1411ADD80(void*);
int ParseWideInteger_1411ADD54(void*);
const char* GetString_140474AE0(Key*, const char*, const char*);
void SetString_140474FD0(Key*, const char*);
}

static FORCEINLINE int ReadInt(Key* value)
{
    if (!value) return 0;
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->string);
        case 3:
            return static_cast<int>(*reinterpret_cast<float*>(&value->value));
        case 5:
            return ParseWideInteger_1411ADD54(value->wideString);
        case 7:
            return 0;
        default:
            return *reinterpret_cast<int*>(&value->value);
    }
}


static FORCEINLINE Key* FindSection(Key* key)
{
    while (key && key->type != 0)
        key = key->peer;
    return key;
}

// @decomp va=0x1403af490 symbol=ApplyMaterialValues_1403AF490 status=cleaned name=ApplyMaterialValues subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ApplyMaterialValues_1403AF490(Key* dest, Key* source, bool replace)
{
    for (Key* key = source ? source->child : nullptr; key; key = Key::Next(key))
    {
        if (replace && !FindKey_1404744E0(dest, key->Name(), false))
            continue;

        switch (key ? key->type : 0)
        {
            case 1:
            {
                const char* name = key->Name();
                const char* value = GetString_140474AE0(key, nullptr, "");
                if (Key* node = FindKey_1404744E0(dest, name, true))
                    SetString_140474FD0(node, value);
                break;
            }
            case 2:
            {
                int value = ReadInt(key);
                if (Key* node = FindKey_1404744E0(dest, key->Name(), true))
                {
                    *reinterpret_cast<int*>(&node->value) = value;
                    node->type = 2;
                }
                break;
            }
            case 3:
            {
                const char* name = key->Name();
                float value = KeyValues_GetFloat_140474A20(key, nullptr, 0);
                if (Key* node = FindKey_1404744E0(dest, name, true))
                {
                    *reinterpret_cast<float*>(&node->value) = value;
                    node->type = 3;
                }
                break;
            }
            case 4:
            {
                void* value = key->type != 4 ? nullptr : key->value;
                if (Key* node = FindKey_1404744E0(dest, key->Name(), true))
                {
                    node->value = value;
                    node->type = 4;
                }
                break;
            }
        }
    }
    if (replace)
    {
        for (Key* section = FindSection(dest ? dest->child : nullptr); section; section = FindSection(Key::Next(section)))
        {
            Key* patch = FindKey_1404744E0(source, section ? section->Name() : "", false);
            if (patch && !patch->type)
                ApplyMaterialValues_1403AF490(section, patch, replace);
        }
    }
}
