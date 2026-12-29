// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Value
{
    u32 type, padding;
    union
    {
        Ref* ref;
        const char* stringObject;
        int integer;
        float number;
    };

    FORCEINLINE const char* Text() const
    {
        return reinterpret_cast<const char*>(ref) + 0x40;
    }
};
struct Shared
{
    u8 pad[0x4258];
    void* target;
};
struct VM
{
    u8 pad[0x54];
    int base;
    Value* args;
    Shared* shared;
    u8 reserved[0x10];
    int top;
};

extern "C" void SQVM_Throw_14109AED0(VM*, Value*, Value*);
extern "C" void SQVM_RaiseFmt_1410833A0(VM*, const char*, ...);
static FORCEINLINE void WrongType(VM* vm, Value* arg, Value& tmp, const char* expected)
{
    tmp.type = 0x01000001;
    tmp.padding = 0;
    tmp.ref = nullptr;
    SQVM_Throw_14109AED0(vm, arg, &tmp);
    SQVM_RaiseFmt_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", expected, tmp.Text());
    if ((tmp.type & 0x08000000) && --tmp.ref->refs == 0)
        tmp.ref->Release();
}

template<bool asset>
static FORCEINLINE bool GetString(VM* vm, int index, const char** output)
{
    Value* arg = &vm->args[index];
    if (arg->type != (asset ? 0x08000400 : 0x08000010))
    {
        Value temporary;
        WrongType(vm, arg, temporary, asset ? "asset" : "string");
        return false;
    }
    *output = arg->Text();
    return true;
}
}

extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void** NewUserData_141061E60(VM*, int);
// The VM tags the top stack value regardless of the supplied index.
extern "C"
{
    int TagTopValue(VM*, u64);
    static DECOMP_NOINLINE int SetTypeTag_141063B00(VM* vm, int, u64 tag)
    {
        return TagTopValue(vm, tag);
    }
}

extern "C" __declspec(dllexport) int TagDataTableValue(VM* vm, int index, u64 tag)
{
    int result = SetTypeTag_141063B00(vm, index, tag);
    _ReadWriteBarrier();
    return result;
}
extern "C" void* FindAlignedAssetKey_14046CD60(const char*);
extern "C" void* FindUnalignedAssetKey_14046CD70(const char*);
extern "C" void* Pak_HashTableLookup(void*);

static DECOMP_FORCEINLINE bool HasTablePrefix(const char* a)
{
    const char* b = "datatable/";
    const uintptr_t offset = reinterpret_cast<uintptr_t>(a) - reinterpret_cast<uintptr_t>(b);
    size_t remaining = 10;
    while (remaining--)
    {
        int x = *reinterpret_cast<const char*>(offset + reinterpret_cast<uintptr_t>(b));
        int y = *b++;
        if (x != y)
        {
            if (unsigned(x - 'a') <= 25)
                x -= 32;
            if (unsigned(y - 'a') <= 25)
                y -= 32;
            if (x != y)
                return false;
        }
        if (!x)
            break;
    }
    return true;
}

// @decomp va=0x1407f19a0 symbol=ScriptGetDataTable_1407F19A0 status=cleaned name=ScriptGetDataTable subsys=animation
extern "C" DECOMP_NOINLINE int ScriptGetDataTable_1407F19A0(VM* vm)
{
    const char* name = "";
    GetString<true>(vm, 1, &name);
    if (!HasTablePrefix(name))
    {
        Warning_1408DDB70("Asset \"%s\" doesn't start with \"datatable/\"", name);
        return -1;
    }
    auto findKey = (reinterpret_cast<uintptr_t>(name) & 3) ? FindUnalignedAssetKey_14046CD70 : FindAlignedAssetKey_14046CD60;
    void* key = findKey(name);
    if (!key || !Pak_HashTableLookup(key))
    {
        Warning_1408DDB70("Couldn't find asset \"%s\"", name);
        return -1;
    }
    key = findKey(name);
    void** data = NewUserData_141061E60(vm, 8);
    SetTypeTag_141063B00(vm, -1, 0xfff7fff700000004ULL);
    *data = key;
    return 1;
}

