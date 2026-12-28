#pragma once
#include "tier0/platform.h"
#include <intrin.h>

struct SQVM_CEG;
namespace ScriptNumeric { struct VM; }

namespace ScriptClasses
{
struct MemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" MemAlloc* CreateGlobalMemAlloc(); // 0x140462930
extern "C" MemAlloc* g_pMemAlloc; // 0x14d40b538

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    u8 flags;
    u8 optional;
    int paramCount;
    void* signature;
    int code;
    int type;
    void* storage;
    s64 capacity;
    s64 growSize;
    int count;
    void* callback;
};

static_assert(sizeof(Entry) == 0x68, "Script binding size");

struct Descriptor
{
    const char* name;
    const char* native;
    const char* description;
    void* parent;
    Entry* entries;
    s64 capacity;
    s64 growSize;
    int count;
    u8 pad[0x34];
    void* next;
};

extern "C" void RegisterDescriptor_1410987F0(u64 hash, Descriptor* desc);

template<bool Server = false, class Callback>
static DECOMP_FORCEINLINE void RegisterClass(bool& initialized, Descriptor& desc, Descriptor& parent,
                                            const char* className, const char* description,
                                            const char* methodName, const char* help,
                                            Callback callback, int returnType, void* next = nullptr)
{
    if (initialized)
        return;
    initialized = true;
    desc.description = description;
    desc.name = className;
    desc.native = className;
    desc.parent = &parent;
    desc.next = next;

    if (Server)
    {
        u64 hash = 0;
        for (const char* p = className; *p; ++p)
        {
            hash += *p;
            hash += hash << 10;
            hash ^= hash >> 6;
        }
        RegisterDescriptor_1410987F0(hash, &desc);
    }

    int index = desc.count;
    s64 required = index + 1;
    s64 capacity = desc.capacity;
    if (required - capacity > 0 && desc.growSize >= 0)
    {
        s64 grow = desc.growSize;
        if (grow)
            capacity = ((required - 1) / grow + 1) * grow;
        else
        {
            if (!capacity)
                capacity = 1;
            while (capacity < required)
                capacity *= 2;
            // Keep the shared overflow check after the doubling loop.
            capacity = _mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity));
        }

        if (capacity < required)
        {
            if (!capacity && required < 0)
                capacity = -1;
            else
                while (capacity < required)
                    capacity = (capacity + required) / 2;
        }
        desc.capacity = capacity;
        if (desc.entries)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            desc.entries = static_cast<Entry*>(g_pMemAlloc->Realloc(desc.entries, desc.capacity * sizeof(Entry)));
        }
        else
        {
            size_t bytes = desc.capacity * sizeof(Entry);
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            desc.entries = static_cast<Entry*>(g_pMemAlloc->Alloc(bytes));
        }
    }

    ++desc.count;
    Entry& initial = desc.entries[index];
    initial.storage = nullptr;
    initial.capacity = 0;
    initial.growSize = 0;
    initial.count = 0;
    initial.native = nullptr;
    initial.help = nullptr;
    initial.returnType = nullptr;
    initial.params = nullptr;
    initial.flags = 1;
    initial.optional = false;
    initial.signature = nullptr;
    initial.code = 0;
    initial.type = 33;

    Entry& binding = desc.entries[index];
    binding.help = help;
    binding.name = methodName;
    binding.native = methodName;
    binding.signature = nullptr;
    binding.code = 0;
    binding.optional = 0;
    binding.returnType = nullptr;
    binding.params = nullptr;
    binding.paramCount = 0;
    binding.callback = reinterpret_cast<void*>(callback);
    binding.type = returnType;
}
} // namespace ScriptClasses
