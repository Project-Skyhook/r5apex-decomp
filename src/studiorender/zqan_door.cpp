// Squirrel class registration for C_PropDoor script methods.
#include "game/shared/script_class_registration.h"

namespace
{
using namespace ScriptClasses;
using Method = void (*)();

extern "C" Descriptor g_Class_1423035B0;
extern "C" Descriptor g_Class_141F1F350;
extern "C" bool g_Registered_16A2D8630;


extern "C" void Method_140849D50();
extern "C" void Method_140849CF0();
extern "C" void Method_140849C90();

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

static DECOMP_FORCEINLINE int Append()
{
    Descriptor& desc = g_Class_1423035B0;
    int index = desc.count;
    s64 required = index + 1;
    s64 capacity = desc.capacity;
    if (required - capacity > 0 && desc.growSize >= 0)
    {
        s64 grow = desc.growSize;
        if (grow)
        {
            unsigned __int64 result;
            capacity = grow - (required - 1) % grow;
            _addcarry_u64(0, capacity, required - 1, &result);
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
    InitializeEntry(desc.entries[index]);
    return index;
}

static DECOMP_FORCEINLINE int AppendAlternate()
{
    Descriptor& desc = g_Class_1423035B0;
    int index = desc.count;
    s64 required = index + 1;
    s64 capacity = desc.capacity;
    if (required - capacity > 0 && desc.growSize >= 0)
    {
        s64 grow = desc.growSize;
        if (grow)
        {
            unsigned __int64 result;
            capacity = required - 1;
            capacity -= capacity % grow;
            _addcarry_u64(0, capacity, grow, &result);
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
    InitializeEntry(desc.entries[index]);
    return index;
}

template<bool AlignFromRemainder, int type, bool earlyReturn>
static DECOMP_FORCEINLINE void AddMethod(const char* methodName, const char* nativeName, const char* help,
                                         Method callback)
{
    Descriptor& desc = g_Class_1423035B0;
    int index = AlignFromRemainder ? Append() : AppendAlternate();
    Entry& binding = desc.entries[index];
    const char* returnType = type == 6 ? "bool" : "entity";
    if (earlyReturn)
        binding.returnType = returnType;
    binding.help = help;
    if (type == 13)
        binding.returnType = returnType;
    binding.name = methodName;
    binding.native = nativeName;
    binding.signature = nullptr;
    binding.code = 0;
    binding.optional = false;
    if (!earlyReturn && type != 13)
        binding.returnType = returnType;
    binding.params = "";
    binding.paramCount = 0;
    binding.type = type;
    binding.callback = reinterpret_cast<void*>(callback);
}
} // namespace

// @decomp va=0x1407f88f0 symbol=Register_C_PropDoor_1407F88F0 status=cleaned name=Register_C_PropDoor_1407F88F0 subsys=animation
extern "C" DECOMP_NOINLINE void Register_C_PropDoor_1407F88F0()
{
    bool& initialized = g_Registered_16A2D8630;
    Descriptor& desc = g_Class_1423035B0;
    Descriptor& parent = g_Class_141F1F350;
    Descriptor* next = nullptr;
    const char* className = "C_PropDoor";
    const char* description = "Code Door Entity";
    if (initialized)
        return;
    initialized = true;
    desc.description = description;
    desc.name = className;
    desc.native = className;
    desc.parent = &parent;
    desc.next = next;

    AddMethod<false, 6, false>("GetDoorIsLocked", "Script_GetDoorIsLocked", "", Method_140849D50);
    AddMethod<false, 6, true>("IsDoorOpen", "Script_IsDoorOpen", "", Method_140849CF0);
    AddMethod<true, 13, false>("GetOppositeDoor", "Script_GetOppositeDoor", "Get the attached door on a double door", Method_140849C90);
}

