// Material system: copies material parameter KeyValues between definitions.
// @decomp-ltcg
#include "tier0/platform.h"

namespace CopyValueTree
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
using namespace CopyValueTree;
extern "C" {
Key* FindKey_1404744E0(Key*, const char*, bool);
float KeyValues_GetFloat_140474A20(Key*, const char*, float);
int KeyValues_GetInt(Key*, const char*, int);
const char* GetString_140474AE0(Key*, const char*, const char*);
void SetString_140474FD0(Key*, const char*);
}

static FORCEINLINE Key* FindValue(Key* key)
{
    while (key && key->type == 0)
        key = key->peer;
    return key;
}

// @decomp va=0x1403af800 symbol=CopyMaterialValues_1403AF800 status=cleaned name=CopyMaterialValues subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CopyMaterialValues_1403AF800(Key* source, Key* dest)
{
    for (Key* key = FindValue(source ? source->child : nullptr); key; key = FindValue(Key::Next(key)))
    {
        switch (key ? key->type : 0)
        {
            case 1:
            {
                const char* name = key ? key->Name() : "";
                const char* value = GetString_140474AE0(key, nullptr, "");
                if (Key* node = FindKey_1404744E0(dest, name, true))
                    SetString_140474FD0(node, value);
                break;
            }
            case 2:
            {
                const char* name = key ? key->Name() : "";
                int value = KeyValues_GetInt(key, nullptr, 0);
                if (Key* node = FindKey_1404744E0(dest, name, true))
                {
                    *reinterpret_cast<int*>(&node->value) = value;
                    node->type = 2;
                }
                break;
            }
            case 3:
            {
                const char* name = key ? key->Name() : "";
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
                void* value = key && key->type == 4 ? key->value : nullptr;
                if (Key* node = FindKey_1404744E0(dest, key ? key->Name() : "", true))
                {
                    node->value = value;
                    node->type = 4;
                }
                break;
            }
        }
    }
}
