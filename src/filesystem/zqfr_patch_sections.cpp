// Material system: merges insert and replace KeyValues patch sections into a material.
#include "tier0/platform.h"

namespace KeyValueTree
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Slot2();
    virtual int Symbol(const char*, bool);
    virtual void Slot4();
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
        struct { byte type, options; u16 nameHigh; };
    };
    Key* peer;
    static FORCEINLINE Key* Next(Key* key) { return key ? key->peer : nullptr; }
    Key* child;
    Key* chain;
    void* data;

    static void* operator new(size_t size) noexcept
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->Alloc(int(size));
    }

    FORCEINLINE Key(const char* name)
    {
        symbol = 0;
        nameLow = 0;
        flags = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        string = nullptr;
        wideString = nullptr;
        value = nullptr;
        int id = -1;
        int exact = reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetSymbol(&id, name, true);
        symbol = id;
        nameLow = exact;
        nameHigh = exact >> 8;
    }
};
}
using namespace KeyValueTree;

static_assert(sizeof(Key) == 0x50, "KeyValues size");

static FORCEINLINE Key* NewKey(const char* name)
{
    return new Key(name);
}


extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" void CopyMaterialValues_1403AF800(Key*, Key*);

static FORCEINLINE Key* EnsurePatchSection(Key* parent, const char* name)
{
    Key* node = FindKey_1404744E0(parent, name, false);
    if (!node)
    {
        node = NewKey(name);
        if (!parent->child)
            parent->child = node;
        else
        {
            Key* last = parent->child;
            while (Key::Next(last))
                last = Key::Next(last);
            last->peer = node;
        }
    }
    return node;
}

// @decomp va=0x1403afa40 symbol=MergeMaterialPatchSections status=cleaned name=MergeMaterialPatchSections subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MergeMaterialPatchSections(Key* source, Key* dest)
{
    Key* insert = EnsurePatchSection(dest, "insert");
    Key* replace = EnsurePatchSection(dest, "replace");
    if (Key* from = FindKey_1404744E0(source, "insert", false))
        CopyMaterialValues_1403AF800(from, insert);
    if (Key* from = FindKey_1404744E0(source, "replace", false))
        CopyMaterialValues_1403AF800(from, replace);
}

