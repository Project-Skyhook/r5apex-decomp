#include "tier1/save_pointer_table.h"
#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"

using namespace SavePointers;
static FORCEINLINE u64 CarryU64(u64 v) { unsigned __int64 r; _addcarry_u64(0, v, 0, &r); return r; }

namespace
{
struct Object
{
    u32 type, flags;
    void* value;
};

extern "C" void WriteObject_1410925B0(Object*, char*, char**, int);

struct Shared
{
    byte data[0x4450];

    template<typename T>
    FORCEINLINE T& Field(size_t offset)
    {
        return *reinterpret_cast<T*>(data + offset);
    }
};
struct ObjectNode
{
    Object value;
    u64 key;
    ObjectNode* next;
};

struct Array { byte data[24]; };
struct Record { byte data[112]; };
struct Binding { byte data[40]; };
struct VM { byte data[352]; };
struct TypeRef { Object* type; u64 value; };

extern "C" Shared* g_State_1660AB2E8;
extern "C" void WriteItem_1410904E0(Object*, char*, char**, int);
extern "C" void WriteArray_14108DD80(Array*, char*, char**, int);
extern "C" void WriteRecord_1410900A0(Record*, char*, char**, int);
extern "C" void WriteBinding_141090150(Binding*, char*, char**, int);
extern "C" void WriteVM_141091EF0(VM*, char*, char**, int);
extern "C" u64 ResolveHandle_1410988C0(u64);

template<class T, class Handle = s64>
static FORCEINLINE char* CopyList(T*& ptr, char* slot, char** output, const int& count)
{
    char* image = *output;
    if (ptr)
    {
        int offset = int(*output - g_SaveBase_1660AB2F0) + 1;
        *reinterpret_cast<int*>(slot) = offset;
        PointerMap<Table* const&>::SetKey<Handle>(reinterpret_cast<u64>(ptr), offset);
        int size = count * int(sizeof(T));
        memcpy(*output, ptr, size);
        *output += size;
    }
    return image;
}

template<class T, void (*Write)(T*, char*, char**, int), bool CarryOut = false>
static FORCEINLINE void Save(T*& ptr, char* slot, char** output, int flags)
{
    if (ptr)
    {
        unsigned handle = PointerMap<Table*, true>::FindKey(reinterpret_cast<u64>(ptr));
        char* offset = slot;
        if (handle != ~0u)
            *reinterpret_cast<int*>(offset) = Lookup(handle);
        else
        {
            *output += 8;
            char* image = *output;
            *reinterpret_cast<int*>(offset) = int(*output - g_SaveBase_1660AB2F0) + 1;
            PointerMap<Table*>::SetKey<u32>(reinterpret_cast<u64>(ptr), int(*output - g_SaveBase_1660AB2F0) + 1);
            memcpy(CarryOut ? PointerOps::ThroughCarry(*output) : *output, ptr, sizeof(T));
            *output += sizeof(T);
            Write(ptr, image, output, flags);
        }
    }
}

static FORCEINLINE int TypeIndex(Object* value)
{
    return int(value - g_State_1660AB2E8->Field<Object*>(0x4208));
}
}

// @decomp va=0x141090810 symbol=WriteSharedState_141090810 status=cleaned name=sub_141090810 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void WriteSharedState_141090810(Shared* src, char* dst, char** output, int flags)
{
    unsigned flagsValueBits;
    _addcarry_u32(0, static_cast<unsigned>(flags), 0, &flagsValueBits);
    flags = static_cast<int>(flagsValueBits);

    CopyList<byte, u32>(src->Field<byte*>(0x4218), dst + 0x4218, output, 0x10000);
    char* types = CopyList<Object, int>(src->Field<Object*>(0x4208), dst + 0x4208, output, 0x4001);
    for (int i = 0; i < IndexOps::ThroughSimd(0x4001); ++i)
        WriteItem_1410904E0(PointerOps::ThroughSimd(src->Field<Object*>(0x4208)) + i, types + i * sizeof(Object), output, flags);
    *reinterpret_cast<int*>(dst + 0x4008) = TypeIndex(src->Field<Object*>(0x4008));
    *reinterpret_cast<int*>(dst + 0x4010) = TypeIndex(src->Field<Object*>(0x4010));
    if (src->Field<Object*>(0x4018))
        *reinterpret_cast<int*>(dst + 0x4018) = TypeIndex(src->Field<Object*>(0x4018));

    Save<Array, WriteArray_14108DD80>(src->Field<Array*>(0x4020), dst + 0x4020, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4028), dst + 0x4028, output, flags);
    Save<Array, WriteArray_14108DD80>(src->Field<Array*>(0x4038), dst + 0x4038, output, flags);
    Save<Array, WriteArray_14108DD80>(src->Field<Array*>(0x4040), dst + 0x4040, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4298), dst + 0x4298, output, flags);

    int* total = reinterpret_cast<int*>(*output);
    *output += sizeof(int);
    int count = 0;
    for (unsigned i = 0; i < src->Field<unsigned>(0x4050); ++i)
    {
        for (auto node = src->Field<ObjectNode**>(0x4068)[i]; node; node = node->next)
        {
            char* image = *output;
            memcpy(image, &node->value, sizeof(Object));
            *output += sizeof(Object);
            WriteObject_1410925B0(&node->value, image, output, flags);
            ++count;
        }
    }
    *total = count;
    WriteObject_1410925B0(&src->Field<Object>(0x4078), dst + 0x4078, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4088), dst + 0x4088, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x40a0), dst + 0x40a0, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x40b0), dst + 0x40b0, output, flags);

    char* refs = CopyList<TypeRef, int>(src->Field<TypeRef*>(0x40c8), dst + 0x40c8, output, src->Field<int>(0x40d0));
    for (int i = 0; i < src->Field<int>(0x40d0); ++i) {
        s64 off = static_cast<s64>(i) * 16;
        *reinterpret_cast<int*>(refs + _mm_cvtsi128_si64(_mm_cvtsi64_si128(off))) = TypeIndex(reinterpret_cast<TypeRef*>(reinterpret_cast<char*>(src->Field<TypeRef*>(0x40c8)) + off)->type);
    }
    WriteObject_1410925B0(&src->Field<Object>(0x40d8), dst + 0x40d8, output, flags);
    WriteRecord_1410900A0(&src->Field<Record>(0x40e8), dst + 0x40e8, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4158), dst + 0x4158, output, flags);
    char* records = CopyList<Record, s64>(src->Field<Record*>(0x4170), dst + 0x4170, output, src->Field<int>(0x4178));
    for (int i = 0; i < src->Field<int>(0x4178); ++i)
        WriteRecord_1410900A0(src->Field<Record*>(0x4170) + i, PointerOps::ThroughCarry(records) + i * sizeof(Record), output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x41c0), dst + 0x41c0, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x41d0), dst + 0x41d0, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x41e0), dst + 0x41e0, output, flags);

    char* bindings = CopyList<Binding, u64>(src->Field<Binding*>(0x41f8), dst + 0x41f8, output, src->Field<int>(0x4200));
    for (int i = 0; i < src->Field<int>(0x4200); ++i)
        WriteBinding_141090150(src->Field<Binding*>(0x41f8) + i, bindings + i * sizeof(Binding), output, flags);

    *reinterpret_cast<u64*>(dst + 0x4238) = 0;
    _WriteBarrier();
    *reinterpret_cast<u64*>(dst + 0x4240) = 0x01000001;
    *reinterpret_cast<u64*>(dst + 0x4248) = 0;
    Save<VM, WriteVM_141091EF0, true>(src->Field<VM*>(0x4250), dst + 0x4250, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4278), dst + 0x4278, output, flags);
    *reinterpret_cast<u64*>(dst + 0x4288) = 0;
    *reinterpret_cast<u64*>(dst + 0x4290) = 0;
    WriteObject_1410925B0(&src->Field<Object>(0x42a8), dst + 0x42a8, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x42b8), dst + 0x42b8, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x42c8), dst + 0x42c8, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x42d8), dst + 0x42d8, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x42e8), dst + 0x42e8, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x42f8), dst + 0x42f8, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4308), dst + 0x4308, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4318), dst + 0x4318, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4328), dst + 0x4328, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4338), dst + 0x4338, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4348), dst + 0x4348, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4358), dst + 0x4358, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4368), dst + 0x4368, output, flags);

    *reinterpret_cast<u64*>(dst + 0x4380) = ResolveHandle_1410988C0(src->Field<u64>(0x4380));
    *reinterpret_cast<u64*>(dst + 0x4388) = ResolveHandle_1410988C0(src->Field<u64>(0x4388));
    *reinterpret_cast<u64*>(dst + 0x4390) = ResolveHandle_1410988C0(src->Field<u64>(0x4390));
    WriteObject_1410925B0(&src->Field<Object>(0x43d8), dst + 0x43d8, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x43e8), dst + 0x43e8, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x43f8), dst + 0x43f8, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4408), dst + 0x4408, output, flags);
    WriteObject_1410925B0(&src->Field<Object>(0x4418), dst + 0x4418, output, flags);

    *reinterpret_cast<u64*>(dst + 0x4428) = 0;
    *reinterpret_cast<u64*>(dst + 0x4440) = 0;
    *reinterpret_cast<int*>(dst + 0x4448) = 0;
}
