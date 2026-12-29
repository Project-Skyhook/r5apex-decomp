#include <new>
#include "game/shared/script_class_registration.h"

namespace
{
using namespace ScriptClasses;

extern "C" Descriptor g_Class_142327830;
extern "C" Descriptor g_Class_141F30CF0;
extern "C" bool g_Registered_16A2DFD10;

extern "C" int Append_140697E40(Entry**);
extern "C" void Reserve_140317430(void**, s64);
extern "C" void Grow_1401E9C50(void**, s64);
extern "C" void Method_14070D010();
extern "C" void Method_1408FDE30();
extern "C" void Method_1408FDD70();
extern "C" void Method_1408FDCB0();
extern "C" void Method_1408FDBF0();
extern "C" void Method_1408FDB30();
extern "C" void Method_1408FDA70();
extern "C" void Method_1408FD9B0();
extern "C" void Method_1408FD8F0();
extern "C" void Method_1408FD870();
extern "C" void Method_1408FD7D0();

static DECOMP_FORCEINLINE void InitializeEntry(Entry& initial)
{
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
}

template<bool Alternate = false, bool Task = false>
static DECOMP_FORCEINLINE int Append()
{
    Descriptor& desc = g_Class_142327830;
    int index = desc.count;
    s64 required = index + 1;
    s64 capacity = desc.capacity;
    if (required - capacity > 0 && desc.growSize >= 0)
    {
        s64 grow = desc.growSize;
        if (grow)
        {
            unsigned __int64 result;
            if (Alternate)
            {
                capacity = required - 1;
                capacity -= capacity % grow;
                _addcarry_u64(0, capacity, grow, &result);
            }
            else
            {
                capacity = grow - (required - 1) % grow;
                _addcarry_u64(0, capacity, required - 1, &result);
            }
            capacity = result;
        }
        else
        {
            if (!capacity)
                capacity = 1;
            if (capacity < required)
            {
                do { capacity *= 2; } while (capacity < required);
                _ReadWriteBarrier();
            }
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
    if (Task)
    {
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(desc.entries), &storage);
        u64 offset = s64(index) * sizeof(Entry);
        _addcarry_u64(0, 0, offset, &offset);
        InitializeEntry(*reinterpret_cast<Entry*>(offset + storage));
    }
    else
    {
        u64 offset = s64(index) * sizeof(Entry);
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(desc.entries), &storage);
        InitializeEntry(*reinterpret_cast<Entry*>(offset + storage));
    }
    return index;
}

static DECOMP_FORCEINLINE void AddParameter(Entry& binding, int type)
{
    int index = binding.count;
    s64 growth = s64(index + 1) - binding.capacity;
    if (growth > 0)
        Grow_1401E9C50(&binding.storage, growth);
    ++binding.count;
    static_cast<int*>(binding.storage)[index] = type;
}

static DECOMP_FORCEINLINE void AddTypedParameter(Entry& binding, int type)
{
    int index = binding.count;
    s64 growth = s64(index + 1) - binding.capacity;
    int count = index;
    if (growth > 0)
    {
        Grow_1401E9C50(&binding.storage, growth);
        count = binding.count;
    }
    binding.count = count + 1;
    static_cast<int*>(binding.storage)[index] = type;
}

}

// @decomp va=0x140878d20 symbol=RegisterPlayerTasklist_140878D20 status=cleaned name=RegisterPlayerTasklist subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterPlayerTasklist_140878D20()
{
    if (g_Registered_16A2DFD10)
        return;
    g_Registered_16A2DFD10 = true;
    Descriptor& desc = g_Class_142327830;
    desc.description = "Player Tasklist";
    desc.name = "C_PlayerTasklist";
    desc.native = "C_PlayerTasklist";
    desc.parent = &g_Class_141F30CF0;
    desc.next = nullptr;

    {
        int index = Append();
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(desc.entries), &storage);
        Entry& binding = reinterpret_cast<Entry*>(storage)[index];
        binding.help = "";
        binding.name = "GetTasklistCustomInt";
        binding.native = "GetTasklistCustomInt";
        binding.signature = nullptr;
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "";
        binding.paramCount = 0;
        binding.type = 5;
        binding.callback = reinterpret_cast<void*>(Method_14070D010);
    }

    {
        int index = Append();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistStatus";
        binding.native = "GetTasklistStatus";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDE30);
    }

    {
        int index = Append();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistType";
        binding.native = "GetTasklistType";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDD70);
    }

    {
        int index = Append<true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistCountGoal";
        binding.native = "GetTasklistCountGoal";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDCB0);
    }

    {
        int index = Append<true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistCountNow";
        binding.native = "GetTasklistCountNow";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDBF0);
    }

    {
        int index = Append<true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistFlags";
        binding.native = "GetTasklistFlags";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDB30);
    }

    {
        int index = Append<false, true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "float";
        binding.params = "int index";
        binding.name = "GetTasklistGameTime";
        binding.native = "GetTasklistGameTime";
        binding.paramCount = 0;
        binding.type = 1;
        binding.growSize = 1;
        Entry& entry = *reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&binding))));
        Reserve_140317430(&binding.storage, 1);
        AddTypedParameter(entry, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FDA70);
    }

    {
        int index = Append<false, true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        binding.signature = nullptr;
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "int";
        binding.params = "int index";
        binding.name = "GetTasklistInt";
        binding.native = "GetTasklistInt";
        binding.paramCount = 0;
        binding.type = 5;
        binding.growSize = 1;
        Entry& entry = *reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&binding))));
        Reserve_140317430(&binding.storage, 1);
        AddTypedParameter(entry, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FD9B0);
    }

    {
        int index = Append<false, true>();
        Entry& binding = desc.entries[index];
        binding.help = "";
        new (&binding.signature) void*(nullptr);
        binding.code = 0;
        binding.optional = false;
        binding.returnType = "float";
        binding.params = "int index";
        binding.name = "GetTasklistFloat";
        binding.native = "GetTasklistFloat";
        binding.paramCount = 0;
        binding.type = 1;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FD8F0);
    }

    {
        int index = Append<false, true>();
        Entry& binding = desc.entries[index];
        binding.returnType = "entity";
        binding.help = "";
        binding.signature = nullptr;
        binding.code = 0;
        binding.optional = false;
        binding.params = "int index";
        binding.name = "GetTasklistEntity";
        binding.native = "GetTasklistEntity";
        binding.paramCount = 0;
        binding.type = 0xd;
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FD870);
    }

    {
        int index = Append_140697E40(&desc.entries);
        Entry& binding = desc.entries[index];
        binding.returnType = "string";
        binding.help = "";
        binding.signature = nullptr;
        binding.code = 0;
        binding.optional = false;
        binding.params = "int index";
        binding.name = "GetTasklistString";
        binding.native = "GetTasklistString";
        binding.paramCount = 0;
        binding.type = 0x22;
        binding.growSize = 1;
        u64 storage;
        _addcarry_u64(0, 0, reinterpret_cast<u64>(&binding), &storage);
        Entry& entry = *reinterpret_cast<Entry*>(storage);
        Reserve_140317430(&binding.storage, 1);
        AddParameter(entry, 5);
        binding.callback = reinterpret_cast<void*>(Method_1408FD7D0);
    }
}
