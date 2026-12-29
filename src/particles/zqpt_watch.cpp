// Removes a Squirrel debugger watch entry by ID or sends an XML error if missing.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct VM
{
    byte pad[0x60];
    byte* shared;
};
struct String
{
    char buffer[16];
    size_t size, capacity;
};
struct Object
{
    u32 type, flags;
    void* ref;
};
struct Watch
{
    int id;
    String name;
    int active;
    Object first;
    int state;
    Object second;
    byte reserved[8];
};
struct Node
{
    Node* left;
    Node* parent;
    Node* right;
    byte color, nil;
    Watch value;
};
struct Tree
{
    Node* head;
    size_t count;
};
struct Server
{
    byte pad[0xa0c];
    int depth;
    VM* vm;
    byte padA18[0x50];
    Tree points;
    byte padA78[0xf14 - 0xa78];
    char buffer[1024];
    unsigned used;
};
extern "C" const char g_CRLF_141334918[3];
extern "C" void Assign_1401E1300(String*, const char*, size_t);
extern "C" void Release_1401E12A0(String*);
extern "C" void Unlink_140B34440(void*, Object*);
extern "C" void** Erase_140B29880(Tree*, void**, void*);
extern "C" bool SQDbgServer_BlockingSend(Server*, const char*, int);
extern "C" void StartElement_140B29370(Server*, const char*);
extern "C" void SetAttribute_140B294A0(Server*, const char*, const char*);
extern "C" void SQDbgServer_EndElem_140B296E0(Server*, const char*);

static FORCEINLINE bool Flush(Server* self)
{
    if (self->used)
    {
        if (!SQDbgServer_BlockingSend(self, self->buffer, self->used))
            return false;
        self->used = 0;
    }
    return true;
}

template<size_t N>
static FORCEINLINE void Write(Server* self, const char (&text)[N])
{
    const unsigned length = N - 1;
    if (self->used + length > sizeof(self->buffer))
    {
        if (!Flush(self))
            return;
        if (self->used + length > sizeof(self->buffer))
        {
            SQDbgServer_BlockingSend(self, text, length);
            return;
        }
    }
    memcpy(self->buffer + self->used, text, length);
    self->used += length;
}
}

// @decomp va=0x140b28090 symbol=RemoveWatch_140B28090 status=cleaned name=RemoveWatch subsys=particles
extern "C" DECOMP_NOINLINE void RemoveWatch_140B28090(Server* self, int id)
{
    Watch key;
    key.id = id;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&key.name.size), _mm_set_epi64x(15, 0));
    key.name.buffer[0] = 0;
    Assign_1401E1300(&key.name, "", 0);
    int needle = _mm_cvtsi128_si32(_mm_cvtsi32_si128(key.id));
    key.active = 0;
    Node* head = self->points.head;
    Node* item = head;
    Node* current = head->parent;
    while (!current->nil)
    {
        if (current->value.id < needle)
            current = current->right;
        else
        {
            item = current;
            current = current->left;
        }
    }
    head = reinterpret_cast<Node*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(head))));
    if (item == head || needle < item->value.id)
        item = head;
    Release_1401E12A0(&key.name);
    if (item == self->points.head)
    {
        self->depth = -1;
        Write(self, "<?xml version='1.0' encoding='utf-8'?>");
        StartElement_140B29370(self, "error");
        SetAttribute_140B294A0(self, "desc", "the watch does not exists");
        SQDbgServer_EndElem_140B296E0(self, "error");
        Write(self, g_CRLF_141334918);
        Flush(self);
    }
    else
    {
        if (item->value.active == 1)
        {
            Object first = item->value.first;
            Object second = item->value.second;
            if (!item->value.state && (second.type & 0x8000000))
                Unlink_140B34440(self->vm->shared + 0x4050, &second);
            if (first.type & 0x8000000)
                Unlink_140B34440(self->vm->shared + 0x4050, &first);
        }
        void* next;
        Erase_140B29880(&self->points, &next, item);
    }
}
