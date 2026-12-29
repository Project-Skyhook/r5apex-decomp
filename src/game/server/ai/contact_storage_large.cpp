// Server AI contact record lookup and insertion helpers.
#include "tier0/platform.h"

namespace EnemyContacts
{
struct Entity;
struct Contact;
struct Entry
{
    Entity* key;
    Contact* value;
};
struct Node
{
    byte left, right, parent, color;
    Entry item;
};
struct Tree
{
    bool (*less)(const Entry&, const Entry&);
    Node* nodes;
    byte capacity;
    byte pad[15];
    byte root, count, free, last;
};
extern Node* At_140F3F8A0(Tree*, byte);
extern byte Allocate_140F3F6E0(Tree*);
extern void Balance_140F41890(Tree*, byte);
}
using namespace EnemyContacts;

// @decomp va=0x140f35900 symbol=AI_FindContact_140F35900 status=cleaned name=AI_FindContact subsys=ai_and_nav
extern "C" DECOMP_NOINLINE byte AI_FindContact_140F35900(Tree* self, Entity* const& entity)
{
    Entry key;
    key.key = entity;
    byte i = self->root;
    while (i != 0xff)
    {
        if (self->less(key, self->nodes[i].item))
            i = At_140F3F8A0(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = At_140F3F8A0(self, i)->right;
        else
            break;
    }
    return i;
}

// @decomp va=0x140f359b0 symbol=AI_InsertContact_140F359B0 status=cleaned name=AI_InsertContact subsys=ai_and_nav
extern "C" DECOMP_NOINLINE byte AI_InsertContact_140F359B0(Tree* self, Entity* const& entity, Contact* const& contact)
{
    Entry key = {entity, contact};
    byte parent = 0xff;
    byte i = self->root;
    bool left = false;
    while (i != 0xff)
    {
        parent = i;
        if (self->less(key, self->nodes[i].item))
        {
            i = At_140F3F8A0(self, i)->left;
            left = true;
        }
        else
        {
            i = At_140F3F8A0(self, i)->right;
            left = false;
        }
    }
    i = Allocate_140F3F6E0(self);
    auto& node = self->nodes[i];
    node.parent = parent;
    node.left = node.right = 0xff;
    node.color = 0;
    if (parent != 0xff)
    {
        if (left)
            self->nodes[parent].left = i;
        else
            self->nodes[parent].right = i;
    }
    else
        self->root = i;
    Balance_140F41890(self, i);
    ++self->count;
    auto& result = self->nodes[i].item;
    result.key = key.key;
    result.value = key.value;
    return i;
}
