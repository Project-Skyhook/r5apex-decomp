#include "tier1/save_pointer_table.h"
#include "vscript/save_closure.h"

using namespace SavePointers;
using namespace ScriptSave;

namespace
{
struct TableRecord { byte data[0x68]; };
struct Member
{
    Object value, attributes;
};
struct MemberList
{
    Member* data;
    int count;
    int capacity;
};
struct Class
{
    byte base[0x40];
    TableRecord* members;
    Class* parent;
    void* reserved;
    MemberList fields;
    void* pad;
    MemberList methods;
    byte metamethods[24];
    Object attributes;
    u64 tag;
    Object name;
    u64 native;
    void* tail;
};

static_assert(sizeof(Class) == 0xd0, "Class image size");
static_assert(sizeof(Member) == 0x20, "Member stride");

struct Native
{
    u64 id, address;
};
extern "C" Native g_NativeByPointer_169669A60[];
extern "C" void WriteBase_14108E0B0(void*, char*, char**, int);
extern "C" void WriteTable_14108E650(TableRecord*, char*, char**, int);
extern "C" void WriteArray_14108DD80(void*, char*, char**, int);

template<bool Tagged>
static FORCEINLINE u64 ResolveNativeId(u64 address)
{
    if (!address)
        return 0;
    u64 key = address >> 4;
    u32 step = 0;
    int slot = key & 8191;
    while (g_NativeByPointer_169669A60[slot].address != address)
    {
        ++step;
        slot = Tagged ? (step + u32(key)) & 8191 : (key + IndexOps::ThroughCarry(step)) & 8191;
    }
    return g_NativeByPointer_169669A60[slot].id;
}

static FORCEINLINE void WriteMembers(MemberList& list, char* image, char** output, const int& flags)
{
    char* dest = *output;
    if (list.data)
    {
        int offset = int(*output - g_SaveBase_1660AB2F0) + 1;
        memcpy(image, &offset, sizeof(offset));
        PointerMap<Table*>::SetKey<u32>(reinterpret_cast<u64>(list.data), offset);
        int size = list.count * int(sizeof(Member));
        memcpy(*output, list.data, size);
        *output += size;
    }
    for (int i = 0; i < list.count; ++i)
    {
        char* record = dest + i * sizeof(Member);
        auto member = list.data + i;
        WriteObject_1410925B0(&member->value, record, output, flags);
        WriteObject_1410925B0(&member->attributes, record + offsetof(Member, attributes), output, flags);
    }
}

template<bool Parent, class T, void (*Write)(T*, char*, char**, int)>
static FORCEINLINE void WriteRef(T*& data, char* image, char** output, int flags)
{
    if (!data)
        return;
    unsigned handle = PointerMap<Table* const&>::FindKey(reinterpret_cast<u64>(Parent ? data : PointerOps::ThroughCarry(data)));
    char* offset = image;
    if (handle != ~0u)
    {
        int value = Lookup(handle);
        memcpy(offset, &value, sizeof(value));
        return;
    }

    *output += 8;
    char* dest = *output;
    int value = int(*output - g_SaveBase_1660AB2F0) + 1;
    memcpy(offset, &value, sizeof(value));
    PointerMap<Table* const&>::SetKey<s64>(reinterpret_cast<u64>(data), int(*output - g_SaveBase_1660AB2F0) + 1);
    memcpy(*output, data, sizeof(T));
    *output += sizeof(T);
    Write(data, dest, output, flags);
}
}

// @decomp va=0x14108eae0 symbol=WriteClass_14108EAE0 status=cleaned name=WriteClass subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteClass_14108EAE0(Class* src, char* image, char** output, int flags)
{
    WriteBase_14108E0B0(src, image, output, flags);
    WriteRef<false, TableRecord, WriteTable_14108E650>(src->members, image + offsetof(Class, members), output, flags);
    WriteRef<true, Class, WriteClass_14108EAE0>(src->parent, image + offsetof(Class, parent), output, flags);
    WriteMembers(src->fields, image + offsetof(Class, fields), output, flags);
    WriteMembers(src->methods, image + offsetof(Class, methods), output, flags);
    WriteArray_14108DD80(src->metamethods, image + offsetof(Class, metamethods), output, flags);
    WriteObject_1410925B0(&src->attributes, image + offsetof(Class, attributes), output, flags);
    if ((src->tag & 0xffffffff00000000ull) != 0xfff7fff700000000ull)
    {
        u64 tag = ResolveNativeId<true>(src->tag);
        memcpy(image + offsetof(Class, tag), &tag, sizeof(tag));
    }
    WriteObject_1410925B0(&src->name, image + offsetof(Class, name), output, flags);
    u64 native = ResolveNativeId<false>(src->native);
    memcpy(image + offsetof(Class, native), &native, sizeof(native));
}
