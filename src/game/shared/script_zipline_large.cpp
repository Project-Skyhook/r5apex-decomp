// Squirrel class registration for CZipline script methods.
#include "game/shared/script_class_registration.h"

namespace
{
using namespace ScriptClasses;
using Method = void (*)();

extern "C" Descriptor g_Class_1427D10C0;
extern "C" Descriptor g_Class_1423A29D0;
extern "C" Descriptor g_Class_1423A31D8;
extern "C" bool g_Registered_16A356098;

extern "C" void Method_140FE0810();
extern "C" void Method_140FE07B0();
extern "C" void Method_140FE0720();
extern "C" void Method_140FE06B0();
extern "C" void Method_140FE0630();
extern "C" void Method_140FE05B0();
extern "C" void Method_140FE0550();
extern "C" void Method_140FE04F0();
extern "C" void Method_140FE0480();

template<bool AlignFromRemainder>
static DECOMP_FORCEINLINE int Append(Descriptor& desc)
{
    int index = desc.count;
    s64 required = index + 1;
    s64 capacity = desc.capacity;
    if (_mm_cvtsi128_si64(_mm_cvtsi64_si128(required - capacity)) > 0 && desc.growSize >= 0)
    {
        s64 grow = desc.growSize;
        if (grow && AlignFromRemainder)
        {
            unsigned __int64 result;
            capacity = grow - (required - 1) % grow;
            _addcarry_u64(0, capacity, required - 1, &result);
            capacity = result;
        }
        else if (grow)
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
    Entry& initial = *reinterpret_cast<Entry*>(reinterpret_cast<char*>(desc.entries) + s64(index) * sizeof(Entry));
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

    return index;
}

template<bool AlignFromRemainder>
static DECOMP_FORCEINLINE void AddMethod(const char* methodName, const char* nativeName, const char* help,
                                         Method callback, int type)
{
    Descriptor& desc = g_Class_1427D10C0;
    int index = Append<AlignFromRemainder>(desc);
    Entry& binding = desc.entries[index];
    binding.help = help;
    binding.name = methodName;
    binding.native = nativeName;
    binding.signature = nullptr;
    binding.code = 0;
    binding.optional = false;
    binding.returnType = nullptr;
    binding.params = nullptr;
    binding.paramCount = 0;
    binding.type = type;
    binding.callback = reinterpret_cast<void*>(callback);
}
} // namespace

// @decomp va=0x140fceb00 symbol=Register_CZipline_140FCEB00 status=cleaned name=Register_CZipline_140FCEB00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Register_CZipline_140FCEB00()
{
    bool& initialized = g_Registered_16A356098;
    Descriptor& desc = g_Class_1427D10C0;
    Descriptor& parent = g_Class_1423A29D0;
    Descriptor* next = &g_Class_1423A31D8;
    const char* className = "CZipline";
    const char* description = "";
    if (initialized)
        return;
    initialized = true;
    desc.description = description;
    desc.name = className;
    desc.native = className;
    desc.parent = &parent;
    desc.next = next;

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

    AddMethod<true>("Zipline_DetachEnd", "Zipline_DetachEnd", "Detach the end of the zipline (so it becomes a vine)", Method_140FE0810, 0);
    AddMethod<true>("Zipline_IsEnabled", "Zipline_IsEnabled", "Whether the zipline is usable", Method_140FE07B0, 6);
    AddMethod<false>("Zipline_IsEndDetached", "Zipline_IsEndDetachedScript", "Whether the end of the zipline is detached (or will be if used)", Method_140FE0720, 6);
    AddMethod<false>("Zipline_IsVertical", "Zipline_IsVertical", "", Method_140FE06B0, 6);
    AddMethod<false>("Zipline_Enable", "Zipline_Enable", "Make zipline unusable", Method_140FE0630, 0);
    AddMethod<false>("Zipline_Disable", "Zipline_Disable", "Make zipline usable", Method_140FE05B0, 0);
    AddMethod<false>("Zipline_EnableResting", "Zipline_EnableResting", "Allow using the initial rest positions (_zipline_rest_point_*)", Method_140FE0550, 0);
    AddMethod<true>("Zipline_DisableResting", "Zipline_DisableResting", "Disallow using the initial rest positions (_zipline_rest_point_*)", Method_140FE04F0, 0);
    AddMethod<true>("Zipline_WakeUp", "Zipline_WakeUp", "", Method_140FE0480, 0);
}
