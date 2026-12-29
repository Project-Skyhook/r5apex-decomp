// Source Engine vscript: WriteProto implementation.
#include "tier0/platform.h"

namespace
{
struct Object
{
    u64 type, value;
};

union Type
{
    Object* pointer;
    int index;
};

struct Local
{
    Object name;
    Type type;
    int start, end, slot, flags;
};
struct Outer
{
    u64 kind;
    Object source, name;
    Type type;
};

template<class T>
struct List
{
    int count;
    T* data;
};

struct Proto
{
    byte pad[0x48];
    Object source, name;
    Type result;
    Object signature;
    byte reserved[12];
    int localCount;
    Local* locals;
    byte pad2[16];
    List<Object> literals, functions, parameters;
    List<Type> types;
    List<Outer> outers;
    List<Object> defaults;
    List<u64> native;
};

struct State
{
    byte pad[0x4208];
    Object* types;
};

struct Binding
{
    u64 id;
    u64 address;
};

extern "C" State* g_State_1660AB2E8;
extern "C" Binding g_NativeByPointer_169669A60[];
extern "C" void WriteBase_14108E0B0(Proto*, Proto*, byte**, int);
extern "C" void WriteObject_1410925B0(Object*, Object*, byte**, int);
extern "C" void Layout_141083860(Proto*);

template<class T>
static FORCEINLINE T* Image(Proto* src, Proto* dst, T* field)
{
    ptrdiff_t offset = reinterpret_cast<byte*>(field) - reinterpret_cast<byte*>(src);
    return reinterpret_cast<T*>(reinterpret_cast<byte*>(dst) + offset);
}

static FORCEINLINE void WriteType(Type& src, Type& dst)
{
    dst.index = int(src.pointer - g_State_1660AB2E8->types);
}

static FORCEINLINE void WriteList(Proto* src, Proto* dst, List<Object>& list, byte** output, int flags)
{
    for (int i = 0; i < list.count; ++i)
    {
        auto value = &list.data[i];
        WriteObject_1410925B0(value, Image(src, dst, value), output, flags);
    }
}
}

// @decomp va=0x14108e740 symbol=WriteProto_14108E740 status=cleaned name=WriteProto subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteProto_14108E740(Proto* src, Proto* dst, byte** output, int flags)
{
    WriteBase_14108E0B0(src, dst, output, flags);
    WriteObject_1410925B0(&src->source, &dst->source, output, flags);
    WriteObject_1410925B0(&src->name, &dst->name, output, flags);
    WriteType(src->result, dst->result);
    WriteObject_1410925B0(&src->signature, &dst->signature, output, flags);
    Layout_141083860(dst);
    for (int i = 0; i < src->localCount; ++i)
    {
        auto local = &src->locals[i];
        auto image = Image(src, dst, local);
        WriteObject_1410925B0(&local->name, &image->name, output, flags);
        WriteType(local->type, image->type);
    }
    WriteList(src, dst, src->literals, output, flags);
    WriteList(src, dst, src->functions, output, flags);
    WriteList(src, dst, src->parameters, output, flags);
    for (int i = 0; i < src->outers.count; ++i)
    {
        auto outer = &src->outers.data[i];
        auto image = Image(src, dst, outer);
        WriteObject_1410925B0(&outer->source, &image->source, output, flags);
        WriteObject_1410925B0(&outer->name, &image->name, output, flags);
        WriteType(outer->type, image->type);
    }
    WriteList(src, dst, src->defaults, output, flags);
    for (int i = 0; i < src->types.count; ++i)
        WriteType(src->types.data[i], dst->types.data[i]);
    for (int i = 0; i < src->native.count; ++i)
    {
        auto entry = &src->native.data[i];
        auto image = Image(src, dst, entry);
        u64 address = *entry;
        if ((address & 0xffffffff00000000ull) != 0xfff7fff700000000ull)
        {
            u64 id;
            if (!address)
                id = 0;
            else
            {
                u64 key = address >> 4;
                unsigned step = 0;
                int slot = key & 8191;
                while (g_NativeByPointer_169669A60[slot].address != address)
                    slot = (++step + key) & 8191;
                id = g_NativeByPointer_169669A60[slot].id;
            }
            *image = id;
        }
    }
}
