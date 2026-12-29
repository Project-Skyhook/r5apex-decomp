// Registers server script class methods for the first-person proxy entity.
#include "game/shared/script_class_registration.h"

using namespace ScriptClasses;

extern "C" Descriptor g_Class_1427D1340;
extern "C" Descriptor g_Class_1423A2C40;
extern "C" Descriptor g_Class_1423A31D8;
extern "C" bool g_Registered_16A358718;
extern "C" void Hide_140FE3D10();
extern "C" void Show_140FE3CC0();

static DECOMP_FORCEINLINE void AddMethod(Descriptor& desc, const char* methodName,
                                          const char* native, void (*callback)())
{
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
    initial.type = 33;
    initial.signature = nullptr;
    initial.code = 0;

    Entry& binding = desc.entries[index];
    binding.help = "";
    binding.name = methodName;
    binding.native = native;
    binding.signature = nullptr;
    binding.code = 0;
    binding.optional = 0;
    binding.returnType = nullptr;
    binding.params = nullptr;
    binding.paramCount = 0;
    binding.type = 0;
    binding.callback = reinterpret_cast<void*>(callback);
}

// @decomp va=0x140f92e00 symbol=Script_RegisterServerFirstPersonProxyClassFuncs status=cleaned name=Script_RegisterServerFirstPersonProxyClassFuncs subsys=server_and_world
extern "C" void Script_RegisterServerFirstPersonProxyClassFuncs()
{
    if (g_Registered_16A358718)
        return;
    g_Registered_16A358718 = true;
    Descriptor& desc = g_Class_1427D1340;
    desc.description = "";
    desc.name = "CFirstPersonProxy";
    desc.native = "CFirstPersonProxy";
    desc.parent = &g_Class_1423A2C40;
    desc.next = &g_Class_1423A31D8;

    u64 hash = 0;
    for (const char* p = "CFirstPersonProxy"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterDescriptor_1410987F0(hash, &desc);

    AddMethod(desc, "HideFirstPersonProxy", "Hide", Hide_140FE3D10);
    AddMethod(desc, "ShowFirstPersonProxy", "Show", Show_140FE3CC0);
}
