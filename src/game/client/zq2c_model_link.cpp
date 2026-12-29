#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

namespace ModelLinks
{
constexpr unsigned Invalid = 0xffff;
struct Leaf
{
    u16 id, object;
    u16 prev, next;
};
struct Object
{
    int id;
    u16 leaf, pad;
    u16 prev, next;
};
template<class Node>
struct Pool
{
    Node *data;
    byte pad[16];
    unsigned first, last, free, count;
    byte pad2[16];
};

struct Links
{
    Pool<Leaf> leaves;
    Pool<Object> objects;
    u16 *(*LeafHead)(u16);
    u16 *(*ObjectHead)(int);
};

extern "C"
{
    unsigned Allocate_1406B5D10(Pool<Leaf>*);
    unsigned Allocate_1406B5FA0(Pool<Object>*);
    void Detach_1406B5C80(Pool<Leaf>*, unsigned);
    void Detach_1406B5F10(Pool<Object>*, unsigned);
}

static FORCEINLINE Leaf& Previous(Pool<Leaf>& pool, u16 index)
{
    return pool.data[index];
}

static FORCEINLINE Object& Previous(Pool<Object>& pool, u16 index)
{
    auto address = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&pool)));
    return reinterpret_cast<Pool<Object>*>(address)->data[index];
}

template<class Node>
static FORCEINLINE void Insert(Pool<Node>& pool, unsigned index, u16& head,
                               void (*detach)(Pool<Node>*, unsigned))
{
    u16 next = head;
    if (next != Invalid)
    {
        detach(&pool, index);
        Node& node = pool.data[index];
        node.next = next;
        Node& after = pool.data[next];
        u16 prev = after.prev;
        node.prev = prev;
        after.prev = (u16)index;
        if (prev == Invalid)
            pool.first = index;
        else
            Previous(pool, prev).next = (u16)index;
        ++pool.count;
    }
    head = (u16)index;
}

template<class Node>
static FORCEINLINE unsigned Allocate(Pool<Node>& pool, unsigned (*allocate)(Pool<Node>*))
{
    unsigned index = allocate(&pool);
    return index == Invalid ? Invalid : index;
}

// @decomp va=0x140697250 symbol=AddModelLink_140697250 status=cleaned name=AddModelLink subsys=client_entities
extern "C" bool AddModelLink_140697250(Links *links, int object, u16 leaf)
{
    unsigned leafIndex = Allocate(links->leaves, Allocate_1406B5D10);
    unsigned objectIndex = Allocate(links->objects, Allocate_1406B5FA0);
    if (leafIndex == Invalid || objectIndex == Invalid)
        return false;
    links->leaves.data[leafIndex].id = leaf;
    links->leaves.data[leafIndex].object = (u16)objectIndex;
    links->objects.data[objectIndex].id = object;
    links->objects.data[objectIndex].leaf = (u16)leafIndex;
    Insert(links->leaves, leafIndex, *links->ObjectHead(object), Detach_1406B5C80);
    Insert(links->objects, objectIndex, *links->LeafHead(leaf), Detach_1406B5F10);
    return true;
}
}
