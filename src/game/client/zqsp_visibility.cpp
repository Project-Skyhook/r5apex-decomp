#include "tier0/platform.h"

namespace LeafVisibility
{
struct Config
{
    byte pad[0x6c];
    int enabled;
};
struct View
{
    u32 fields[4];
    byte flags, layer;
};
struct Collection
{
    void* storage;
    u64 used;
    u32 grow;
    bool external;
};
struct Visibility
{
    byte data[0x8014];
    u32 count;
    byte gap[8];
    void* head;
    byte more[0x8000];
    void* extra;
    void* context;
    u32 state;
    byte pad[4];
    View view;
    u32 budgets[3];
    Collection sets[3];
    u32 active;
    byte reserved[0x8014];
    u32 world, entities, leaves, first, last, size;
    bool valid;
    u64 bits[1];
};
static_assert(offsetof(Visibility, view) == 0x10040 && offsetof(Visibility, bits) == 0x180e0, "Visibility layout");
extern "C" Config* Settings_1422C0E98;
extern "C" u32 Count_16434FF50, Entities_1693B4C7C, Leaves_1693B4C80, Size_1693B4C4C, World_1693B4C74;
extern "C" void* (*Alloc_14C1DF350)(u32, byte);
extern "C" void* Clear_14119FFD0(void*, int, size_t);
static FORCEINLINE u32 Capacity()
{
    u32 count = Count_16434FF50;
    if (Settings_1422C0E98->enabled)
        count = 128;
    return count;
}
static FORCEINLINE void InitSet(Collection& c)
{
    c.storage = nullptr;
    c.used = 0;
    c.grow = 4;
    c.external = false;
}
}
using namespace LeafVisibility;

// @decomp va=0x140914b70 symbol=AllocLeafVisibility_140914B70 status=cleaned name=sub_140914b70 subsys=client_entities
extern "C" DECOMP_NOINLINE Visibility* AllocLeafVisibility_140914B70(const View* view, bool extra)
{
    u32 entities = Entities_1693B4C7C >> 6;
    u32 leaves = Leaves_1693B4C80 >> 6;
    u32 first = Capacity();
    first += leaves;
    u32 last = first + ((Size_1693B4C4C + 63) >> 6);
    u32 more = Capacity();
    u32 words = last + more;

    auto* v = static_cast<Visibility*>(Alloc_14C1DF350(u32(offsetof(Visibility, bits)) + words * 8, 20));
    v->extra = extra ? Alloc_14C1DF350(0x40000, 21) : nullptr;

    u32 rounded = Size_1693B4C4C + 63;
    v->world = (World_1693B4C74 + 63) >> 6;
    v->entities = entities;
    v->leaves = leaves;
    v->first = first;
    v->last = last;
    v->size = rounded >> 6;
    v->count = 0;
    v->head = nullptr;
    v->context = nullptr;
    v->state = 0;

    v->view.fields[0] = view->fields[0];
    v->view.fields[1] = view->fields[1];
    v->view.fields[2] = view->fields[2];
    v->view.fields[3] = view->fields[3];
    v->view.flags = view->flags;
    v->view.layer = view->layer;
    v->budgets[0] = 0x3000;
    v->budgets[1] = 0x3000;
    v->budgets[2] = 0x3000;
    InitSet(v->sets[0]);
    InitSet(v->sets[1]);
    InitSet(v->sets[2]);
    v->active = 0;
    v->valid = false;
    Clear_14119FFD0(v->bits + v->first, 0, (size_t(rounded) >> 6) * sizeof(u64));
    return v;
}
