// Server reset query.
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Node
{
    void* data;
    Node* next;
    void* owner;
};

extern "C" void Release_140CBCBB0(void*);
extern "C" void DeleteNode_14117FCF0(Node*, size_t);

struct Queue
{
    Node* tail;
    Node* head;

    void Clear()
    {
        while (head)
        {
            Node* node = head;
            head = node->next;
            DeleteNode_14117FCF0(node, sizeof(Node));
        }
        tail = nullptr;
    }
};

struct Vector
{
    float x, y, z;
    void Set(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};

struct Query
{
    byte pad00[0x10];
    void* resource;
    byte pad18[0x10];
    Queue pending;
    byte pad38[0x10];
    Queue completed;
    int count;
    int first, last;
    int pad64;
    int index;
    int pad6c;
    bool status;
    byte pad71[0x2b];
    int slots[4];
    float startTime, endTime, elapsed;
    Vector point;
    int flags;
    bool valid;
    byte padc9[7];
    int source, destination, handle;
    bool active;
    Vector start, end;
    int state;
    float distance, limit, cost;
};

extern "C" Vector g_Zero_167215060;
}

// @decomp va=0x140c96a90 symbol=ResetQuery_140C96A90 status=cleaned name=ResetQuery subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetQuery_140C96A90(Query* query)
{
    Release_140CBCBB0(query->resource);
    query->resource = nullptr;
    query->pending.Clear();
    query->completed.Clear();
    query->state = 0;
    query->start.Set(g_Zero_167215060);
    query->end.Set(g_Zero_167215060);
    query->source = -1;
    query->destination = -1;
    query->distance = 0;
    query->active = false;
    query->limit = FLT_MAX;
    query->cost = 0;
    query->count = 0;
    query->first = -1;
    query->last = -1;
    query->index = -1;
    query->status = false;
    query->slots[0] = -1;
    query->slots[1] = -1;
    query->slots[2] = -1;
    query->slots[3] = -1;
    query->startTime = 0;
    query->endTime = -1;
    query->elapsed = 0;
    volatile u32 nanBits = 0x7fc00000;
    query->point.x = query->point.y = query->point.z = *reinterpret_cast<volatile float*>(&nanBits);
    query->flags = 0;
    query->valid = false;
    query->handle = -1;
}
