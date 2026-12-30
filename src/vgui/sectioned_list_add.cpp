#include "tier0/platform.h"

namespace
{
struct Slot { void* row; byte reserved[8]; };
struct Rows { void** data; byte reserved[16]; int count; };
struct Panel
{
    struct Methods
    {
        void* reserved[249];
        void (*ModifyItem)(Panel*, int, int, void*);
    }* methods;
    byte pad[0x2b0];
    Slot* slots;
    byte pad2C0[0x68];
    Rows rows;
    byte pad348[0x29];
    bool dirty;
};
extern "C" int AllocateRow_1404EBDF0(Panel*, int, void*);
extern "C" void UtlVec8_AddToTail(Rows*);
}

// @decomp va=0x1404ea010 symbol=SectionedList_AddItem status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int SectionedList_AddItem(Panel* self, int section, void* values)
{
    int index = AllocateRow_1404EBDF0(self, section, values);
    self->methods->ModifyItem(self, index, section, values);
    Slot* slot = &self->slots[index];
    int pos = self->rows.count;
    UtlVec8_AddToTail(&self->rows);
    self->rows.data[pos] = slot->row;
    self->dirty = true;
    return index;
}
