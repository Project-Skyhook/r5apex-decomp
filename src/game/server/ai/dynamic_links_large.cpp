// Server AI dynamic link name and enable-state setters.
#include "tier0/platform.h"

namespace AILinks
{
struct Entity;
struct Entry { Entity* ptr; unsigned serial; byte pad[36]; };
extern Entry entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = entries_14241F1A8[static_cast<unsigned short>(value)];
        return entry.serial == (value >> 16) ? entry.ptr : nullptr;
    }
};
struct Entity
{
    byte pad[0xb30];
    const char* name;
    bool enabled;
};
struct Controller
{
    byte pad[0xb10];
    Handle* links;
    byte pad2[16];
    int count;
    byte pad3[12];
    const char* name;
    int state;
    bool enabled;

    // Replace an expired link with the last handle without preserving order.
    int remove(int i)
    {
        int size = count;
        if (size > 0)
        {
            if (i != size - 1)
            {
                links[i] = links[size - 1];
                size = count;
            }
            count = --size;
        }
        return size;
    }
};
struct Input
{
    byte pad[16];
    union
    {
        const char* text;
        bool flag;
    };
    byte pad2[12];
    int type;
};
}
using namespace AILinks;

// @decomp va=0x140efa3f0 symbol=AI_SetLinkName_140EFA3F0 status=cleaned name=AI_SetLinkName subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetLinkName_140EFA3F0(Controller* self, const Input* input)
{
    self->name = input->type == 2 ? input->text : nullptr;
    for (int i = 0; i < self->count; ++i)
    {
        if (!self->links[i].get())
        {
            if (i >= self->remove(i))
                break;
        }
        self->links[i].get()->name = self->name;
    }
}

// @decomp va=0x140efa4f0 symbol=AI_SetLinkEnabled_140EFA4F0 status=cleaned name=AI_SetLinkEnabled subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetLinkEnabled_140EFA4F0(Controller* self, const Input* input)
{
    self->enabled = input->type == 6 ? input->flag : false;
    for (int i = 0; i < self->count; ++i)
    {
        if (!self->links[i].get())
        {
            if (i >= self->remove(i))
                break;
        }
        self->links[i].get()->enabled = self->enabled;
    }
}
