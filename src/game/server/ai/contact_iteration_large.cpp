// Server AI contact list iteration helpers.
#include "tier0/platform.h"

namespace AIContacts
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
struct Contact { Handle target; };
struct Node
{
    byte left, right, parent;
    byte pad[13];
    Contact* contact;
};
struct Tree
{
    void* allocator;
    Node* nodes;
    byte pad[16];
    byte root;
};
extern Node* At_140F3F8A0(Tree*, byte);
struct Memory
{
    byte pad[24];
    Tree contacts;

    byte first(byte i)
    {
        while (At_140F3F8A0(&contacts, i)->left != 0xff)
            i = At_140F3F8A0(&contacts, i)->left;
        return i;
    }
    byte next(byte i)
    {
        if (At_140F3F8A0(&contacts, i)->right != 0xff)
            return first(At_140F3F8A0(&contacts, i)->right);
        // With no right subtree, walk up until the current node is a left child.
        byte parent = At_140F3F8A0(&contacts, i)->parent;
        while (At_140F3F8A0(&contacts, At_140F3F8A0(&contacts, i)->parent)->right == i)
        {
            i = parent;
            if (i == 0xff)
                break;
            parent = At_140F3F8A0(&contacts, i)->parent;
        }
        return parent;
    }
};
}
using namespace AIContacts;

// @decomp va=0x140f02310 symbol=AI_NextContact_140F02310 status=cleaned name=AI_NextContact subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Contact* AI_NextContact_140F02310(Memory* self, size_t* cursor)
{
    byte i = byte(*cursor);
    while (i != 0xff)
    {
        i = self->next(i);
        *cursor = i;
        if (i == 0xff)
            return nullptr;
        auto contact = self->contacts.nodes[i].contact;
        if (contact->target.get())
            return contact;
    }
    return nullptr;
}

// @decomp va=0x140f02250 symbol=AI_FirstContact_140F02250 status=cleaned name=AI_FirstContact subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Contact* AI_FirstContact_140F02250(Memory* self, size_t* cursor)
{
    byte i = self->first(self->contacts.root);
    *cursor = i;
    if (i == 0xff)
        return nullptr;
    auto contact = self->contacts.nodes[i].contact;
    if (contact->target.get())
        return contact;
    return AI_NextContact_140F02310(self, cursor);
}
