// Squirrel class registration for CVortexSphere script methods.
#include "game/shared/script_class_registration.h"

namespace
{
using namespace ScriptClasses;
using Method = void (*)();

extern "C" Descriptor g_Class_1427D12C0;
extern "C" Descriptor g_Class_1423A29D0;
extern "C" Descriptor g_Class_1423A31D8;
extern "C" bool g_Registered_16A357B30;

extern "C" int Append_140697E40(Entry**);
extern "C" void Reserve_140317430(void**, s64);
extern "C" void Grow_1401E9C50(void**, s64);
extern "C" void Method_140FE1AB0();
extern "C" void Method_140FE1A00();
extern "C" void Method_140FE1980();
extern "C" void Method_140FE1880();
extern "C" void Method_140FE17A0();
extern "C" void Method_140FE1740();
extern "C" void Method_140FE16B0();
extern "C" void Method_140FE1660();
extern "C" void Method_140FE1610();
extern "C" void Method_140FE1580();
extern "C" void Method_140FE14F0();
extern "C" void Method_140FE14A0();
extern "C" void Method_140FE1450();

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
    Descriptor& desc = g_Class_1427D12C0;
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
    Descriptor& desc = g_Class_1427D12C0;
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

static DECOMP_FORCEINLINE void AddParameter(Entry& binding, int type)
{
    int index = binding.count;
    s64 growth = s64(index + 1) - binding.capacity;
    if (growth > 0)
        Grow_1401E9C50(&binding.storage, growth);
    ++binding.count;
    static_cast<int*>(binding.storage)[index] = type;
}

template<bool Inline, bool AlignFromRemainder = true, int first = 0, int type = 0, bool isVoid = false>
static DECOMP_FORCEINLINE void AddMethod(const char* methodName, const char* nativeName, const char* help,
                                         Method callback)
{
    Descriptor& desc = g_Class_1427D12C0;
    int index = Inline ? (AlignFromRemainder ? Append() : AppendAlternate()) : Append_140697E40(&desc.entries);
    Entry& binding = desc.entries[index];
    if (isVoid)
        binding.returnType = "void";
    binding.help = help;
    binding.name = methodName;
    binding.native = nativeName;
    binding.signature = nullptr;
    binding.code = 0;
    binding.optional = false;
    if (!isVoid)
        binding.returnType = type == 5 ? "int" : nullptr;
    binding.params = help[0] ? nullptr : "";
    binding.paramCount = 0;
    binding.type = type;
    if (first)
    {
        binding.growSize = 1;
        Reserve_140317430(&binding.storage, 1);
        AddParameter(binding, first);
    }
    binding.callback = reinterpret_cast<void*>(callback);
}
} // namespace

// @decomp va=0x140fc1d40 symbol=Register_CVortexSphere_140FC1D40 status=cleaned name=Register_CVortexSphere_140FC1D40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Register_CVortexSphere_140FC1D40()
{
    bool& initialized = g_Registered_16A357B30;
    Descriptor& desc = g_Class_1427D12C0;
    Descriptor& parent = g_Class_1423A29D0;
    Descriptor* next = &g_Class_1423A31D8;
    const char* className = "CVortexSphere";
    const char* description = "Vortex Sphere";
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

    AddMethod<true, true, 0, 5>("GetBulletAbsorbedCount", "Script_GetBulletAbsorbedCount", "", Method_140FE1AB0);
    AddMethod<true, true, 0, 5>("GetProjectileAbsorbedCount", "Script_GetProjectileAbsorbedCount", "", Method_140FE1A00);
    AddMethod<true, true, 13, 0>("SetOwnerWeapon", "SetOwnerWeapon_Script", "Set the weapon entity that owns this vortex sphere.", Method_140FE1980);
    AddMethod<true, true, 13, 0>("SetVortexEffect", "SetVortexEffect_Script", "sets the particle effect of the vortex sphere.", Method_140FE1880);
    AddMethod<true, false, 3, 0>("SetLocalVortexAngles", "SetLocalVortexAngles_Script", "sets local angles on the effect of the vortex", Method_140FE17A0);
    AddMethod<true, false, 34, 0>("SetGunVortexAttachment", "SetGunVortexAttachment_Script", "sets the attachment for the gun", Method_140FE1740);
    AddMethod<true, false, 0, 13>("GetOwnerWeapon", "GetOwnerWeapon_Script", "Get the weapon entity that owns this vortex sphere.", Method_140FE16B0);
    AddMethod<true, false, 0, 0>("AddBulletToSphere", "AddBulletToSphere_Script", "Add a single bullet to the sphere", Method_140FE1660);
    AddMethod<true, true, 0, 0>("AddProjectileToSphere", "AddProjectileToSphere", "Add a single projectile to the sphere.", Method_140FE1610);
    AddMethod<true, true, 0, 0, true>("ClearAllBulletsFromSphere", "Script_ClearAllBulletsFromSphere", "", Method_140FE1580);
    AddMethod<true, true, 0, 0>("DisableVortexBlockLOS", "Script_DisableVortexBlockLOS", "Allows npc's to target behind vortex sphere", Method_140FE14F0);
    AddMethod<false, true, 0, 0>("RemoveBulletFromSphere", "RemoveBulletFromSphere", "Remove a single bullet from the sphere.", Method_140FE14A0);
    AddMethod<false, true, 0, 0>("RemoveProjectileFromSphere", "RemoveProjectileFromSphere", "Remove a single projectile from the sphere.", Method_140FE1450);
}
