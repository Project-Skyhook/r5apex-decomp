// Interns strings in the script VM string table.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct String
{
    void** methods;
    int refs;
    void* weakRef;
    int context;
    byte pad[0x30 - 0x1c];
    int length;
    u64 hash;
    char text[1];
};
struct Bucket
{
    String* string;
    u64 hash;
    int head;
    int next;
};
struct StringTable
{
    Bucket* entries;
    int reserved;
    int capacity;
    int count;
    int context;
};
struct Allocator
{
    struct
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_ScriptBytes_14D4F38F8;
extern "C" void* g_StringMethods_1414D6148[];
extern "C" int CompareBytes_14119FEF0(const void*, const void*, size_t);
extern "C" void* CopyBytes_14119E100(void*, const void*, size_t);
extern "C" void InsertString_140B34A60(StringTable*, String*, u64, unsigned);
}

// @decomp va=0x140b34c60 symbol=InternScriptString_140B34C60 status=matched name=InternScriptString subsys=particles
extern "C" DECOMP_NOINLINE String* InternScriptString_140B34C60(StringTable* table, const char* text, int length)
{
    if (length < 0)
        length = static_cast<int>(strlen(text));
    const size_t size = length;
    const size_t blocks = size / 8;
    u64 hash = size;
    for (size_t i = size & ~size_t(7); i < size; ++i)
    {
        const u32 byteValue = static_cast<u32>(static_cast<signed char>(text[i]));
        hash ^= static_cast<s32>(byteValue << ((size - i) * 4));
    }
    for (size_t i = 0; i < blocks; ++i)
    {
        u64 block;
        memcpy(&block, text + i * sizeof(block), sizeof(block));
        hash ^= block + (hash << 5) + (hash >> 2);
    }

    const auto bucketIndex = static_cast<unsigned>(hash % table->capacity);
    Bucket* bucket = &table->entries[static_cast<int>(bucketIndex)];
    if (bucket->head)
    {
        Bucket* entry = bucket + (static_cast<s64>(bucket->head) - 100000000);
        for (;;)
        {
            if (entry->hash == hash)
            {
                String* string = entry->string;
                if (string->length == length && CompareBytes_14119FEF0(text, string->text, size) == 0)
                    return string;
            }
            if (!entry->next)
                break;
            entry += entry->next;
        }
    }
    const unsigned allocationSize = static_cast<unsigned>(length) + 0x48u;
    auto* counter = &g_ContextBytes_14D4F3900[table->context];
    _ReadWriteBarrier();

    *counter += allocationSize;
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    auto* string = static_cast<String*>(allocator->methods->Alloc(allocator, allocationSize));
    const int context = table->context;
    g_ScriptBytes_14D4F38F8 += allocationSize;
    string->refs = 0;
    string->weakRef = nullptr;
    string->context = context;
    string->methods = g_StringMethods_1414D6148;
    CopyBytes_14119E100(string->text, text, size);
    string->text[size] = 0;
    string->length = length;
    string->hash = hash;
    InsertString_140B34A60(table, string, hash, bucketIndex);
    return string;
}
