// Reject declarations that reuse existing constant, struct or typedef names.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Object
{
    virtual void Unused();
    virtual void Release();
    unsigned refs;
    byte pad[0x2c];
    u64 hash;
    char text[1];
};
struct Raw
{
    int tag;
    int detail;
    union { Object* object; int number; float real; };
};

struct Value : Raw
{
    FORCEINLINE Value()
    {
        tag = 0x1000001;
        detail = 0;
        object = nullptr;
    }
    FORCEINLINE Value(const Raw& other)
    {
        *static_cast<Raw*>(this) = other;
        if (tag & 0x8000000)
            ++object->refs;
    }
    FORCEINLINE ~Value()
    {
        if (tag & 0x8000000)
        {
            Object* old = object;
            if (--old->refs == 0)
                old->Release();
        }
    }
    FORCEINLINE void Assign(const Raw& other)
    {
        if (other.tag & 0x8000000)
            ++other.object->refs;
        if (tag & 0x8000000)
        {
            Object* old = object;
            *static_cast<Raw*>(this) = other;
            if (--old->refs == 0)
                old->Release();
        }
        else
            *static_cast<Raw*>(this) = other;
    }
    FORCEINLINE u64 Hash() const
    {
        switch (tag)
        {
        case 0x1000008:
        case 0x5000002: return number;
        case 0x5000004: return int(real);
        case 0x8000010:
        case 0x8000400: return object->hash;
        default: return (intptr_t(object) >> 3) ^ detail;
        }
    }
};
struct Entry
{
    Raw value;
    Raw key;
    int next;
};
struct Table
{
    byte pad[0x48];
    Entry* entries;
    int capacity;

    FORCEINLINE Entry* Find(const Value& key)
    {
        if (key.tag == 0x1000001)
            return nullptr;
        int i = int(key.Hash() & (capacity - 1));
        Entry* found = nullptr;
        do
        {
            Entry* item = entries + i;
            if (item->key.object == key.object && item->key.tag == key.tag && item->key.detail == key.detail)
            {
                found = item;
                break;
            }
            i = item->next;
        } while (i != -1);
        return found;
    }
    FORCEINLINE bool Lookup(const Value& key, Value& result)
    {
        Entry* item = Find(key);
        if (!item)
            return false;
        result.Assign(item->value);
        return true;
    }
};
struct Shared
{
    byte pad[0x4130];
    Table* globalStructs;
    void* reserved;
    Table* globalTypes;
    byte gap[0x60];
    Table* localStructs;
    Table* localTypes;
};
struct Parser
{
    u64 state;
    void* arena;
    byte pad[0x380];
    struct VM { byte gap[0x60]; Shared* shared; }* vm;
};
struct Identifier { Raw name; int line, column; };
extern "C" bool GetConstant_141085AE0(void*, Identifier*, Value*, int*);
extern "C" bool GetType_140B373C0(Table*, const Raw&, Value&);
extern "C" __declspec(noreturn) void NameError_141069010(Parser*, Identifier*, const char*, ...);

static FORCEINLINE bool HasType(Parser* parser, Identifier* id, Value& value, bool global)
{
    // Retain the name object until the type lookup completes.
    __m128 data = _mm_loadu_ps((float*)&id->name);
    unsigned held = _mm_cvtsi128_si32(_mm_castps_si128(data));
    Raw key;
    _mm_storeu_ps((float*)&key, data);
    _addcarry_u32(0, held, 0, &held);
    _ReadWriteBarrier();
    Object* object = key.object;
    held &= 0x8000000;
    _addcarry_u32(0, held, 0, &held);
    if (held)
        ++object->refs;
    Shared* shared = parser->vm->shared;
    _addcarry_u64(0, u64(shared), 0, (u64*)&shared);
    Table* types = global ? shared->globalTypes : shared->localTypes;
    bool found = GetType_140B373C0(types, key, value);
    if (held && --object->refs == 0)
        object->Release();
    return found;
}
}

// @decomp va=0x14106af10 symbol=CheckName_14106AF10 status=cleaned name=SQCompiler::CheckName subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void CheckName_14106AF10(Parser* parser, Identifier* id)
{
    Value value;
    int slot;
    if (GetConstant_141085AE0(parser->arena, id, &value, &slot))
        NameError_141069010(parser, id, "Constant \"%s\" already exists", id->name.object->text);
    if (parser->vm->shared->globalStructs->Lookup(id->name, value))
        NameError_141069010(parser, id, "Struct \"%s\" already exists", id->name.object->text);
    if (parser->vm->shared->localStructs->Lookup(id->name, value))
        NameError_141069010(parser, id, "Struct \"%s\" already exists", id->name.object->text);
    if (HasType(parser, id, value, true))
        NameError_141069010(parser, id, "Typedef \"%s\" already exists", id->name.object->text);
    if (HasType(parser, id, value, false))
        NameError_141069010(parser, id, "Typedef \"%s\" already exists", id->name.object->text);
}
