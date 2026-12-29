#include "game/shared/script_class_registration.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Script_RegisterClientFirstPersonProxyClassFuncs.
// ---------------------------------------------------------------------------

namespace
{
using namespace ScriptClasses;
using Method = void (*)();

extern "C" Descriptor g_ProxyDescriptor;
extern "C" Descriptor g_BaseEntityDescriptor;
extern "C" bool g_ProxyRegistered;
extern "C" void HideProxy_140A1D970();
extern "C" void ShowProxy_140A1D920();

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

static DECOMP_FORCEINLINE s64 Append()
{
    Descriptor& desc = g_ProxyDescriptor;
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

template<bool First>
static DECOMP_FORCEINLINE void RegisterMethod(const char* name, const char* native, Method method)
{
    s64 index = Append();
    Entry& entry = g_ProxyDescriptor.entries[index];
    entry.name = name;
    entry.native = native;
    if (First)
        entry.callback = reinterpret_cast<void*>(method);
    entry.help = "";
    entry.signature = nullptr;
    entry.code = 0;
    entry.type = 0;
    entry.optional = false;
    entry.returnType = nullptr;
    entry.params = nullptr;
    entry.paramCount = 0;
    if (!First)
        entry.callback = reinterpret_cast<void*>(method);
}
}

// @decomp va=0x1409c8430 symbol=Script_RegisterClientFirstPersonProxyClassFuncs status=cleaned name=Script_RegisterClientFirstPersonProxyClassFuncs subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_RegisterClientFirstPersonProxyClassFuncs()
{
    if (g_ProxyRegistered)
        return;
    g_ProxyRegistered = true;
    g_ProxyDescriptor.name = "C_FirstPersonProxy";
    g_ProxyDescriptor.native = "C_FirstPersonProxy";
    g_ProxyDescriptor.parent = &g_BaseEntityDescriptor;
    g_ProxyDescriptor.description = "";
    g_ProxyDescriptor.next = nullptr;
    RegisterMethod<true>("HideFirstPersonProxy", "Hide", HideProxy_140A1D970);
    RegisterMethod<false>("ShowFirstPersonProxy", "Show", ShowProxy_140A1D920);
}
