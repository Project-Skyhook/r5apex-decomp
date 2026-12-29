#include <intrin.h>
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GridButtonListPanel::vfunc_129 (GridList_OnKeyCodeTyped).
// ---------------------------------------------------------------------------

namespace GridKeyValuePair
{
struct System
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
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
    union { void* value; int integer; };
    byte reserved[8];
    union
    {
        int flags;
        struct { byte type, options; u16 nameHigh; };
    };
    Key* peer;
    Key* child;
    Key* chain;
    byte reservedTail[8];

    FORCEINLINE void Init(const char* name)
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
static_assert(sizeof(Key) == 0x50, "KeyValues allocation size");
}
using namespace GridKeyValuePair;

namespace
{
struct GridList
{
    struct Methods
    {
        void* reserved[56];
        void (*PostActionSignal)(GridList*, Key*);
    }* methods;
    byte pad[0x2e8];
    int count;
    byte reserved[0x38];
    int columns;
    int selected;
};

struct KeyAllocator
{
    struct Methods
    {
        void* reserved;
        Key* (*Allocate)(KeyAllocator*, size_t);
    }* methods;
};

extern "C" void ButtonList_OnKeyCodeTyped_14049EA60(GridList*, int);
extern "C" void GridList_Select_1409304F0(GridList*, int);

static FORCEINLINE Key* NewSelectionChanged()
{
    auto* pool = reinterpret_cast<KeyAllocator*>(g_KeyValues_141F105C0);
    Key* key = pool->methods->Allocate(pool, sizeof(Key));
    if (key)
    {
        key->Init("ButtonSelectionChanged");
        return key;
    }
    return nullptr;
}
}

// @decomp va=0x140930700 symbol=GridList_OnKeyCodeTyped status=cleaned name=GridButtonListPanel::vfunc_129 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridList_OnKeyCodeTyped(GridList* list, int key)
{
    if (static_cast<unsigned>(key) - 88 > 3)
    {
        ButtonList_OnKeyCodeTyped_14049EA60(list, key);
        return;
    }

    int next = list->selected;
    if (next == -1)
        return;

    if (key == 88)
        next -= list->columns;
    else if (key == 90)
        next += list->columns;
    else if (key == 89)
        --next;
    else if (key == 91)
        ++next;

    const int columns = list->columns;
    const int count = list->count;
    unsigned roundedCount;
    _addcarry_u32(0, count - 1, columns, &roundedCount);
    const int lastRow = static_cast<int>(roundedCount) / columns - 1;
    if (next / columns >= lastRow && next >= count)
        next = count - 1;
    if (next < 0 || next >= count)
        return;

    GridList_Select_1409304F0(list, next);
    list->methods->PostActionSignal(list, NewSelectionChanged());
}
