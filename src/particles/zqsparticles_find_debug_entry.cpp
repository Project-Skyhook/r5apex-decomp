#include <string.h>
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct String
{
    union
    {
        char buffer[16];
        char* external;
    };
    size_t size, capacity;

    FORCEINLINE const char* Data() const { return capacity < 16 ? buffer : external; }
};
struct Key
{
    int id;
    int scratch;
    String name;
    String value;
};
struct Node
{
    Node* left;
    Node* parent;
    Node* right;
    byte color, nil;
    Key entry;
};
struct Debugger { byte pad[0xa48]; Node* head; };
extern "C" void Assign_1401E1300(String*, const char*, size_t);
extern "C" void Release_1401E12A0(String*);
extern "C" bool Process_140B259D0(Debugger*, void*, const char*);
extern "C" const char g_Empty_141324120[];
extern "C" const __m128i g_StringInit_1415BCB10;
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}


}

// @decomp va=0x140b25830 symbol=FindDebugEntry_140B25830 status=cleaned name=FindDebugEntry subsys=particles
extern "C" DECOMP_NOINLINE bool FindDebugEntry_140B25830(Debugger* debugger, void* vm, int id, const char* name)
{
    Key key;
    key.id = id;
    key.scratch = id;
    key.name.size = 0;
    key.name.capacity = 15;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&key.value.size), g_StringInit_1415BCB10);
    key.name.buffer[0] = 0;
    key.value.buffer[0] = 0;
    size_t length = strlen(name);
    Assign_1401E1300(&key.name, name, length);

    Node* found = debugger->head;
    Node* current = found->parent;
    u64 address;
    _addcarry_u64(0, u64(found), 0, &address);
    Node* head = reinterpret_cast<Node*>(address);
    while (!current->nil)
    {
        if (current->entry.id < key.id ||
            (current->entry.id == key.id && Compare_140466D30(current->entry.name.Data(), key.name.Data()) < 0))
            current = current->right;
        else
        {
            found = current;
            current = current->left;
        }
    }
    head = reinterpret_cast<Node*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(head))));
    if (found == head || key.id < found->entry.id ||
        (key.id == found->entry.id && Compare_140466D30(key.name.Data(), found->entry.name.Data()) < 0))
        found = head;
    Release_1401E12A0(&key.value);
    Release_1401E12A0(&key.name);
    if (found == debugger->head)
        return false;
    if (found->entry.value.size)
    {
        const auto* value = &found->entry.value;
        size_t capacity = _mm_cvtsi128_si64(_mm_cvtsi64_si128(value->capacity));
        const auto* data = capacity < 16 ? value->buffer : value->external;
        if (*reinterpret_cast<const volatile byte*>(data) != static_cast<byte>(*g_Empty_141324120))
            return Process_140B259D0(debugger, vm, capacity < 16 ? value->buffer : value->external);
    }
    return true;
}
