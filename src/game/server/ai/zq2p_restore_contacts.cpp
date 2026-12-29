#include <intrin.h>
#include "tier0/platform.h"

namespace EnemyContacts
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

static FORCEINLINE u32 Index(u32 value)
{
    u32 result;
    _addcarry_u32(0, value, 0, &result);
    return result;
}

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
extern "C" Node* TreeLinks_140F3F8A0(Tree*, byte);
extern "C" byte NewTreeNode_140F3F6E0(Tree*);
extern "C" void Tree_InsertRebalance_140F41890(Tree*, byte);
}
using namespace EnemyContacts;

namespace
{
using namespace EnemyContacts;
struct EntityEntry { Entity* entity; unsigned serial; byte pad[36]; };
struct Field { Tree* tree; };
struct Restore
{
    struct Methods
    {
        void* slots[2];
        void (*RestoreObject)(Restore*, Contact*, void*);
        void* tail[(0x70 - 0x18) / 8];
        int (*ReadCount)(Restore*);
    }* methods;
};
struct Allocator
{
    virtual void Unknown() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" EntityEntry g_entities_14241F1A8[];
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" Contact* CAI_HintCriteria_Ctor_B12(void*);
extern "C" void DeleteSized_14117FCF0(Contact*, size_t);
extern "C" byte g_enemyContactMap_14172BD60;

FORCEINLINE Entity* Resolve(const EntityEntry& entry, unsigned serial, u64 empty)
{
    unsigned left;
    unsigned right;
    left = entry.serial;
    right = _mm_cvtsi128_si32(_mm_cvtsi32_si128(Index(serial)));
    return left != right ? (Entity*)empty : entry.entity;
}

FORCEINLINE void InsertContact(Tree* self, Entity* entity, Contact* contact)
{
    Entry key = {entity, contact};
    byte parent = 0xff;
    byte i = self->root;
    bool left = false;
    while (i != 0xff)
    {
        parent = i;
        const bool less = self->less(key, self->nodes[i].item);
        Node* links = TreeLinks_140F3F8A0(self, i);
        if (less)
        {
            i = links->left;
            left = true;
        }
        else
        {
            i = links->right;
            left = false;
        }
    }
    i = NewTreeNode_140F3F6E0(self);
    auto& node = self->nodes[i];
    node.parent = parent;
    node.left = node.right = 0xff;
    node.color = 0;
    if (parent != 0xff)
    {
        Node* nodes = self->nodes;
        if (left)
            nodes[parent].left = i;
        else
            nodes[parent].right = i;
    }
    else
        self->root = i;
    Tree_InsertRebalance_140F41890(self, i);
    ++self->count;
    auto& result = self->nodes[i].item;
    result.key = key.key;
    result.value = key.value;
}
}

// @decomp va=0x140f01e10 symbol=RestoreEnemyContacts_140F01E10 status=cleaned name=RestoreEnemyContacts::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RestoreEnemyContacts_140F01E10(void*, Field* field, Restore* reader)
{
    Tree* tree = field->tree;
    int count = reader->methods->ReadCount(reader);
    if (!count) return;
    u64 empty = ByteOffset(0);
    do
    {
        --count;
        Allocator* allocator = g_allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            g_allocator_14D40B538 = allocator;
        }
        void* memory = allocator->Allocate(0x6c);
        Contact* contact = memory ? CAI_HintCriteria_Ctor_B12(memory) : (Contact*)empty;
        reader->methods->RestoreObject(reader, contact, &g_enemyContactMap_14172BD60);

        const unsigned handle = *reinterpret_cast<const unsigned*>(contact);
        if (handle != ~0u)
        {
            const EntityEntry& entry = g_entities_14241F1A8[static_cast<u16>(handle)];
            const unsigned serial = handle >> 16;
            if (entry.serial == serial && entry.entity)
            {
                union { Entity* resolved; u64 pointer; };
                resolved = Resolve(entry, serial, empty);
                InsertContact(tree, resolved, contact);
                continue;
            }
        }
        DeleteSized_14117FCF0(contact, 0x6c);
    } while (count);
}
