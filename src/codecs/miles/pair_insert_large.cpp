// Source Engine vscript (codecs/miles): Miles_InsertPair implementation.
#include "tier0/platform.h"


namespace
{
struct Heap;
struct Methods
{
    void* reserved;
    void* (*allocate)(Heap*, size_t);
};
struct Heap { Methods* methods; };
struct Value { u32 tag, pad; u64 data; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();

struct Item
{
    Value key, value;
    void* context;
    Item* chain;
    Item* prev;
    Item* next;
};
struct Shared { u8 prefix[0x4050]; u8 refs[0x3e0]; int index; };
struct VM { u8 reserved[0x60]; Shared* shared; };
struct Entry { Value value; int count; };
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" Entry* Lookup_140B34650(void*, Value*, void**, void**, bool);
}

// @decomp va=0x141049e70 symbol=Miles_InsertPair_141049E70 status=cleaned name=Miles_InsertPair subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_InsertPair_141049E70(VM* vm, Item* parent, const Value* key, const Value* value, void* context, Item** head)
{
    Bytes_14D4F3900[vm->shared->index] += sizeof(Item);
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    auto* item = static_cast<Item*>(Heap_14D40B538->methods->allocate(Heap_14D40B538, sizeof(Item)));
    Total_14D4F38F8 += sizeof(Item);
    item->prev = parent;
    item->next = parent->next;
    parent->next = item;
    item->next->prev = item;

    void* slot;
    void* previous;
    item->key = *key;
    if (item->key.tag & 0x8000000)
        ++Lookup_140B34650(vm->shared->refs, &item->key, &slot, &previous, true)->count;
    item->value = *value;
    if (item->value.tag & 0x8000000)
        ++Lookup_140B34650(vm->shared->refs, &item->value, &slot, &previous, true)->count;

    item->context = context;
    item->chain = *head;
    *head = item;
}
