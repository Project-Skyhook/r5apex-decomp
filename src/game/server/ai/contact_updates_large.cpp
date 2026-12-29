// Server AI contact deletion and score update helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace AIContactUpdate
{
struct Contact
{
    byte pad[0x60];
    float score;
    bool visible;
    byte tail[7];
};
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
struct Limits
{
    byte pad[0x7b0];
    float minimum, maximum;
    float gain, loss;
};
extern void Clear_140F35B90(Tree*);
extern void Delete_14117FCF0(Contact*, size_t);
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
using namespace AIContactUpdate;

// @decomp va=0x140f02f10 symbol=AI_DeleteContacts_140F02F10 status=cleaned name=AI_DeleteContacts subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_DeleteContacts_140F02F10(Memory* self)
{
    for (byte i = self->first(self->contacts.root); i != 0xff; i = self->next(i))
        Delete_14117FCF0(self->contacts.nodes[i].contact, sizeof(Contact));
    Clear_140F35B90(&self->contacts);
}

// @decomp va=0x140f03250 symbol=AI_UpdateContactScores_140F03250 status=cleaned name=AI_UpdateContactScores subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_UpdateContactScores_140F03250(Memory* self, const Limits* limits, float dt)
{
    for (byte i = self->first(self->contacts.root); i != 0xff; i = self->next(i))
    {
        auto contact = self->contacts.nodes[i].contact;
        if (!contact)
            continue;
        if (contact->visible)
        {
            contact->score += dt * limits->gain;
            contact->score = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(contact->score), _mm_set_ss(limits->maximum)));
        }
        else
        {
            contact->score -= dt * limits->loss;
            contact->score = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(contact->score), _mm_set_ss(limits->minimum)));
        }
    }
}
