// Weapons and combat: client and server implementations for weapon info key field.
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

namespace WeaponScriptResult
{
struct Shared
{
    byte pad[0x4050];
    byte objects[0x3d8];
    void* handler;
    byte reserved[8];
    int error;
};
struct VM
{
    byte reserved[0x58];
    byte* stack;
    Shared* shared;
};
struct alignas(8) Value
{
    union { u32* data; const char* text; float number; int integer; };
    int length;
    u16 flags;
    u16 type;
    ~Value() {}
};
extern "C" bool GetReceiver_1410586E0(VM*, void**);
extern "C" void PushValue_141059A60(VM*, Value*);
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void HandleError_141055B50(void*, VM*);

static FORCEINLINE int PushResult(VM* vm, const Value& arg)
{
    alignas(16) Value value;
    _mm_store_ps(reinterpret_cast<float*>(&value), _mm_loadu_ps(reinterpret_cast<const float*>(&arg)));
    PushValue_141059A60(vm, &value);
    if (value.type == 0x23)
    {
        u32* data = value.data;
        if (data && (value.flags & 2))
        {
            if (*data & 0x8000000)
                Unlink_140B34440(vm->shared->objects, data);
            _ReadWriteBarrier();
            if (value.flags & 1)
                Free_14117FCF0(data, 8);
        }
    }
    int count = 1;
    if (vm->shared->error)
    {
        HandleError_141055B50(vm->shared->handler, vm);
        count = -1;
    }
    return count;
}
}
using namespace WeaponScriptResult;


namespace WeaponScriptResult
{
struct KeyValues
{
    byte pad[0x28];
    signed char type;
};
struct WeaponInfo
{
    byte pad[0x4578];
    KeyValues* keys;
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" float GetFloat_140474A20(KeyValues*, const char*, float);
extern "C" int GetInt_1404748F0(KeyValues*, const char*, int);

static FORCEINLINE Value ReadField(Value& result, WeaponInfo* info, const char* key)
{
    result.flags = 0;
    result.type = 0;
    result.data = nullptr;
    KeyValues* kv = FindKey_1404744E0(info->keys, key, false);
    if (kv)
    {
        switch (kv->type)
        {
        case 1:
            result.type = 0x22;
            result.text = GetString_140474AE0(kv, nullptr, "");
            break;
        case 2:
            result.type = 5;
            result.integer = GetInt_1404748F0(kv, nullptr, 0);
            break;
        case 3:
            result.type = 1;
            result.number = GetFloat_140474A20(kv, nullptr, 0.0f);
            break;
        }
    }
    return result;
}
}

// @decomp va=0x140fe2ea0 symbol=WeaponInfo_KeyField_140FE2EA0 status=cleaned name=WeaponInfo_KeyField subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponInfo_KeyField_140FE2EA0(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const char* key = *reinterpret_cast<const char**>(vm->stack + 0x18) + 0x40;
    auto info = *reinterpret_cast<WeaponInfo**>(static_cast<byte*>(receiver) + 0x1228);
    Value output;
    return PushResult(vm, ReadField(output, info, key));
}

// @decomp va=0x1410263b0 symbol=WeaponInfo_KeyField_1410263B0 status=cleaned name=WeaponInfo_KeyField subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int WeaponInfo_KeyField_1410263B0(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const char* key = *reinterpret_cast<const char**>(vm->stack + 0x18) + 0x40;
    auto info = *reinterpret_cast<WeaponInfo**>(static_cast<byte*>(receiver) + 0x15a8);
    Value output;
    return PushResult(vm, ReadField(output, info, key));
}


