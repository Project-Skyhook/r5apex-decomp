// Server get linked entities.
// @decomp-ltcg
#include "vscript/script_instance.h"

namespace LinkedEntities
{
using namespace ScriptBinding;
extern byte names_1657893A8[];
extern const char* Intern_14047BD30(void*, const char*);
struct Entry { const char* key; byte* first; };
struct Bucket
{
    Entry* data;
    s64 capacity, grow;
    int count;
};
struct Table
{
    Bucket* buckets;
    s64 capacity, grow;
    u32 count;
    byte reserved[6];
    bool powerOfTwo;
    u32 mask;
};
extern Table entities_165C55790;
extern u32 mix_141314AA0[256];

static DECOMP_NOINLINE bool Lookup_140D87200(Table*, const Entry& search, int* bucket, int* offset)
{
    Table* map = &entities_165C55790;
    uintptr_t key = reinterpret_cast<uintptr_t>(search.key ? search.key : "");
    u32 low = u32(key), high = u32(key >> 32);
    u32 hash = mix_141314AA0[byte(low >> 8)];
    hash = mix_141314AA0[hash ^ byte(low >> 24)];
    hash = mix_141314AA0[hash ^ byte(low >> 16)];
    hash = mix_141314AA0[hash ^ byte(low >> 8)];
    hash = mix_141314AA0[hash ^ byte(low)];
    hash = mix_141314AA0[hash ^ byte(high >> 24)];
    hash = mix_141314AA0[hash ^ byte(high >> 16)];
    hash = mix_141314AA0[hash ^ byte(high >> 8)];
    hash = (hash << 8) | mix_141314AA0[hash ^ byte(high)];
    *bucket = map->powerOfTwo ? hash & map->mask : hash % map->count;
    const Bucket& items = map->buckets[*bucket];
    int i = 0;
    while (i < items.count && items.data[i].key != search.key)
        ++i;
    if (i == items.count)
        return false;
    *offset = i;
    return true;
}

static FORCEINLINE byte* Lookup(const char* key)
{
    key = key && *key ? key : nullptr;
    Entry search = { key };
    int bucket, offset = 0;
    if (!Lookup_140D87200(&entities_165C55790, search, &bucket, &offset))
        return nullptr;
    u32 index = (u32(bucket) << 16) | offset;
    if (index == ~0u)
        return nullptr;
    return entities_165C55790.buckets[index >> 16].data[u16(index)].first;
}

extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE const char* Name(VM* vm, int index)
{
    const char* result = nullptr;
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
    }
    else
        result = arg.stringObject + 0x40;
    return result;
}
}
using namespace LinkedEntities;


// @decomp va=0x140e46f20 symbol=GetLinkedEntities_140E46F20 status=cleaned name=GetLinkedEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetLinkedEntities_140E46F20(VM* vm)
{
    const char* name = Name(vm, 1);
    NewArray_141062040(vm, 0);
    const char* key = Intern_14047BD30(names_1657893A8, name);
    byte* entity = Lookup(key);
    while (entity)
    {
        if (!(u8(*reinterpret_cast<u32*>(entity + 0xd8) >> 6) & 1))
        {
            Value* instance = GetInstance_140B5EB70(entity);
            if (!instance)
                continue;
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
        entity = *reinterpret_cast<byte**>(entity + 0x588);
    }
    return 1;
}
