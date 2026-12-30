#include "tier0/platform.h"

namespace
{
struct Image
{
    struct Methods
    {
        void* reserved;
        void (*SetImage)(Image*, void*);
    }* methods;
    byte pad[0x2c];
    int state;
    byte flags;
};
struct Column { void* header; byte reserved[0x70]; };
struct Panel
{
    byte pad[0x288];
    Column* columns;
    byte pad290[0x40];
    byte* order;
};
extern "C" Image* Holder_EnsureObj40(void*);

static FORCEINLINE Image* GetHeaderImage(Panel* self, int index)
{
    Column* column = &self->columns[self->order[index]];
    return Holder_EnsureObj40(column->header);
}
}

// @decomp va=0x1404b0600 symbol=ListPanel_SetColumnImage status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ListPanel_SetColumnImage(Panel* self, int column, void* image)
{
    Image* header = GetHeaderImage(self, column);
    header->methods->SetImage(header, image);
    GetHeaderImage(self, column)->flags |= 6;
    GetHeaderImage(self, column)->state = 0;
}
