#include "tier1/save_pointer_table.h"
#include "vscript/save_closure.h"

using namespace SavePointers;
using namespace ScriptSave;

namespace
{
struct Native
{
    u64 id, address;
};

struct TableRecord { byte data[104]; };
struct ClassRecord { byte data[208]; };
struct OuterRecord
{
    byte base[40];
    Object value;
};
static_assert(sizeof(OuterRecord) == 56, "OuterRecord size");

struct ArrayRecord { byte data[88]; };
struct GeneratorRecord { byte data[120]; };
struct NativeClosureRecord { byte data[160]; };
struct ThreadRecord { byte data[352]; };

extern "C" Native g_NativeByPointer_169669A60[];
extern "C" void sub_140464C60(const char* fmt, ...);
extern "C" int Miles_FindKey_1410525D0(Table* table, const u64& key);
extern "C" void Miles_SetKey_141048760(u64 key, int value);
extern "C" void Miles_SaveRecord_14104FE90(void* record, void* offset, char** output, int flags);
extern "C" void WriteArray_14108DD80(void*, char*, char**, int);
extern "C" void WriteIntList_14108DF30(void*, char*, char**);
extern "C" void WriteBase_14108E0B0(void*, char*, char**, int);
extern "C" void WriteContainer_14108E380(void*, char*, char**, int);
extern "C" void WriteTable_14108E650(void*, char*, char**, int);
extern "C" void WriteProto_14108E740(void*, char*, char**, int);
extern "C" void WriteClass_14108EAE0(void*, char*, char**, int);
extern "C" void WriteInstance_14108FAE0(void*, char*, char**, int);
extern "C" void WriteThread_141091EF0(void*, char*, char**, int);
extern "C" u64 SQVM_LookupPtrHandle(u64 ptr);

static FORCEINLINE u32 InsertLeft(Table* table, const Entry& entry)
{
    unsigned index;
    int item = 0;
    if (PointerMap<Table*>::FindEntry(table, entry, &index, &item))
        return static_cast<u32>((u64(index) << 16) | u64(static_cast<u32>(item)));
    item = Append<false>(table->buckets[int(index)], entry);
    return static_cast<u32>((u64(index) << 16) | u64(static_cast<u32>(item)));
}

static FORCEINLINE void SetKeyLeft(u64 key, int value)
{
    Entry entry;
    entry.key = key;
    entry.value = value;
    const unsigned handle = InsertLeft(&g_KeyTable_1660AB280, entry);
    g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value = value;
}

static FORCEINLINE void SetKeyLeftCarry(u64 key, int value)
{
    Entry entry;
    entry.key = key;
    entry.value = value;
    unsigned index;
    int item = 0;
    unsigned shifted;
    if (PointerMap<Table*>::FindEntry(&g_KeyTable_1660AB280, entry, &index, &item))
    {
        shifted = index << 16;
    }
    else
    {
        shifted = index << 16;
        item = Append<false>(g_KeyTable_1660AB280.buckets[int(index)], entry);
    }
    const unsigned handle = IndexOps::ThroughCarry(shifted) | static_cast<u32>(item);
    g_KeyTable_1660AB280.buckets[int(handle >> 16)].entries[handle & 0xffff].value = value;
}

static FORCEINLINE int FindKeyOutOfLine(u64 key)
{
    Entry entry;
    entry.key = key;
    entry.value = 0;
    return Miles_FindKey_1410525D0(&g_KeyTable_1660AB280, entry.key);
}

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
        slot = (step + u32(key)) & 8191;
    }
    return g_NativeByPointer_169669A60[slot].id;
}
}

// @decomp va=0x1410925b0 symbol=WriteObject_1410925B0 status=cleaned name=WriteObject subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ScriptSave::WriteObject_1410925B0(Object* src, char* image, char** output, int flags)
{
    if ((src->type & 0x8000000) == 0)
        return;

    switch (static_cast<s32>(src->type))
    {
    case 0x800:
    {
        u64 ptr = reinterpret_cast<u64>(src->value);
        u64 base = reinterpret_cast<u64>(g_State_1660AB2E8->types);
        if (ptr < base || ptr >= base + 262160)
        {
            u64 cur;
            memcpy(&cur, image + 8, sizeof(cur));
            u64 handle = SQVM_LookupPtrHandle(cur);
            memcpy(image + 8, &handle, sizeof(handle));
        }
        else
        {
            s64 diff = reinterpret_cast<s64>(PointerOps::ThroughCarry(reinterpret_cast<void*>(ptr - base)));
            *reinterpret_cast<u64*>(image + 8) = 0;
            _WriteBarrier();
            *reinterpret_cast<s32*>(image + 4) = static_cast<s32>((diff >> 4) + 1);
        }
        return;
    }

    case 0x8000010:
    case 0x8000400:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        PointerMap<Table*>::SetKey<u32>(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        s32* str = static_cast<s32*>(src->value);
        size_t size = static_cast<size_t>(str[12] + 72);
        memmove(*output, str, size);
        *output += size;
        WriteBase_14108E0B0(src->value, dest, output, flags);
        u64 zero = 0;
        memcpy(dest + 40, &zero, sizeof(zero));
        return;
    }

    case 0x8000040:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        Miles_SetKey_141048760(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        memcpy(*output, src->value, sizeof(ArrayRecord));
        *output += sizeof(ArrayRecord);
        char* obj = static_cast<char*>(src->value);
        WriteBase_14108E0B0(obj, dest, output, flags);
        WriteArray_14108DD80(obj + 64, dest + 64, output, flags);
        return;
    }

    case 0x8000100:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        Miles_SetKey_141048760(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        memcpy(*output, src->value, sizeof(GeneratorRecord));
        *output += sizeof(GeneratorRecord);
        char* obj = static_cast<char*>(src->value);
        WriteBase_14108E0B0(obj, dest, output, flags);
        WriteObject_1410925B0(reinterpret_cast<Object*>(obj + 64), dest + 64, output, flags);
        WriteObject_1410925B0(reinterpret_cast<Object*>(obj + 80), dest + 80, output, flags);
        WriteArray_14108DD80(obj + 96, dest + 96, output, flags);
        return;
    }

    case 0x8000200:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        SetKeyLeftCarry(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        memcpy(*output, src->value, sizeof(NativeClosureRecord));
        *output += sizeof(NativeClosureRecord);
        u64* nc = static_cast<u64*>(src->value);
        WriteBase_14108E0B0(nc, dest, output, flags);
        WriteIntList_14108DF30(nc + 9, dest + 72, output);
        WriteArray_14108DD80(nc + 12, dest + 96, output, flags);
        WriteObject_1410925B0(reinterpret_cast<Object*>(nc + 16), dest + 128, output, flags);
        s32 typeIdx = static_cast<s32>(static_cast<s64>(nc[18] - reinterpret_cast<u64>(g_State_1660AB2E8->types)) >> 4);
        memcpy(dest + 144, &typeIdx, sizeof(typeIdx));
        u64 tag = nc[19];
        if ((tag & 0xFFFFFFFF00000000ULL) != 0xFFF7FFF700000000ULL)
        {
            u64 id = ResolveNativeId(tag);
            memcpy(dest + 152, &id, sizeof(id));
        }
        u64 fn = SQVM_LookupPtrHandle(nc[15]);
        memcpy(dest + 120, &fn, sizeof(fn));
        return;
    }

    case 0x8001000:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        SetKeyLeftCarry(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        memcpy(PointerOps::ThroughCarry(*output), src->value, sizeof(ThreadRecord));
        *output += sizeof(ThreadRecord);
        WriteThread_141091EF0(src->value, dest, output, flags);
        return;
    }

    case 0x8002000:
    {
        char* p = *output + 8;
        *output = p;
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        char* dest = p + 8;
        *output = dest;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        Miles_SetKey_141048760(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        s32* pr = static_cast<s32*>(src->value);
        int size = 8 * (
            pr[38] + pr[54] + pr[66] + 5 * pr[35] +
            2 * (pr[42] + pr[46] + pr[50] + pr[62] + pr[71] + 3 * pr[58])) + 303;
        memmove(*output, pr, size);
        *output += size;
        WriteProto_14108E740(src->value, dest, output, flags);
        return;
    }

    case 0x8004000:
    {
        if (!src->value)
            return;
        unsigned handle = PointerMap<Table*>::FindKey(reinterpret_cast<u64>(src->value));
        if (handle != ~0u)
        {
            int val = Lookup(handle);
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        PointerMap<Table*>::SetKey<u32>(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        memcpy(*output, src->value, sizeof(ClassRecord));
        *output += sizeof(ClassRecord);
        WriteClass_14108EAE0(src->value, dest, output, flags);
        return;
    }

    case 0x8010000:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        char* dest = *output + 8;
        *output = dest;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        SetKeyLeftCarry(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        memcpy(*output, src->value, sizeof(OuterRecord));
        *output += sizeof(OuterRecord);
        OuterRecord* outer = static_cast<OuterRecord*>(src->value);
        WriteBase_14108E0B0(outer, dest, output, flags);
        WriteObject_1410925B0(&outer->value, dest + offsetof(OuterRecord, value), output, flags);
        return;
    }

    case 0x8100000:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        SetKeyLeft(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        memcpy(*output, src->value, sizeof(Closure));
        *output += sizeof(Closure);
        WriteClosure_14108FE90(static_cast<Closure*>(src->value), dest, output, flags);
        return;
    }

    case 0x8200000:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        Miles_SetKey_141048760(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        s32* obj = static_cast<s32*>(src->value);
        size_t size = static_cast<size_t>(16 * (obj[16] + 9));
        memmove(*output, obj, size);
        *output += size;
        char* base = static_cast<char*>(src->value);
        WriteBase_14108E0B0(base, dest, output, flags);
        for (int i = 0; i < *reinterpret_cast<s32*>(base + 64); ++i)
        {
            WriteObject_1410925B0(
                reinterpret_cast<Object*>(base + 72) + i,
                PointerOps::ThroughCarry(dest) + 72 + static_cast<s64>(i) * 16,
                output,
                flags);
        }
        return;
    }

    case 0xa000020:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        SetKeyLeft(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        memcpy(*output, src->value, sizeof(TableRecord));
        *output += sizeof(TableRecord);
        WriteTable_14108E650(src->value, dest, output, flags);
        return;
    }

    case 0xa000080:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        SetKeyLeftCarry(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        s32* ud = static_cast<s32*>(src->value);
        size_t size = static_cast<size_t>(ud[18] + 103);
        memmove(*output, ud, size);
        *output += size;
        char* base = static_cast<char*>(src->value);
        WriteContainer_14108E380(base, dest, output, flags);
        u64 fn = SQVM_LookupPtrHandle(*reinterpret_cast<u64*>(base + 80));
        memcpy(dest + 80, &fn, sizeof(fn));
        u64 tag = *reinterpret_cast<u64*>(base + 88);
        if (tag != 0xFFF7FFF700000002ULL && tag != 0xFFF7FFF700000004ULL)
        {
            if (tag == 0xFFF7FFF700000009ULL || tag == 0xFFF7FFF70000000AULL)
            {
                sub_140464C60("Cannot save script while settings blocks are referenced");
            }
            else if (tag == 0xFFF7FFF700000001ULL)
            {
                Miles_SaveRecord_14104FE90(base + 96, dest + 96, output, flags);
            }
        }
        return;
    }

    case 0xa008000:
    case 0xa400000:
    {
        if (!src->value)
            return;
        int handle = FindKeyOutOfLine(reinterpret_cast<u64>(src->value));
        if (handle != -1)
        {
            int val = Lookup(static_cast<unsigned>(handle));
            memcpy(image + 8, &val, sizeof(val));
            return;
        }
        *output += 8;
        char* dest = *output;
        int val = int(dest - g_SaveBase_1660AB2F0) + 1;
        memcpy(image + 8, &val, sizeof(val));
        SetKeyLeftCarry(reinterpret_cast<u64>(src->value), int(*output - g_SaveBase_1660AB2F0) + 1);
        u64* inst = static_cast<u64*>(src->value);
        char* cls = reinterpret_cast<char*>(inst[9]);
        s32 n = *reinterpret_cast<s32*>(cls + 96);
        int adj = n ? n - 1 : 0;
        int size = IndexOps::ThroughCarry(adj) * 16 + (*reinterpret_cast<s32*>(cls + 204) + 120);
        memmove(*output, inst, size);
        *output += size;
        WriteInstance_14108FAE0(src->value, dest, output, flags);
        return;
    }
    }
}
